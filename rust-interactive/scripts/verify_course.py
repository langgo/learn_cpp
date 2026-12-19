"""Validate formal Rust examples through the same runner as the browser."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re

from course import ROOT, load_course, validate_structure
from runner import Runner, SCRATCH, tool


def normalized(text):
    return re.sub(r'finished in [0-9.]+s', 'finished in <time>s', text)


def matches(result, expected, action='run'):
    failures = []
    if result['status'] != expected.get('status', 'complete'):
        failures.append('执行状态不符')
    if 'exit_code' in expected and result['exit_code'] != expected['exit_code']:
        failures.append('退出状态不符')
    if 'stdout' in expected and normalized(result['stdout']) != normalized(expected['stdout']):
        failures.append('输出不符')
    def fragments(value):
        return [value] if isinstance(value, str) else value

    for text in fragments(expected.get('stdout_contains', [])):
        if text not in result['stdout']:
            failures.append('缺少预期输出片段 ' + text)
    for text in fragments(expected.get('stdout_absent', [])):
        if text in result['stdout']:
            failures.append('出现不应存在的输出片段 ' + text)
    if 'diagnostic' in expected and expected['diagnostic'] not in result['stderr'] and not any(d.get('code') == expected['diagnostic'] for d in result['diagnostics']):
        failures.append('缺少预期编译诊断')
    if 'stderr_contains' in expected and expected['stderr_contains'] not in result['stderr']:
        failures.append('缺少预期运行错误')
    if expected.get('warnings') is not None:
        for warning in expected['warnings']:
            if warning not in result['stderr']:
                failures.append('缺少预期警告 ' + warning)
    if 'commands' in expected:
        actual = result.get('commands', [])
        if len(actual) != len(expected['commands']):
            failures.append('操作回执数量不符')
        for index, (receipt, contract) in enumerate(zip(actual, expected['commands']), 1):
            failures += [f'操作{index}: ' + error for error in matches(receipt, contract, action)]
    return failures


def verify_lesson(lesson):
    runner = Runner()
    files = lesson['source_files']
    action = lesson.get('action', 'run')
    original = runner.execute(files, action=action, profile=lesson.get('profile', 'std'),
                              input_text=lesson.get('input', ''), args=lesson.get('args', []), commands=lesson.get('commands'))
    failures = matches(original, lesson.get('original_expect', {'exit_code': 0, 'stdout': lesson['expected']}), action)
    if any(d['level'] == 'warning' for d in original['diagnostics']) and not lesson.get('original_expect', {}).get('warnings'):
        failures.append('有效原例产生未声明的编译警告')
    experiment = lesson['experiment']
    changed = dict(files)
    if changed[experiment['file']].count(experiment['from']) != 1:
        failures.append('实验改动位置不唯一')
        variant = None
    else:
        changed[experiment['file']] = changed[experiment['file']].replace(experiment['from'], experiment['to'], 1)
        variant = runner.execute(changed, action=experiment.get('action', action), profile=lesson.get('profile', 'std'),
                                 input_text=experiment.get('input', lesson.get('input', '')), args=experiment.get('args', lesson.get('args', [])),
                                 commands=experiment.get('commands', lesson.get('commands')))
        failures += ['实验: ' + f for f in matches(variant, experiment['expect'])]
    return {'id': lesson['id'], 'passed': not failures, 'failures': failures, 'original': original, 'variant': variant}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--lesson', action='append', default=[])
    parser.add_argument('--domain', action='append', default=[])
    parser.add_argument('--all', action='store_true')
    parser.add_argument('--structure-only', action='store_true')
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--report', type=Path, default=SCRATCH.parent / 'reports' / 'course-verification.json')
    args = parser.parse_args()
    course = load_course()
    errors = validate_structure(course, complete=args.all) if not args.domain else []
    if errors:
        print(json.dumps({'structure_errors': errors}, ensure_ascii=False, indent=2))
        raise SystemExit(1)
    selected = [course['lessons'][id] for id in args.lesson] if args.lesson else [
        lesson for lesson in course['lessons'].values() if not args.domain or lesson['domain'] in args.domain]
    results = [] if args.structure_only else list(ThreadPoolExecutor(max_workers=args.jobs).map(verify_lesson, selected))
    report = {'source': str(ROOT / 'content'), 'rustc': tool('rustc'), 'lessons': len(course['lessons']),
              'structure_checked': not bool(args.domain), 'selected_domains': args.domain,
              'verified': len(results), 'passed': sum(r['passed'] for r in results), 'results': results}
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n')
    print(json.dumps({k: v for k, v in report.items() if k != 'results'}, ensure_ascii=False))
    for result in results:
        if not result['passed']:
            print(result['id'], '; '.join(result['failures']))
    if any(not r['passed'] for r in results):
        raise SystemExit(1)


if __name__ == '__main__':
    main()
