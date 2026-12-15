"""Prepare the pinned Python and NumPy assets in the tutorial directory."""

from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
from pathlib import Path
from tempfile import NamedTemporaryFile
from urllib.request import urlopen
import sys


VENDOR = Path(__file__).resolve().parent.parent / "vendor"
RUNTIME = json.loads((VENDOR / "runtime.json").read_text(encoding="utf-8"))
BASE_URL = f"https://cdn.jsdelivr.net/pyodide/v{RUNTIME['pyodide']}/full/"
DESTINATION = VENDOR / "pyodide" / RUNTIME["pyodide"]


def prepare(entry):
    name, expected = entry
    target = DESTINATION / name
    if target.is_file() and sha256(target.read_bytes()).hexdigest() == expected:
        return name + " · 已核验"
    with urlopen(BASE_URL + name, timeout=45) as response:
        data = response.read()
    if sha256(data).hexdigest() != expected:
        raise ValueError(name + " 的 SHA-256 与固定版本不符")
    # 核验完成后再替换目标，避免留下下载一半的资源。
    with NamedTemporaryFile(dir=DESTINATION, delete=False) as stream:
        temporary = Path(stream.name)
        try:
            stream.write(data)
            stream.close()
            temporary.replace(target)
        finally:
            temporary.unlink(missing_ok=True)
    return name + " · 已下载并核验"


if __name__ == "__main__":
    DESTINATION.mkdir(parents=True, exist_ok=True)
    try:
        with ThreadPoolExecutor(max_workers=4) as pool:
            for message in pool.map(prepare, RUNTIME["files"].items()):
                print(message)
    except (OSError, ValueError) as error:
        print("准备运行时失败。修复后重新运行本脚本，已核验的资源会复用。", error, file=sys.stderr)
        raise SystemExit(1)
