"""Serve local lessons and compile code on a trusted personal workstation."""

import argparse
from io import BytesIO
import json
import mimetypes
import os
from pathlib import Path
import subprocess
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlsplit
from zipfile import ZipFile

from course import ROOT, load_course, load_lesson
from runner import DEFAULT, add_export_guide, prepare_export_files, validate_files, tool


class Handler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(ROOT), **kwargs)

    def end_headers(self):
        # 课件与脚本持续修订，刷新时重验证，避免旧前端继续请求全量课程。
        self.send_header('Cache-Control', 'no-cache')
        super().end_headers()

    def json(self, data, status=200):
        raw = json.dumps(data, ensure_ascii=False).encode()
        self.send_response(status)
        self.send_header('Content-Type', 'application/json; charset=utf-8')
        self.send_header('Content-Length', str(len(raw)))
        self.end_headers()
        self.wfile.write(raw)

    def local_request(self):
        host = self.headers.get('Host', '')
        expected = f'127.0.0.1:{self.server.server_port}'
        origin = self.headers.get('Origin')
        return host in (expected, f'localhost:{self.server.server_port}') and (not origin or urlsplit(origin).netloc == host)

    def do_GET(self):
        path = urlsplit(self.path).path
        if path == '/api/course':
            summary = parse_qs(urlsplit(self.path).query).get('summary') == ['1']
            return self.json(load_course(summary=summary))
        if path.startswith('/api/lesson/'):
            lesson_id = path.removeprefix('/api/lesson/')
            record = load_course(summary=True)['lessons'].get(lesson_id)
            if not record:
                return self.json({'error': '课节不存在。'}, 404)
            try:
                return self.json(load_lesson(ROOT / record['source_path']))
            except (OSError, ValueError, KeyError) as error:
                return self.json({'error': '无法读取课节：' + str(error)}, 500)
        if path == '/api/info':
            versions = {}
            for name in ('rustc', 'cargo'):
                command = tool(name)
                result = subprocess.run([command, '--version'], capture_output=True, text=True, timeout=10)
                versions[name] = result.stdout.strip()
            return self.json(versions)
        if '/.agents' in path or path.startswith('/scripts/') or path.startswith('/tests/'):
            return self.send_error(404)
        super().do_GET()

    def do_POST(self):
        if not self.local_request():
            return self.json({'error': '请从本机课程页面发起操作。'}, 403)
        try:
            length = int(self.headers.get('Content-Length', '0'))
            if not 0 < length <= 512 * 1024:
                raise ValueError('请求体为空或超过512KiB。')
            payload = json.loads(self.rfile.read(length))
            if self.path == '/api/cancel':
                return self.json({'canceled': DEFAULT.cancel(payload['id'])})
            if self.path == '/api/export':
                files = payload['files']
                validate_files(files)
                profile = payload.get('profile', 'std')
                files, lock_status = prepare_export_files(files, profile)
                files, guide_name = add_export_guide(files, lock_status,
                    action=payload.get('action', 'run'), input_text=payload.get('input', ''),
                    args=payload.get('args', []), commands=payload.get('commands'))
                buffer = BytesIO()
                with ZipFile(buffer, 'w') as archive:
                    for name, source in files.items():
                        archive.writestr(name, source)
                raw = buffer.getvalue()
                self.send_response(200)
                self.send_header('Content-Type', 'application/zip')
                self.send_header('Content-Disposition', 'attachment; filename="rust-lesson.zip"')
                self.send_header('Content-Length', str(len(raw)))
                self.send_header('X-Rust-Tutorial-Cargo-Lock', lock_status)
                self.send_header('X-Rust-Tutorial-Run-Guide', guide_name)
                self.end_headers()
                return self.wfile.write(raw)
            if self.path != '/api/run':
                return self.json({'error': '未知操作。'}, 404)
            result = DEFAULT.execute(payload['files'], action=payload.get('action', 'run'),
                                     profile=payload.get('profile', 'std'), input_text=payload.get('input', ''),
                                     args=payload.get('args', []), job_id=payload.get('id'), commands=payload.get('commands'))
            self.json(result)
        except (ValueError, KeyError, TypeError, OSError) as error:
            self.json({'error': str(error)}, 400)
        except BrokenPipeError:
            pass


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=8770)
    args = parser.parse_args()
    server = ThreadingHTTPServer(('127.0.0.1', args.port), Handler)
    print(f'Rust tutorial: http://127.0.0.1:{server.server_port}/', flush=True)
    server.serve_forever()


if __name__ == '__main__':
    main()
