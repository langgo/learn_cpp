#!/usr/bin/env python3
"""Serve the course and run edited Go in a local WASI process."""

import argparse
import io
import json
import os
from pathlib import Path
import selectors
import shutil
import signal
import subprocess
import tempfile
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parent
CONTENT = ROOT / "content"
ASSETS = {"/": ("index.html", "text/html"), "/style.css": ("style.css", "text/css"),
          "/app.js": ("app.js", "text/javascript"), "/favicon.svg": ("favicon.svg", "image/svg+xml")}
MAX_REQUEST = 160_000
OUTPUT_LIMIT = 48_000
SLOTS = threading.BoundedSemaphore(2)


def load_course(content=CONTENT):
    course = json.loads((content / "course.json").read_text())
    lessons = {}
    for theme in course["themes"]:
        for category in theme["categories"]:
            for lesson_id in category["lessons"]:
                folder = content / "lessons" / lesson_id
                lesson = json.loads((folder / "lesson.json").read_text())
                filename = "main_test.go" if lesson.get("mode") == "test" else "main.go"
                lesson["source"] = (folder / filename).read_text()
                lesson["expected"] = (folder / "expected.txt").read_text()
                input_file = folder / "input.txt"
                lesson["input"] = input_file.read_text() if input_file.exists() else ""
                if "challenge" in lesson:
                    lesson["challenge"]["starter"] = (folder / "starter.txt").read_text()
                lessons[lesson_id] = lesson
    return {"themes": course["themes"], "lessons": lessons}


def run_process(command, cwd, stdin, timeout, env=None):
    stdout, stderr = io.BytesIO(), io.BytesIO()
    failure = ""
    with tempfile.TemporaryFile() as input_file:
        input_file.write(stdin.encode())
        input_file.seek(0)
        with subprocess.Popen(command, cwd=cwd, env=env, stdin=input_file,
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                              start_new_session=True) as child:
            with selectors.DefaultSelector() as selector:
                selector.register(child.stdout, selectors.EVENT_READ, stdout)
                selector.register(child.stderr, selectors.EVENT_READ, stderr)
                end = time.monotonic() + timeout
                while selector.get_map():
                    remaining = end - time.monotonic()
                    if remaining <= 0:
                        failure = "timeout"
                        break
                    for key, _ in selector.select(remaining):
                        block = os.read(key.fileobj.fileno(), 8192)
                        if not block:
                            selector.unregister(key.fileobj)
                            continue
                        key.data.write(block)
                        if stdout.tell() + stderr.tell() > OUTPUT_LIMIT:
                            failure = "limit"
                            break
                    if failure:
                        break
                if not failure:
                    try:
                        child.wait(timeout=max(0, end - time.monotonic()))
                    except subprocess.TimeoutExpired:
                        failure = "timeout"
                if failure:
                    try:
                        os.killpg(child.pid, signal.SIGKILL)
                    except ProcessLookupError:
                        pass
                code = child.wait()
    return {
        "code": code,
        "stdout": stdout.getvalue()[:OUTPUT_LIMIT].decode("utf-8", errors="replace"),
        "stderr": stderr.getvalue()[:OUTPUT_LIMIT].decode("utf-8", errors="replace"),
        "failure": failure,
    }


class Runner:
    def __init__(self, go="go", node="node"):
        self.go = shutil.which(go)
        self.node = shutil.which(node)
        if not self.go or not self.node:
            raise RuntimeError("请先安装 Go 和 Node.js，再把它们加入 PATH。")
        self.go = os.path.abspath(self.go)
        self.node = os.path.abspath(self.node)
        self.go_env = {**os.environ, "GOOS": "wasip1", "GOARCH": "wasm", "CGO_ENABLED": "0",
                       "GOENV": "off", "GOTOOLCHAIN": "local", "GO111MODULE": "on", "GOWORK": "off",
                       "GOFLAGS": "", "GOPROXY": "off", "GOSUMDB": "off"}
        version = subprocess.check_output([self.go, "version"], env=self.go_env, text=True)
        self.version = version.split()[2]

    def execute(self, source, inputs, check=False, mode="program"):
        with tempfile.TemporaryDirectory(prefix="go-lesson-") as directory:
            cwd = Path(directory)
            (cwd / "go.mod").write_text("module example.com/lesson\n\ngo 1.27\n", encoding="utf-8")
            testing = mode == "test"
            filename = "main_test.go" if testing else "main.go"
            (cwd / filename).write_text(source, encoding="utf-8")
            operation = ["test", "-c"] if testing else ["build"]
            command = [self.go, *operation, "-p=2", "-trimpath", "-o", "lesson.wasm", filename]
            built = run_process(command, cwd, "", 40, self.go_env)
            if built["code"] or built["failure"] or check:
                return {"stage": "compile", **built}
            command = [self.node, "--no-warnings", "--wasm-max-mem-pages=2048",
                       str(ROOT / "wasi.cjs"), "lesson.wasm"]
            results = [run_process(command, cwd, stdin, 3, {}) for stdin in inputs]
            return {"stage": "run", "results": results}


class LocalServer(ThreadingHTTPServer):
    daemon_threads = True

    def __init__(self, port, runner):
        super().__init__(("127.0.0.1", port), Handler)
        self.origin = f"http://127.0.0.1:{self.server_port}"
        self.runner = runner
        self.course = load_course()


class Handler(BaseHTTPRequestHandler):
    def setup(self):
        super().setup()
        self.connection.settimeout(45)

    def send_data(self, status, body, mime):
        self.send_response(status)
        self.send_header("Content-Type", mime + "; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Content-Security-Policy",
                         "default-src 'self'; frame-ancestors 'none'; object-src 'none'; base-uri 'none'")
        self.end_headers()
        try:
            self.wfile.write(body)
        except (BrokenPipeError, ConnectionResetError):
            pass

    def send_json(self, status, data):
        self.send_data(status, json.dumps(data, ensure_ascii=False).encode(), "application/json")

    def allowed_host(self):
        return self.headers.get("Host") == self.server.origin.removeprefix("http://")

    def do_GET(self):
        if not self.allowed_host():
            return self.send_json(403, {"error": "请使用服务启动时显示的地址。"})
        path = urlsplit(self.path).path
        if path == "/api/course":
            return self.send_json(200, {**self.server.course, "version": self.server.runner.version})
        if path not in ASSETS:
            return self.send_json(404, {"error": "页面不存在。"})
        asset, mime = ASSETS[path]
        self.send_data(200, (ROOT / "web" / asset).read_bytes(), mime)

    def do_POST(self):
        if not self.allowed_host() or self.headers.get("Origin") != self.server.origin:
            return self.send_json(403, {"error": "请从本机课程网页运行。"})
        if self.path != "/api/execute":
            return self.send_json(404, {"error": "操作不存在。"})
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if not 0 < length <= MAX_REQUEST or self.headers.get_content_type() != "application/json":
                raise ValueError()
            data = json.loads(self.rfile.read(length))
            source, inputs = data["source"], data["inputs"]
            action = data["action"]
            mode = data.get("mode", "program")
            if (not isinstance(source, str) or len(source) > 24_000
                    or action not in ("check", "run")
                    or mode not in ("program", "test")
                    or not isinstance(inputs, list) or not 1 <= len(inputs) <= 8
                    or not all(isinstance(item, str) and len(item) <= 12_000 for item in inputs)):
                raise ValueError()
            source.encode()
            for item in inputs:
                item.encode()
        except (AttributeError, KeyError, TypeError, ValueError, TimeoutError):
            return self.send_json(400, {"error": "请求无效，或代码与输入超过长度限制。"})
        if not SLOTS.acquire(blocking=False):
            return self.send_json(429, {"error": "运行器正在处理其他请求，请稍后重试。"})
        try:
            result = self.server.runner.execute(source, inputs, action == "check", mode)
        except OSError:
            return self.send_json(500, {"error": "无法启动本机运行器，请查看启动终端。"})
        finally:
            SLOTS.release()
        self.send_json(200, result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8768)
    parser.add_argument("--go", default="go")
    args = parser.parse_args()
    try:
        runner = Runner(args.go)
        with LocalServer(args.port, runner) as server:
            print(f"Go 互动教程 · {runner.version} · {server.origin}/", flush=True)
            server.serve_forever()
    except KeyboardInterrupt:
        pass
    except (OSError, RuntimeError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
