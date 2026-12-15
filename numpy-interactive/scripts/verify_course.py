"""Validate the authored lessons and reproduce their examples with a pinned NumPy."""

import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile
from urllib.parse import urlparse


ROOT = Path(__file__).resolve().parent.parent
CONTENT = ROOT / "content"
KEY = re.compile(r"^[a-z0-9]+(?:-[a-z0-9]+)*$")


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def require(condition, where, message):
    if not condition:
        raise ValueError(f"{where}: {message}")


def catalog_and_lessons():
    manifest = read_json(CONTENT / "course.json")
    seen = set()
    all_lessons = []
    catalog = ["# NumPy 互动教程目录", "", "从数组到可复现的数据处理。每节可在网页中编辑和运行。", ""]
    directories = manifest["chapters"]
    require(len(directories) == len(set(directories)), "course.json", "章节目录重复")
    require(manifest["title"] and directories, "course.json", "缺少标题或章节")
    for chapter_number, directory in enumerate(directories, 1):
        require(KEY.fullmatch(directory), directory, "章节目录格式错误")
        folder = CONTENT / directory
        chapter = read_json(folder / "chapter.json")
        require(chapter["title"] and chapter["summary"] and chapter["lessons"], directory, "章节资料不完整")
        catalog.extend([f"## {chapter_number:02} {chapter['title']}", "", chapter["summary"], ""])
        for number, lesson in enumerate(chapter["lessons"], 1):
            identifier = lesson["id"]
            require(KEY.fullmatch(identifier) and identifier not in seen, identifier, "课节 ID 无效或重复")
            require(set(lesson.get("prerequisites", [])).issubset(seen), identifier, "先修课须在目录前方")
            seen.add(identifier)
            prefix = folder / "examples" / identifier
            source = prefix.with_suffix(".py").read_text(encoding="utf-8")
            expected = prefix.with_suffix(".out").read_text(encoding="utf-8")
            require(lesson["title"] and lesson["question"] and expected, identifier, "缺少问题或参考输出")
            require(len(lesson["steps"]) >= 2, identifier, "需要能逐步追踪的讲解")
            for step in lesson["steps"]:
                require(step["title"] and step["explanation"] and step["focus"], identifier, "讲解步骤不完整")
                require(source.count(step["focus"]) == 1, identifier, "讲解定位必须在原例中唯一匹配")
            variant = lesson["experiment"]
            require(variant["prompt"] and variant["from"] and variant["from"] != variant["to"], identifier, "实验须包含一处有效改动")
            require(source.count(variant["from"]) == 1, identifier, "实验位置必须唯一")
            if variant.get("browserError"):
                require(variant.get("browserErrorMessage") and variant["browserErrorMessage"] in variant["prompt"],
                        identifier, "网页限制须说明实际诊断并写进实验提示")
            quiz = lesson["quiz"]
            require(quiz["question"] and quiz["explanation"] and len(quiz["choices"]) >= 2, identifier, "理解题不完整")
            require(0 <= quiz["answer"] < len(quiz["choices"]), identifier, "理解题答案越界")
            require(lesson["references"], identifier, "缺少出处")
            for ref in lesson["references"]:
                url = urlparse(ref["url"])
                require(ref["label"] and url.scheme == "https" and url.netloc, identifier, "来源链接无效")
            challenge = lesson.get("challenge")
            if challenge:
                starter = (folder/"examples"/(identifier+".starter.py")).read_text(encoding="utf-8")
                compile(starter, identifier + ".starter.py", "exec")
                require(len(challenge["cases"]) >= 3, identifier, "练习至少覆盖三个不同输入")
                require(challenge["cases"][0]["output"] == expected, identifier, "参考输出必须匹配首个用例")
            all_lessons.append((lesson, source, expected))
            catalog.append(f"- [{chapter_number:02}.{number:02} {lesson['title']}](index.html#{identifier})")
        catalog.append("")
    return "\n".join(catalog), all_lessons


def run(code, inputs, directory):
    path = Path(directory) / "lesson.py"
    path.write_text(code, encoding="utf-8")
    return subprocess.run(
        [sys.executable, "-B", "-Werror", str(path)], input=inputs, cwd=directory,
        capture_output=True, text=True, timeout=15,
    )


def validate_examples(records, expected_version):
    import numpy
    require(numpy.__version__ == expected_version, "NumPy", f"本机复验需要 {expected_version}，当前是 {numpy.__version__}")
    count = failures = cases_run = 0
    with tempfile.TemporaryDirectory() as work:
        for lesson, source, expected in records:
            identifier = lesson["id"]
            cases = lesson.get("challenge", {}).get("cases", [])
            inputs = cases[0]["input"] if cases else ""
            result = run(source, inputs, work)
            require(result.returncode == 0 and not result.stderr and result.stdout == expected,
                    identifier, f"原例输出不匹配。stdout={result.stdout!r} stderr={result.stderr!r}")
            count += 1
            variant = lesson["experiment"]
            new_code = source.replace(variant["from"], variant["to"], 1)
            result = run(new_code, inputs, work)
            if variant.get("error"):
                exception_line = r"^(?:[A-Za-z_]\w*\.)*" + re.escape(variant["error"]) + r":"
                require(result.returncode != 0 and re.search(exception_line, result.stderr, re.M),
                        identifier, f"预期 {variant['error']}，实际 {result.stderr!r}")
                failures += 1
            else:
                require(result.returncode == 0 and not result.stderr and result.stdout != expected,
                        identifier, f"实验应产生可观察变化。stdout={result.stdout!r} stderr={result.stderr!r}")
            for case in cases:
                result = run(source, case["input"], work)
                require(result.returncode == 0 and not result.stderr and result.stdout == case["output"],
                        identifier, f"练习用例 {case['name']} 输出不匹配")
                cases_run += 1
    print(f"NumPy {numpy.__version__}: {count} 个原例、{count} 个实验（{failures} 个预期异常）、{cases_run} 个练习用例通过")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write-catalog", action="store_true", help="根据课件源更新 CATALOG.md")
    parser.add_argument("--structure-only", action="store_true", help="只检查课件与目录")
    parser.add_argument("--numpy-version", default=read_json(ROOT / "vendor" / "runtime.json")["numpy"],
                        help="验证指定 NumPy 版本，默认使用网页运行版本")
    options = parser.parse_args()
    catalog, records = catalog_and_lessons()
    target = ROOT / "CATALOG.md"
    if options.write_catalog:
        target.write_text(catalog, encoding="utf-8")
    else:
        require(target.is_file() and target.read_text(encoding="utf-8") == catalog,
                "CATALOG.md", "目录过期，请使用 --write-catalog 重新生成")
    print(f"{len(records)} 节的目录、先修、定位与题目结构通过")
    if not options.structure_only:
        validate_examples(records, options.numpy_version)


if __name__ == "__main__":
    try:
        main()
    except (KeyError, OSError, TypeError, ValueError, subprocess.TimeoutExpired) as error:
        print(error, file=sys.stderr)
        sys.exit(1)
