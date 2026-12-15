"""Serve the course and execute code on a trusted, single-user workstation."""

import argparse
from collections import OrderedDict
import json
import os
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import re
import selectors
import signal
import socket
import subprocess
import sys
import tempfile
import threading
import time
from urllib.parse import urlsplit
from uuid import UUID


ROOT = Path(__file__).resolve().parents[1]
SHARED = ROOT.parent / 'numpy-interactive'
ASSETS = {
    '/': ROOT / 'index.html',
    '/index.html': ROOT / 'index.html',
    '/README.md': ROOT / 'README.md',
    '/runtime.js': ROOT / 'runtime.js',
    '/torch.css': ROOT / 'torch.css',
    **{f'/{name}': SHARED / name for name in ('app.js', 'editor.js', 'style.css')},
}
CONTENT = re.compile(r'/content/(?:course\.json|[a-z0-9-]+/(?:chapter\.json|examples/[a-z0-9-]+\.(?:py|starter\.py|out)))')
EXCEPTION_HEADER = re.compile(r'^((?:[a-zA-Z_]\w*\.)*_?[A-Z]\w*)(?::[ \t]*(.*))?$', re.M)
MEDIA = {'html': 'text/html', 'js': 'text/javascript', 'css': 'text/css', 'json': 'application/json'}
TIME_LIMIT = 15
MAX_BODY = 256 * 1024
MAX_SOURCE = 32 * 1024
MAX_INPUT = 16 * 1024
MAX_OUTPUT = 128 * 1024


def syntax_issue(code):
    try:
        compile(code, 'lesson.py', 'exec')
    except SyntaxError as error:
        return dict(type=type(error).__name__, line=error.lineno, message=error.msg)
    except ValueError as error:
        return dict(type='ValueError', line=None, message=str(error))
    return None


def kill_group(process):
    if process.returncode is not None:
        return
    try:
        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass
    except PermissionError:
        if process.poll() is None:
            process.kill()


def collect_output(process):
    streams = {process.stdout: bytearray(), process.stderr: bytearray()}
    deadline = time.monotonic() + TIME_LIMIT
    diagnostic = None
    try:
        with selectors.DefaultSelector() as selector:
            for stream in streams:
                selector.register(stream, selectors.EVENT_READ)
            while selector.get_map() and not diagnostic:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise subprocess.TimeoutExpired(process.args, TIME_LIMIT)
                for key, _ in selector.select(remaining):
                    chunk = os.read(key.fd, 64 * 1024)
                    if not chunk:
                        selector.unregister(key.fileobj)
                        continue
                    target = streams[key.fileobj]
                    room = MAX_OUTPUT - len(target)
                    target.extend(chunk[:room])
                    if len(chunk) > room:
                        diagnostic = dict(type='OutputLimit', message='单路输出超过 128 KiB，已停止。')
                        break
        if not diagnostic:
            process.wait(timeout=max(0, deadline - time.monotonic()))
    except subprocess.TimeoutExpired:
        diagnostic = dict(type='TimeoutError', message=f'程序超过 {TIME_LIMIT} 秒，已停止。')
    finally:
        kill_group(process)
        process.wait()
        for stream in streams:
            stream.close()
    output = streams[process.stdout].decode('utf-8', errors='replace')
    errors = streams[process.stderr].decode('utf-8', errors='replace')
    return output, errors, diagnostic


def run_lesson(code, input_text, run_id, jobs, canceled, lock):
    diagnostic = syntax_issue(code)
    if diagnostic:
        return dict(output='', stderr='', diagnostic=diagnostic)
    with tempfile.TemporaryDirectory(prefix='pytorch-lesson-') as temp_dir:
        directory = Path(temp_dir)
        source = directory / 'lesson.py'
        source.write_text(code, encoding='utf-8')
        env = dict(os.environ, OMP_NUM_THREADS='1', MKL_NUM_THREADS='1', OPENBLAS_NUM_THREADS='1')
        with (directory / 'input').open('w+b') as stdin:
            stdin.write(input_text.encode('utf-8'))
            stdin.seek(0)
            with lock:
                stopped_at = canceled.pop(run_id, None)
                if stopped_at is not None and time.monotonic() - stopped_at <= TIME_LIMIT + 10:
                    return dict(output='', stderr='', diagnostic=dict(type='Canceled', message='已停止。'))
                if run_id in jobs:
                    raise ValueError('运行 ID 已在使用。')
                if len(jobs) >= 2:
                    raise ValueError('本机已有两个程序正在运行，请稍后重试。')
                process = subprocess.Popen(
                    [sys.executable, '-I', '-B', '-u', str(source)],
                    cwd=directory, env=env, stdin=stdin, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                    start_new_session=True,
                )
                jobs[run_id] = process
            try:
                output, error, diagnostic = collect_output(process)
            finally:
                with lock:
                    jobs.pop(run_id)
        if process.returncode and not diagnostic:
            # Frameworks may append hints after the exception header.
            found = EXCEPTION_HEADER.findall(error) if 'Traceback' in error else []
            exception, message = found[-1] if found else ('ExecutionError', '')
            locations = re.findall(r'File "' + re.escape(str(source)) + r'", line (\d+)', error)
            diagnostic = dict(
                type=exception,
                message=message or f'进程退出，状态码 {process.returncode}。',
                line=int(locations[-1]) if locations else None,
            )
        return dict(output=output, stderr=error.replace(str(source), 'lesson.py'), diagnostic=diagnostic)


class CourseHandler(BaseHTTPRequestHandler):
    def setup(self):
        self.request.settimeout(20)
        super().setup()

    def reply(self, status, body, media='application/json'):
        if media == 'application/json' and not isinstance(body, bytes):
            body = json.dumps(body, ensure_ascii=False).encode('utf-8')
        try:
            self.send_response(status)
            self.send_header('Content-Type', f'{media}; charset=utf-8')
            self.send_header('Content-Length', str(len(body)))
            self.send_header('Cache-Control', 'no-store')
            self.send_header('X-Content-Type-Options', 'nosniff')
            self.send_header('Cross-Origin-Resource-Policy', 'same-origin')
            self.send_header('Content-Security-Policy', "default-src 'self'; frame-ancestors 'none'; base-uri 'none'")
            self.end_headers()
            self.wfile.write(body)
        except (BrokenPipeError, ConnectionResetError, socket.timeout):
            pass

    def valid_host(self):
        return self.headers.get_all('Host') == [self.server.host_header]

    def do_GET(self):
        if not self.valid_host():
            self.reply(403, {'error': '请使用启动命令显示的本机地址。'})
            return
        path = urlsplit(self.path).path
        if path == '/api/status':
            self.reply(200, {'version': self.server.version})
            return
        asset = ASSETS.get(path)
        if asset is None and CONTENT.fullmatch(path):
            candidate = (ROOT / path[1:]).resolve()
            if candidate.is_relative_to(ROOT / 'content'):
                asset = candidate
        if asset is None or not asset.is_file():
            self.reply(404, {'error': '找不到此课程资源。'})
            return
        media = MEDIA.get(asset.suffix[1:], 'text/plain')
        self.reply(200, asset.read_bytes(), media)

    def do_POST(self):
        origin = 'http://' + self.server.host_header
        if not self.valid_host() or self.headers.get_all('Origin') != [origin]:
            self.reply(403, {'error': '请在本机教程页面发起该操作。'})
            return
        if self.headers.get_content_type() != 'application/json':
            self.reply(415, {'error': '请求需要 JSON 格式。'})
            return
        try:
            size = int(self.headers.get('Content-Length', '0'))
            if not 0 < size <= MAX_BODY:
                raise ValueError('请求为空或超过大小限制。')
            data = json.loads(self.rfile.read(size))
            if not isinstance(data, dict):
                raise ValueError('请求需要 JSON 对象。')
            result = self.perform(data)
        except (ValueError, AttributeError, TypeError, socket.timeout) as error:
            self.reply(400, {'error': str(error) or '无法读取请求。'})
            return
        self.reply(200, result)

    def perform(self, data):
        if self.path == '/api/cancel':
            run_id = str(UUID(data.get('id', '')))
            with self.server.job_lock:
                process = self.server.jobs.get(run_id)
                if process:
                    kill_group(process)
                else:
                    self.server.canceled[run_id] = time.monotonic()
                    self.server.canceled.move_to_end(run_id)
                    if len(self.server.canceled) > 64:
                        self.server.canceled.popitem(last=False)
            return {'stopped': bool(process)}
        code = data.get('code')
        if not isinstance(code, str) or len(code.encode('utf-8')) > MAX_SOURCE:
            raise ValueError('代码必须是文本且不超过 32 KiB。')
        if self.path == '/api/check':
            return {'diagnostic': syntax_issue(code)}
        if self.path != '/api/run':
            raise ValueError('未知操作。')
        input_text = data.get('input', '')
        if not isinstance(input_text, str) or len(input_text.encode('utf-8')) > MAX_INPUT:
            raise ValueError('输入必须是文本且不超过 16 KiB。')
        run_id = str(UUID(data.get('id', '')))
        return run_lesson(code, input_text, run_id, self.server.jobs, self.server.canceled, self.server.job_lock)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=8768)
    args = parser.parse_args()
    try:
        import torch
    except ImportError as error:
        parser.exit(1, f'无法导入 PyTorch，请按 README 安装依赖。\n{error}\n')
    with ThreadingHTTPServer(('127.0.0.1', args.port), CourseHandler) as server:
        server.host_header = f'127.0.0.1:{server.server_port}'
        server.version = f'PyTorch {torch.__version__} · 本机 Python {sys.version.split()[0]}'
        server.jobs = {}
        server.canceled = OrderedDict()
        server.job_lock = threading.Lock()
        print('http://' + server.host_header + '/', flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
        finally:
            with server.job_lock:
                for process in server.jobs.values():
                    kill_group(process)


if __name__ == '__main__':
    main()
