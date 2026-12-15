"""Check the source, regenerate the index, and reproduce all course examples."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import subprocess
import sys
from threading import Lock

from serve import ROOT, run_lesson


CONTENT = ROOT / 'content'
SLUG = re.compile(r'[a-z0-9]+(?:-[a-z0-9]+)*')


def require(condition, location, reason):
    if not condition:
        raise ValueError(f'{location}: {reason}')


def read_course():
    manifest = json.loads((CONTENT / 'course.json').read_text(encoding='utf-8'))
    index = [f"# {manifest['title']}目录", '', '每节都可在本机服务启动后打开、编辑和运行。', '']
    chapters = manifest['chapters']
    require(chapters and len(set(chapters)) == len(chapters), 'course.json', '章节清单为空或含重复')
    seen = set()
    records = []
    for number, directory in enumerate(chapters, 1):
        require(SLUG.fullmatch(directory), directory, '章节目录格式无效')
        path = CONTENT / directory / 'chapter.json'
        chapter = json.loads(path.read_text(encoding='utf-8'))
        require(chapter['title'] and chapter['summary'] and chapter['lessons'], directory, '章节资料不完整')
        index += [f"## {number:02} {chapter['title']}", '', chapter['summary'], '']
        for position, lesson in enumerate(chapter['lessons'], 1):
            ident = lesson['id']
            require(SLUG.fullmatch(ident) and ident not in seen, ident, '课节 ID 无效或重复')
            require(set(lesson['prerequisites']).issubset(seen), ident, '先修课须在目录前方')
            seen.add(ident)
            prefix = path.parent / 'examples' / ident
            source = prefix.with_suffix('.py').read_text(encoding='utf-8')
            validate_lesson(lesson, source, prefix)
            index.append(f"- [{number:02}.{position:02} {lesson['title']}](index.html#{ident})")
            records.append((path, prefix, lesson, source))
        index.append('')
    return '\n'.join(index), records


def validate_lesson(lesson, source, prefix):
    ident = lesson['id']
    compile(source, ident + '.py', 'exec')
    require(lesson['title'] and lesson['question'], ident, '缺少任务问题')
    require(len(lesson['steps']) >= 2, ident, '至少两个可定位的讲解步骤')
    for step in lesson['steps']:
        require(step['title'] and step['explanation'] and step['focus']
                and source.count(step['focus']) == 1, ident, f"讲解定位必须唯一：{step['focus']!r}")
    experiment = lesson['experiment']
    require(experiment['prompt'] and experiment['from'] and experiment['from'] != experiment['to']
            and source.count(experiment['from']) == 1, ident, '实验须精确替换一处代码')
    quiz = lesson['quiz']
    choices = quiz['choices']
    require(len(choices) >= 2 and len(set(choices)) == len(choices) and quiz['question']
            and quiz['explanation'] and 0 <= quiz['answer'] < len(choices), ident, '理解题不完整')
    require(lesson['references'] and all(ref['url'].startswith('https://') and ref['label']
            for ref in lesson['references']), ident, '缺少参考链接')
    if 'challenge' in lesson:
        challenge = lesson['challenge']
        cases = challenge['cases']
        require(challenge['goal'] and challenge['hint'] and len({case['input'] for case in cases}) >= 3,
                ident, '练习需要说明、提示和三个不同的用例输入')
        for case in cases:
            require(case['name'] and case['output'], ident, '练习用例缺少名称或预期输出')
        starter = prefix.with_suffix('.starter.py')
        compile(starter.read_text(encoding='utf-8'), starter.name, 'exec')


def execute(code, inputs):
    return run_lesson(code, inputs, 'verify', {}, {}, Lock())


def accepted_stderr(result, lesson):
    stderr = result['stderr']
    allowance = lesson.get('allowedStderr')
    return not stderr or (allowance and re.fullmatch(allowance, stderr))


def verify(record, refresh):
    _, prefix, lesson, source = record
    ident = lesson['id']
    cases = lesson.get('challenge', {}).get('cases', [])
    input_text = cases[0]['input'] if cases else ''
    original = execute(source, input_text)
    require(not original['diagnostic'] and accepted_stderr(original, lesson) and original['output'],
            ident, f'原例执行失败或无输出\n{original}')
    output_file = prefix.with_suffix('.out')
    if not refresh:
        require(output_file.read_text(encoding='utf-8') == original['output'],
                ident, f"原例输出不符。实测为 {original['output']!r}")
    experiment = lesson['experiment']
    changed = source.replace(experiment['from'], experiment['to'], 1)
    variant = execute(changed, input_text)
    expected_error = experiment.get('error')
    if expected_error:
        diagnostic = variant['diagnostic']
        require(diagnostic and diagnostic['type'].rsplit('.', 1)[-1] == expected_error,
                ident, f'实验应抛出 {expected_error}\n{variant}')
        if 'errorMessage' in experiment:
            require(experiment['errorMessage'] in diagnostic['message'], ident, f'实验异常原因为 {diagnostic}')
    else:
        require(not variant['diagnostic'] and accepted_stderr(variant, lesson) and variant['output'] != original['output'],
                ident, f'实验执行失败或没有可观察变化\n{variant}')
        if not refresh:
            require(experiment.get('output') == variant['output'], ident, f"实验输出不符。实测为 {variant['output']!r}")
    for index, case in enumerate(cases):
        result = original if index == 0 else execute(source, case['input'])
        require(not result['diagnostic'] and not result['stderr'] and result['output'] == case['output'],
                ident, f"用例 {case['name']} 失败。实测 {result}")
    return original['output'], variant['output'], len(cases)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write-catalog', action='store_true')
    parser.add_argument('--structure-only', action='store_true')
    parser.add_argument('--lesson', action='append', default=[], help='可重复指定要实跑的课节 ID')
    parser.add_argument('--refresh-output', action='store_true', help='实跑并更新指定课节的参考输出')
    args = parser.parse_args()
    if args.refresh_output and (not args.lesson or args.structure_only):
        parser.error('--refresh-output 需要 --lesson，且不能搭配 --structure-only')
    index, records = read_course()
    target = ROOT / 'CATALOG.md'
    if args.write_catalog:
        target.write_text(index, encoding='utf-8')
    else:
        require(target.read_text(encoding='utf-8') == index, target, '目录过期，请加 --write-catalog')
    print(f'{len(records)} 节的目录、先修、定位与课件结构通过', flush=True)
    if args.structure_only:
        for _, prefix, lesson, _ in records:
            require(prefix.with_suffix('.out').is_file(), lesson['id'], '缺少参考输出')
            experiment = lesson['experiment']
            require('output' in experiment or 'error' in experiment, lesson['id'], '缺少实验预期')
        return
    import torch
    version = next(line.split('==', 1)[1] for line in (ROOT / 'requirements.txt').read_text().splitlines()
                   if line.startswith('torch=='))
    require(torch.__version__.split('+', 1)[0] == version, 'PyTorch', f'需要 {version}，当前 {torch.__version__}')
    selected = set(args.lesson)
    active = [record for record in records if not selected or record[2]['id'] in selected]
    require(not selected or selected == {record[2]['id'] for record in active}, '--lesson', '含未知课节 ID')
    results = []
    failures = []
    with ThreadPoolExecutor(max_workers=3) as pool:
        pending = [pool.submit(verify, record, args.refresh_output) for record in active]
        for record, future in zip(active, pending, strict=True):
            try:
                results.append(future.result())
            except (KeyError, OSError, SyntaxError, TypeError, ValueError, subprocess.TimeoutExpired) as error:
                failures.append((record[2]['id'], error))
    if failures:
        for ident, error in failures:
            print(f'{ident} 验证失败\n{error}', file=sys.stderr)
        print(f'原例和实验均通过 {len(results)}/{len(active)} 节', file=sys.stderr)
        sys.exit(1)
    used_chapters = {}
    if args.refresh_output:
        for (path, prefix, lesson, _), (original, variant, _) in zip(active, results, strict=True):
            prefix.with_suffix('.out').write_text(original, encoding='utf-8')
            if 'error' not in lesson['experiment']:
                chapter = used_chapters.get(path)
                if chapter is None:
                    chapter = used_chapters[path] = json.loads(path.read_text(encoding='utf-8'))
                updated = next(entry for entry in chapter['lessons'] if entry['id'] == lesson['id'])
                updated['experiment']['output'] = variant
        for path, chapter in used_chapters.items():
            path.write_text(json.dumps(chapter, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(f'PyTorch {torch.__version__}：原例 {len(active)}，实验 {len(active)}，练习用例 {sum(x[2] for x in results)}，全部通过')


if __name__ == '__main__':
    try:
        main()
    except (KeyError, OSError, SyntaxError, TypeError, ValueError, subprocess.TimeoutExpired) as error:
        print(error, file=sys.stderr)
        sys.exit(1)
