"""Execute one lesson in a fresh Python namespace inside the browser worker."""

from contextlib import redirect_stderr, redirect_stdout
import io
import json
import os
import sys
import tempfile
import traceback

import numpy as np


class BoundedOutput(io.StringIO):
    limit = 16000

    def __init__(self):
        super().__init__()
        self.size = 0
        self.truncated = False

    def write(self, text):
        room = max(self.limit - self.size, 0)
        retained = text[:room]
        self.size += len(retained)
        self.truncated |= len(retained) < len(text)
        super().write(retained)
        return len(text)

    def result(self):
        value = self.getvalue()
        return value + "\n… 输出已截断\n" if self.truncated else value


def diagnostic(error):
    if isinstance(error, SyntaxError):
        line, column = error.lineno, error.offset
        message = error.msg
    else:
        frames = traceback.extract_tb(error.__traceback__)
        frame = next((item for item in reversed(frames) if item.filename == "lesson.py"), None)
        line = frame.lineno if frame else None
        column = None
        message = str(error)
    return {"type": type(error).__name__, "message": message, "line": line, "column": column}


def handle_request(action, code, user_input):
    out, err = BoundedOutput(), BoundedOutput()
    issue = None
    try:
        if action == "check":
            compile(code, "lesson.py", "exec")
        elif action == "run":
            program = compile(code, "lesson.py", "exec")
            old_stdin, cwd = sys.stdin, os.getcwd()
            print_options, errors = np.get_printoptions(), np.geterr()
            with tempfile.TemporaryDirectory(prefix="numpy-lesson-") as folder:
                try:
                    os.chdir(folder)
                    sys.stdin = io.StringIO(user_input)
                    with redirect_stdout(out), redirect_stderr(err):
                        exec(program, {"__name__": "__main__", "__file__": "lesson.py"})
                finally:
                    sys.stdin = old_stdin
                    os.chdir(cwd)
                    np.set_printoptions(**print_options)
                    np.seterr(**errors)
        else:
            raise ValueError("Unknown action")
    except BaseException as error:
        issue = diagnostic(error)
    return json.dumps({"output": out.result(), "stderr": err.result(), "diagnostic": issue})
