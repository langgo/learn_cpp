#!/usr/bin/env python3
"""补齐 CMake 自定义模块命令未导出的 clangd 编译数据库条目。"""

from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Dict, List


CompileEntry = Dict[str, object]


def _load_base_database(build_dir: Path) -> Dict[Path, CompileEntry]:
    database = build_dir / "compile_commands.json"
    entries = json.loads(database.read_text(encoding="utf-8"))
    return {Path(str(entry["file"])).resolve(): entry for entry in entries}


def _common_arguments(compiler: Path) -> List[str]:
    return [
        str(compiler),
        "-std=c++23",
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-Wshadow",
        "-UNDEBUG",
        "-pthread",
    ]


def _std_module_arguments(
    compiler: Path,
    source_text: str,
    build_dir: Path,
    llvm_root: Path,
    sdk: Path,
    deployment_target: str,
) -> List[str]:
    arguments = _common_arguments(compiler)
    arguments.extend([
        "-fexperimental-library",
        "-stdlib=libc++",
        "-nostdinc++",
        "-isystem",
        str(llvm_root / "include/c++/v1"),
        "-isysroot",
        str(sdk),
        f"-mmacosx-version-min={deployment_target}",
        f"-fmodule-file=std={build_dir / 'modules/std.pcm'}",
    ])
    if "import std.compat;" in source_text:
        arguments.append(
            f"-fmodule-file=std.compat={build_dir / 'modules/std.compat.pcm'}"
        )
    return arguments


def _custom_module_arguments(
    relative_path: str,
    compiler: Path,
    build_dir: Path,
) -> List[str]:
    arguments = _common_arguments(compiler)
    module_dir = build_dir / "modules"

    dependencies = {
        "examples/03_modularity/named_module/user.cpp": (
            f"-fmodule-file=tour_samples={module_dir / 'tour_samples.pcm'}"
        ),
        "examples/20_standard_library_modules/20_04_named_library_exports.cpp": (
            f"-fmodule-file=tour_facilities={module_dir / 'tour_facilities.pcm'}"
        ),
        "examples/20_standard_library_modules/20_04_header_unit_reexport.cpp": (
            f"-fmodule-file=tour_header={module_dir / 'tour_header.pcm'}"
        ),
        "examples/20_standard_library_modules/20_05_header_unit_macro_visibility.cpp": (
            f"-fmodule-file={module_dir / 'advice_values.pcm'}"
        ),
        "examples/20_standard_library_modules/tour_header.cppm": (
            f"-fmodule-file={module_dir / 'header_values.pcm'}"
        ),
    }
    if relative_path in dependencies:
        arguments.append(dependencies[relative_path])
    if relative_path.endswith(".cppm"):
        arguments.append("--precompile")
    return arguments


def _uses_custom_module_backend(relative_path: str) -> bool:
    return (
        relative_path.startswith("examples/03_modularity/named_module/")
        or relative_path
        in {
            "examples/20_standard_library_modules/20_04_named_library_exports.cpp",
            "examples/20_standard_library_modules/20_04_header_unit_reexport.cpp",
            "examples/20_standard_library_modules/20_05_header_unit_macro_visibility.cpp",
            "examples/20_standard_library_modules/tour_facilities.cppm",
            "examples/20_standard_library_modules/tour_header.cppm",
        }
    )


def generate_database(
    project_root: Path,
    build_dir: Path,
    llvm_root: Path,
    sdk: Path,
    deployment_target: str,
) -> List[CompileEntry]:
    project_root = project_root.resolve()
    build_dir = build_dir.resolve()
    llvm_root = llvm_root.resolve()
    sdk = sdk.resolve()
    compiler = llvm_root / "bin/clang++"
    base_entries = _load_base_database(build_dir)
    generated: List[CompileEntry] = []

    sources = sorted(project_root.glob("examples/**/*.cpp"))
    sources.extend(sorted(project_root.glob("examples/**/*.cppm")))
    for source in sorted(path.resolve() for path in sources):
        if source in base_entries:
            generated.append(base_entries[source])
            continue

        relative_path = source.relative_to(project_root).as_posix()
        source_text = source.read_text(encoding="utf-8")
        if _uses_custom_module_backend(relative_path):
            arguments = _custom_module_arguments(relative_path, compiler, build_dir)
        elif "import std;" in source_text or "import std.compat;" in source_text:
            arguments = _std_module_arguments(
                compiler,
                source_text,
                build_dir,
                llvm_root,
                sdk,
                deployment_target,
            )
        else:
            arguments = _common_arguments(compiler)

        arguments.extend(["-c", str(source)])
        generated.append(
            {
                "directory": str(build_dir),
                "file": str(source),
                "arguments": arguments,
            }
        )

    return generated


def write_database(entries: List[CompileEntry], output_dir: Path) -> Path:
    output_dir = output_dir.resolve()
    output_dir.mkdir(parents=True, exist_ok=True)
    output = output_dir / "compile_commands.json"
    temporary = output_dir / "compile_commands.json.tmp"
    temporary.write_text(
        json.dumps(entries, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8",
    )
    temporary.replace(output)
    return output


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--project-root", required=True, type=Path)
    parser.add_argument("--build-dir", required=True, type=Path)
    parser.add_argument("--output-dir", required=True, type=Path)
    parser.add_argument("--llvm-root", required=True, type=Path)
    parser.add_argument("--sdk", required=True, type=Path)
    parser.add_argument("--deployment-target", required=True)
    args = parser.parse_args()

    entries = generate_database(
        project_root=args.project_root,
        build_dir=args.build_dir,
        llvm_root=args.llvm_root,
        sdk=args.sdk,
        deployment_target=args.deployment_target,
    )
    output = write_database(entries, args.output_dir)
    print(f"wrote {len(entries)} compile commands to {output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
