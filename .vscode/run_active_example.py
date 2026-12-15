#!/usr/bin/env python3
"""按当前示例文件配置并构建对应 CMake target，供 VS Code 运行按钮使用。"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple, Sequence


LAUNCH_ROOT = Path("a-tour-of-cpp-3rd-edition/build/.vscode/active")


class Example(NamedTuple):
    edition: str
    source: Path
    project_dir: Path
    build_dir: Path
    target: str


def _relative_example(source: Path, project_dir: Path) -> Path | None:
    try:
        return source.relative_to(project_dir / "examples")
    except ValueError:
        return None


def resolve_example(source: Path, workspace: Path) -> Example:
    workspace = workspace.resolve()
    source = source.resolve()
    if source.suffix != ".cpp":
        raise ValueError("Run C++ File 仅支持带 main() 的 .cpp 示例")

    editions = (
        ("first", workspace / "a-tour-of-cpp-1st-edition"),
        ("third", workspace / "a-tour-of-cpp-3rd-edition"),
    )
    for edition, project_dir in editions:
        relative = _relative_example(source, project_dir)
        if relative is None:
            continue
        if not re.match(r"^\d{2}_\d{2}", source.stem):
            raise ValueError(f"{relative} 不是可独立运行的编号示例")
        text = source.read_text(encoding="utf-8")
        if not re.search(r"\bmain\s*\(", text):
            raise ValueError(f"{relative} 没有 main()，不是可独立运行的示例")

        return Example(
            edition=edition,
            source=source,
            project_dir=project_dir,
            build_dir=project_dir / "build",
            target=source.stem,
        )

    raise ValueError("当前文件不在第一版或第三版的 examples/ 目录中")


def _run(command: Sequence[str], cwd: Path) -> None:
    print("+", " ".join(command), flush=True)
    subprocess.run(command, cwd=cwd, check=True)


def configure(example: Example, workspace: Path) -> None:
    command = [
        "cmake",
        "-S",
        str(example.project_dir),
        "-B",
        str(example.build_dir),
        "-DCMAKE_BUILD_TYPE=Debug",
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
    ]
    if example.edition == "first":
        command.append("-DCMAKE_CXX_COMPILER=/usr/bin/clang++")
    else:
        command.extend(
            [
                "-DCMAKE_CXX_COMPILER=/opt/homebrew/opt/llvm@20/bin/clang++",
                "-DTOUR_STD_LLVM_ROOT=/opt/homebrew/opt/llvm@20",
                "-DTOUR_STD_MACOS_SDK=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk",
                "-DTOUR_STD_MACOS_MIN=26.0",
            ]
        )
    _run(command, workspace)

    if example.edition == "third":
        _run(
            [
                sys.executable,
                str(workspace / ".vscode/generate_compile_commands.py"),
                "--project-root",
                str(example.project_dir),
                "--build-dir",
                str(example.build_dir),
                "--output-dir",
                str(example.build_dir / "clangd"),
                "--llvm-root",
                "/opt/homebrew/opt/llvm@20",
                "--sdk",
                "/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk",
                "--deployment-target",
                "26.0",
            ],
            workspace,
        )


def build(example: Example, workspace: Path) -> tuple[Path, Path]:
    configure(example, workspace)
    _run(
        [
            "cmake",
            "--build",
            str(example.build_dir),
            "--target",
            example.target,
            "--parallel",
            "6",
        ],
        workspace,
    )
    result = subprocess.run(
        [
            "ctest",
            "--test-dir",
            str(example.build_dir),
            "--show-only=json-v1",
            "-R",
            f"^{re.escape(example.target)}$",
        ],
        check=True,
        stdout=subprocess.PIPE,
        text=True,
    )
    tests = json.loads(result.stdout)["tests"]
    if len(tests) != 1 or not tests[0].get("command"):
        raise RuntimeError(f"CMake 未为 {example.target} 注册可运行的文件")
    test = tests[0]
    executable = Path(test["command"][0]).resolve()
    working_directory = next(
        (Path(item["value"]) for item in test["properties"] if item["name"] == "WORKING_DIRECTORY"),
        None,
    )
    if not executable.is_file() or working_directory is None or not working_directory.is_dir():
        raise RuntimeError(f"CMake 的可执行文件或工作目录不存在：{example.target}")
    return executable, working_directory


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", required=True, type=Path)
    parser.add_argument("--workspace", required=True, type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--prepare-launch", action="store_true")
    mode.add_argument("--launch-path", choices=("program", "cwd"))
    args = parser.parse_args()
    workspace = args.workspace.resolve()
    try:
        source = args.source
        if args.launch_path and source == Path("-"):
            source = Path(sys.stdin.read())
        launch_file = None
        if args.prepare_launch or args.launch_path:
            relative_source = source.resolve().relative_to(workspace)
            launch_file = workspace / LAUNCH_ROOT / relative_source / "launch.json"
            if args.launch_path:
                if not launch_file.is_file():
                    raise RuntimeError(f"当前示例没有成功的构建记录：{relative_source}")
                paths = json.loads(launch_file.read_text(encoding="utf-8"))
                print(Path(paths[args.launch_path]).resolve(strict=True))
                return 0
            launch_file.unlink(missing_ok=True)
        example = resolve_example(source, workspace)
        executable, working_directory = build(example, workspace)
        if launch_file is not None:
            launch_file.parent.mkdir(parents=True, exist_ok=True)
            temporary = launch_file.with_suffix(".tmp")
            temporary.write_text(
                json.dumps({"program": str(executable), "cwd": str(working_directory)}),
                encoding="utf-8",
            )
            temporary.replace(launch_file)
    except (OSError, ValueError, KeyError, RuntimeError, subprocess.CalledProcessError) as error:
        print(f"Run C++ File 失败：{error}", file=sys.stderr)
        return 2
    print(f"已准备 {example.target}: {executable}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
