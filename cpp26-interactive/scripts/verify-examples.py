# -*- coding: utf-8 -*-
"""Compile and run course examples, retaining observations and latest attempts separately."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
import hashlib
import json
import re
import shlex
import subprocess
import sys
import tempfile
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

from execution_cache import cache_key, read_json, report_lock, timestamp, write_json

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_COMPILER = 'g162'
FLAGS = '-Wall -Wextra -pedantic -pthread'
ANSI = re.compile(r'\x1b\[[0-?]*[ -/]*[@-~]')
PASSED = {'passed', 'feature-detection'}
# Match JavaScript trimEnd() used by the practice checks.
OUTPUT_TRAILING = '\t\n\v\f\r \u00a0\u1680\u2000\u2001\u2002\u2003\u2004\u2005\u2006\u2007\u2008\u2009\u200a\u2028\u2029\u202f\u205f\u3000\ufeff'


@dataclass(frozen=True)
class Job:
    lesson: dict
    compiler: str
    options: str
    stdin: str
    expected: tuple
    fallbacks: tuple
    standard: int
    label: str = None

    @property
    def signature(self):
        return dict(compiler=self.compiler, source=self.lesson['code'], options=self.options, stdin=self.stdin)

    @property
    def request_key(self):
        return cache_key(self.lesson['code'], self.options, self.stdin, self.compiler)

    @property
    def receipt_key(self):
        return (self.lesson['id'], self.label) if self.label is not None else self.lesson['id']

    @property
    def identity(self):
        return dict(id=self.lesson['id'], compiler=self.compiler, options=self.options, input=self.stdin,
                    sourceSha256=hashlib.sha256(self.lesson['code'].encode()).hexdigest())


def make_job(lesson, minimum=False, compiler=None, case=None):
    standard = lesson['standard'] if minimum else 26
    options = f'-std=c++{standard} {FLAGS} ' + lesson.get('flags', '')
    compiler = compiler or lesson.get('compiler') or DEFAULT_COMPILER
    if case is not None:
        return Job(lesson, compiler, options, case['stdin'], (case['output'],), (), standard, case['label'])
    expected = [lesson['expected']]
    fallbacks = list(lesson.get('fallbackOutputs', []))
    if minimum:
        expected.extend(lesson.get('minimumExpectedOutputs', []))
        fallbacks.extend(lesson.get('minimumFallbackOutputs', []))
    return Job(lesson, compiler, options, lesson.get('stdin', ''), tuple(expected), tuple(fallbacks), standard)


def response_text(payload, field):
    lines = payload.get(field, [])
    if not isinstance(lines, list) or not all(isinstance(line, dict) and isinstance(line.get('text'), str) for line in lines):
        raise ValueError(f'{field} 不是有效的输出行列表')
    return ANSI.sub('', '\n'.join(line['text'] for line in lines))


def execution_result(build, execution):
    if not isinstance(build, dict) or not isinstance(execution, dict):
        raise ValueError('构建或执行结果不是对象')
    if type(build.get('code')) is not int or type(execution.get('code')) is not int:
        raise ValueError('构建或执行结果缺少整数退出码')
    did_execute = execution.get('didExecute')
    if type(did_execute) is not bool:
        raise ValueError('执行结果缺少 didExecute')
    for stage in (build, execution):
        for field in ('timedOut', 'truncated'):
            if field in stage and type(stage[field]) is not bool:
                raise ValueError(f'{field} 不是布尔值')
    observation = dict(compileExitCode=build['code'], didExecute=did_execute,
                       exitCode=execution['code'] if did_execute else None,
                       output=response_text(execution, 'stdout'), diagnostics=response_text(build,'stderr'),
                       stderr=response_text(execution, 'stderr') if did_execute else '', verifiedAt=timestamp())
    if build.get('timedOut') or execution.get('timedOut'):
        return observation, 'timeout', '编译或执行超时'
    if build.get('truncated') or execution.get('truncated'):
        return observation, 'truncated', '编译或执行结果被截断'
    if build['code'] != 0:
        return observation, 'compile-error', f'构建退出码 {build["code"]}'
    if observation['diagnostics'].strip():
        return observation, 'compiler-diagnostics', '构建报告了编译诊断'
    if not did_execute:
        return observation, 'not-executed', '程序未启动'
    if execution['code'] != 0:
        return observation, 'runtime-error', f'程序退出码 {execution["code"]}'
    return observation, 'passed', None


def parse_remote(response):
    if not isinstance(response, dict):
        raise ValueError('编译服务响应不是对象')
    execution = response.get('execResult', response)
    build = response.get('buildResult', response)
    return execution_result(build, execution)


def matches_request(job, row):
    return isinstance(row, dict) and all(row.get(key) == value for key, value in job.identity.items() if key != 'id')


def prior_observation(job, rows):
    for row in rows:
        if not matches_request(job, row):
            continue
        if (row.get('didExecute') is not True or type(row.get('exitCode')) is not int
                or type(row.get('compileExitCode')) is not int or row['exitCode'] != 0
                or row['compileExitCode'] != 0 or not isinstance(row.get('output'), str)
                or not isinstance(row.get('verifiedAt'), str) or not row['verifiedAt']
                or row.get('diagnostics') not in (None, '')):
            continue
        return {key: row.get(key) for key in ('compileExitCode','didExecute','exitCode','output','diagnostics','stderr','verifiedAt')}
    return None


def run_remote(job):
    payload = {'source': job.lesson['code'], 'lang': 'c++', 'allowStoreCodeDebug': False,
               'options': {'userArguments': job.options, 'compilerOptions': {'executorRequest': True},
                           'filters': {'execute': True}, 'executeParameters': {'args': [], 'stdin': job.stdin}}}
    compiler = urllib.parse.quote(job.compiler, safe='')
    request = urllib.request.Request(f'https://godbolt.org/api/compiler/{compiler}/compile', data=json.dumps(payload).encode(),
                                     headers={'Content-Type': 'application/json', 'Accept': 'application/json'})
    with urllib.request.urlopen(request, timeout=90) as result:
        response = json.load(result)
    return response


def local_invocation(command, cwd, stdin=None):
    result = subprocess.run(command, cwd=cwd, input=stdin, capture_output=True, encoding='utf-8', errors='replace', timeout=90)
    return dict(code=result.returncode, stdout=[{'text': result.stdout}], stderr=[{'text': result.stderr}])


def run_local(job, cxx, scratch):
    with tempfile.TemporaryDirectory(dir=scratch) as folder:
        directory = Path(folder)
        (directory / 'main.cpp').write_text(job.lesson['code'], encoding='utf-8')
        executable = directory / 'program'
        build = local_invocation([cxx, *shlex.split(job.options), 'main.cpp', '-o', str(executable)], directory)
        if build['code'] == 0:
            execution = local_invocation([str(executable)], directory, job.stdin)
            execution['didExecute'] = True
        else:
            execution = dict(code=build['code'], didExecute=False)
    return execution_result(build, execution)


def observe(job, cache, cxx, fresh, prior):
    saved = cache / (job.request_key + '.json')
    if not fresh:
        cached = read_json(saved)
        if (not cxx and cached.get('request') == job.signature
                and isinstance(cached.get('verifiedAt'), str) and cached['verifiedAt']):
            try:
                observation, status, _ = parse_remote(cached.get('response'))
                if status == 'passed':
                    observation['verifiedAt'] = cached['verifiedAt']
                    return observation, 'passed', None, True
            except ValueError:
                pass
        previous = prior_observation(job, prior)
        if previous is not None:
            return previous, 'passed', None, True
    try:
        if cxx:
            observation, status, error = run_local(job, cxx, cache.parent)
        else:
            response = run_remote(job)
            observation, status, error = parse_remote(response)
            if status == 'passed':
                write_json(saved, dict(request=job.signature, response=response, verifiedAt=observation['verifiedAt']))
        return observation, status, error, False
    except (TimeoutError, subprocess.TimeoutExpired) as error:
        return {}, 'timeout', str(error) or '编译或执行超时', False
    except urllib.error.URLError as error:
        status = 'timeout' if isinstance(error.reason, TimeoutError) else 'service-error'
        return {}, status, str(error), False
    except OSError as error:
        return {}, 'service-error', str(error) or '无法执行编译请求', False
    except ValueError as error:
        return {}, 'invalid-response', str(error), False


def classify(job, observed, minimum):
    observation, status, error, reused = observed
    if status == 'passed':
        output = observation['output'].rstrip(OUTPUT_TRAILING)
        if output in [value.rstrip(OUTPUT_TRAILING) for value in job.expected]:
            path = 'program'
        elif output in [value.rstrip(OUTPUT_TRAILING) for value in job.fallbacks]:
            path, status = 'feature-detection', 'feature-detection'
        else:
            status = 'output-mismatch'
            error = f'输出不匹配\n期望：{job.expected[0]}\n实际：{observation["output"]}'
    identity = job.identity
    if minimum:
        identity['standard'] = job.standard
    attempt = {**identity, **observation, 'attemptedAt': timestamp(), 'status': status, 'reused': reused}
    if job.label is not None:
        attempt['label'] = job.label
    if error is not None:
        attempt['error'] = error
        return attempt, None
    entry = {**identity, 'title': job.lesson['title'], **observation,
             'executionPath': path, 'standardFeatureNotExecuted': path == 'feature-detection'}
    return attempt, entry


def rows_by_key(report, field, practices=False):
    rows = report.get(field, [])
    if not isinstance(rows, list):
        return {}
    return {(row.get('id'), row.get('label')) if practices else row.get('id'): row
            for row in rows if isinstance(row, dict) and isinstance(row.get('id'), str)
            and (not practices or isinstance(row.get('label'), str))}


def write_report(path, active_jobs, updates, *, minimum=False, practices=False, chapters=None):
    # Reload immediately before merging to retain earlier scoped updates.
    existing = read_json(path)
    field = 'records' if minimum else 'entries'
    entries = rows_by_key(existing, field, practices)
    attempts = rows_by_key(existing, 'attempts', practices)
    for job, attempt, entry in updates:
        key = job.receipt_key
        attempts[key] = attempt
        if entry is not None:
            entries[key] = dict(id=key[0], label=key[1], entry=entry, reused=attempt['reused']) if practices else entry
    order = [job.receipt_key for job in active_jobs]
    rows = [entries[key] for key in order if key in entries and isinstance(entries[key].get('entry', entries[key]), dict)
            and 'verifiedAt' in entries[key].get('entry', entries[key])]
    observed = [row.get('entry', row) for row in rows]
    report = dict(verifiedAt=max((row['verifiedAt'] for row in observed if isinstance(row['verifiedAt'], str)), default=None),
                  checkedAt=timestamp(), compilers=sorted({row['compiler'] for row in observed if isinstance(row.get('compiler'), str)}))
    if chapters is not None:
        report.update(chapters=chapters, lessons=len(rows))
    report[field] = rows
    report['attempts'] = [attempts[key] for key in order if key in attempts]
    write_json(path, report)
    return len(rows)


def main():
    parser = argparse.ArgumentParser(description='编译运行教程示例并更新逐项回执')
    parser.add_argument('--lesson', help='只验证指定知识点 ID')
    kind = parser.add_mutually_exclusive_group()
    kind.add_argument('--cases', action='store_true', help='另外验证综合练习的全部验收输入')
    kind.add_argument('--minimum', action='store_true', help='按标注的最低标准验证低于 C++26 的示例')
    parser.add_argument('--cxx', help='--minimum 模式下用指定本机编译器，省略时用网页默认编译器')
    parser.add_argument('--fresh', action='store_true', help='重新执行，忽略同源码的已验证回执')
    args = parser.parse_args()
    if args.cxx and not args.minimum:
        parser.error('--cxx 需要 --minimum')
    checked = subprocess.run(['node', str(ROOT / 'scripts/check-content.mjs')], cwd=ROOT, capture_output=True, text=True)
    if checked.returncode:
        sys.exit(checked.stderr or checked.stdout)
    text = (ROOT / 'curriculum.js').read_text(encoding='utf-8')
    course = json.loads(text.removeprefix('globalThis.CppCourse = ').removesuffix(';\n'))
    lessons = [lesson for chapter in course['chapters'] for lesson in chapter['lessons']]
    if args.minimum:
        lessons = [lesson for lesson in lessons if lesson['standard'] != 26]
    compiler = None
    if args.cxx:
        if Path(args.cxx).parent != Path('.') or '/' in args.cxx:
            args.cxx = str(Path(args.cxx).absolute())
        try:
            version = subprocess.run([args.cxx, '--version'], capture_output=True, check=True, text=True, timeout=10).stdout.splitlines()
        except (OSError, subprocess.SubprocessError) as error:
            sys.exit(f'无法读取本机编译器版本：{error}')
        if not version:
            sys.exit('本机编译器未返回版本信息')
        target = next((line for line in version[1:] if line.startswith('Target: ')), '')
        compiler = 'local:' + version[0] + (f' ({target})' if target else '')
    primary = [make_job(lesson, args.minimum, compiler) for lesson in lessons]
    practice = [make_job(lesson, case=case) for lesson in lessons for case in lesson.get('challenge', {}).get('cases', [])] if args.cases else []
    select = lambda jobs: [job for job in jobs if not args.lesson or job.lesson['id'] == args.lesson]
    selected = select(primary) + select(practice)
    if not selected:
        sys.exit('没有符合条件的知识点' + (f'：{args.lesson}' if args.lesson else ''))
    validation = ROOT / 'validation'
    report = validation / ('minimum-standards.json' if args.minimum else 'execution.json')
    practice_report = validation / 'practice-execution.json'
    prior_report = read_json(report)
    prior_rows = rows_by_key(prior_report, 'records' if args.minimum else 'entries').values()
    prior_practice = read_json(practice_report) if args.cases else {}
    practice_rows = rows_by_key(prior_practice, 'entries', True).values()
    prior = list(prior_rows) + [row.get('entry') for row in practice_rows]
    failed_attempts = [row for row in (*rows_by_key(prior_report, 'attempts').values(),
                                      *rows_by_key(prior_practice, 'attempts', True).values())
                       if row.get('status') not in PASSED]
    cache = ROOT / '.agents/verify-examples/cache'
    cache.mkdir(parents=True, exist_ok=True)
    unique = {job.request_key: job for job in selected}

    def run_job(job):
        fresh = args.fresh or any(matches_request(job, row) for row in failed_attempts)
        return observe(job, cache, args.cxx, fresh, prior)

    with ThreadPoolExecutor(max_workers=4 if args.cxx else 2) as pool:
        observed = dict(zip(unique, pool.map(run_job, unique.values())))
    updates = [(job, *classify(job, observed[job.request_key], args.minimum)) for job in selected]
    try:
        with report_lock(cache.parent / 'reports.lock'):
            count = write_report(report, primary, [row for row in updates if row[0].label is None], minimum=args.minimum,
                                 chapters=None if args.minimum else len(course['chapters']))
            if args.cases:
                write_report(practice_report, practice, [row for row in updates if row[0].label is not None], practices=True)
    except OSError as error:
        sys.exit(f'执行回执写入失败：{error}')
    failed = False
    for job, attempt, _ in updates:
        label = job.lesson['id'] + (f' {job.label}' if job.label is not None else '')
        if attempt['status'] in PASSED:
            suffix = '（同源码回执）' if attempt['reused'] else ''
            result = '通过（执行接口检测分支）' if attempt['status'] == 'feature-detection' else '通过'
            print(f'{label}: {result}{suffix}')
        else:
            failed = True
            detail = attempt.get('diagnostics') or attempt.get('stderr')
            print(f'{label}: {attempt["error"]}' + (f'\n{detail}' if detail else ''), file=sys.stderr)
    print(f'当前{"最低标准" if args.minimum else "默认"}成功回执 {count} / {len(primary)}；本次验证 {len(selected)} 项')
    return int(failed)


if __name__ == '__main__':
    sys.exit(main())
