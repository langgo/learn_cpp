#!/usr/bin/env python3
"""Validate the course and replay examples with the browser's Go runner."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import sys
from urllib.parse import urlsplit

from serve import CONTENT, ROOT, Runner, load_course

CATALOG = ROOT / "CATALOG.md"


def ensure(condition, message):
    if not condition:
        raise ValueError(message)


def catalog_and_structure(course):
    seen = set()
    catalog = ["# Go 互动教程目录", "", "启动课程后可直接打开下列课节。", ""]
    for theme_number, theme in enumerate(course["themes"], 1):
        catalog.extend((f"## {theme_number} {theme['title']}", ""))
        for category_number, category in enumerate(theme["categories"], 1):
            catalog.extend((f"### {category_number} {category['title']}", ""))
            for index, lesson_id in enumerate(category["lessons"], 1):
                ensure(re.fullmatch(r"[a-z][a-z0-9-]*", lesson_id), f"无效 ID {lesson_id}")
                ensure(lesson_id not in seen, f"重复 ID {lesson_id}")
                lesson = course["lessons"][lesson_id]
                ensure(set(lesson["prerequisites"]) <= seen, f"{lesson_id} 先修尚未出现")
                seen.add(lesson_id)
                ensure(lesson["steps"], f"{lesson_id} 缺少讲解")
                for step in lesson["steps"]:
                    ensure(lesson["source"].count(step["anchor"]) == 1,
                           f"{lesson_id} 讲解定位未唯一匹配 {step['anchor']!r}")
                exp = lesson["experiment"]
                base = lesson["input"] if exp.get("target") == "input" else lesson["source"]
                ensure(base.count(exp["before"]) == 1, f"{lesson_id} 实验定位未唯一匹配 {exp['before']!r}")
                ensure(exp["before"] != exp["after"], f"{lesson_id} 实验没有变化")
                quiz = lesson["quiz"]
                ensure(quiz["revision"] >= 1 and 0 <= quiz["correct"] < len(quiz["options"]),
                       f"{lesson_id} 题目缺少有效版本或正确项")
                ensure(len(set(quiz["options"])) == len(quiz["options"]), f"{lesson_id} 选项重复")
                reference = urlsplit(lesson["reference"])
                ensure(reference.scheme == "https" and reference.netloc in ("go.dev", "pkg.go.dev"),
                       f"{lesson_id} 无效参考链接")
                if "challenge" in lesson:
                    challenge = lesson["challenge"]
                    names = [case["name"] for case in challenge["cases"]]
                    ensure(2 <= len(names) <= 8 and len(set(names)) == len(names),
                           f"{lesson_id} 用例数量或名称无效")
                    for step in lesson["steps"]:
                        ensure(challenge["starter"].count(step["anchor"]) == 1,
                               f"{lesson_id} 起始代码缺少讲解定位 {step['anchor']!r}")
                catalog.append(f"- [{index} {lesson['title']}](http://127.0.0.1:8768/#{lesson_id})")
            catalog.append("")
    ensure({folder.name for folder in (CONTENT / "lessons").iterdir() if folder.is_dir()} == seen,
           "目录与课节文件不一致")
    return "\n".join(catalog)


def assert_output(reply, expected):
    ensure(reply["stage"] == "run", f"编译失败 {reply}")
    result = reply["results"][0]
    ensure(result["code"] == 0 and not result["failure"] and not result["stderr"], f"运行失败 {result}")
    ensure(result["stdout"] == expected, f"输出 {result['stdout']!r}，预期 {expected!r}")


def verify_lesson(runner, lesson_id, lesson, write_output):
    source, data = lesson["source"], lesson["input"]
    mode = lesson.get("mode", "program")
    baseline = runner.execute(source, [data], mode=mode)
    expected = lesson["expected"]
    if write_output and baseline["stage"] == "run":
        output = baseline["results"][0]["stdout"]
        assert_output(baseline, output)
        (CONTENT / "lessons" / lesson_id / "expected.txt").write_text(output)
        expected = output
    assert_output(baseline, expected)
    exp = lesson["experiment"]
    if exp.get("target") == "input":
        data = data.replace(exp["before"], exp["after"], 1)
    else:
        source = source.replace(exp["before"], exp["after"], 1)
    variant = runner.execute(source, [data], mode=mode)
    if "diagnostic" in exp:
        ensure(variant["stage"] == "compile" and variant["code"] != 0 and not variant["failure"]
               and exp["diagnostic"] in variant["stderr"], f"编译诊断不符 {variant}")
    elif "runDiagnostic" in exp:
        ensure(variant["stage"] == "run", f"测试未运行 {variant}")
        result = variant["results"][0]
        ensure(result["code"] != 0 and not result["failure"]
               and exp["runDiagnostic"] in result["stdout"] + result["stderr"], f"测试失败原因不符 {variant}")
    else:
        assert_output(variant, exp["output"])

    if "challenge" not in lesson:
        return
    exercise = lesson["challenge"]
    cases = exercise["cases"]
    inputs = [case["input"] for case in cases]
    solution = runner.execute(lesson["source"], inputs)
    ensure(solution["stage"] == "run", f"参考实现不能编译 {solution}")
    for result, case in zip(solution["results"], cases):
        assert_output({"stage": "run", "results": [result]}, case["output"])
    known_wrong = (CONTENT / "lessons" / lesson_id / "wrong.txt").read_text()
    for attempt in (exercise["starter"], known_wrong):
        reply = runner.execute(attempt, [inputs[0]])
        ensure(reply["stage"] == "run", f"故意错误的实现未能运行 {reply}")
        result = reply["results"][0]
        ensure(not result["code"] and not result["failure"] and not result["stderr"]
               and result["stdout"] != cases[0]["output"], "多笔用例未识别错误实现")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--go", default="go")
    parser.add_argument("--lesson")
    parser.add_argument("--structure-only", action="store_true")
    parser.add_argument("--write-catalog", action="store_true")
    parser.add_argument("--write-output", action="store_true")
    args = parser.parse_args()
    course = load_course()
    try:
        catalog = catalog_and_structure(course)
        if args.write_catalog:
            CATALOG.write_text(catalog)
        else:
            ensure(CATALOG.read_text() == catalog, "目录过期，请执行 verify.py --write-catalog")
        print(f"目录、先修、定位及链接结构通过，共 {len(course['lessons'])} 节", flush=True)
        if args.structure_only:
            return
        runner = Runner(args.go)
        print(runner.version, "wasip1/wasm", flush=True)
        selection = course["lessons"]
        if args.lesson:
            selection = {args.lesson: selection[args.lesson]}
        errors = []
        with ThreadPoolExecutor(max_workers=2) as workers:
            tasks = {lesson_id: workers.submit(verify_lesson, runner, lesson_id, lesson, args.write_output)
                     for lesson_id, lesson in selection.items()}
            for lesson_id, task in tasks.items():
                try:
                    task.result()
                except (OSError, ValueError) as error:
                    errors.append(lesson_id)
                    print(f"FAIL {lesson_id} · {error}", file=sys.stderr, flush=True)
                else:
                    print(f"PASS {lesson_id}", flush=True)
        if errors:
            parser.exit(1, "失败课节 " + ", ".join(errors) + "\n")
    except (OSError, KeyError, RuntimeError, ValueError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
