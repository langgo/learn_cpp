"""Re-run reviewed, self-contained Python answer examples in independent processes."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import signal
import subprocess
import sys
from tempfile import TemporaryDirectory
from time import perf_counter


BLOCK = re.compile(r'^\x60{3}(python|text)\n(.*?)\n\x60{3}[ \t]*$', re.M | re.S)


@dataclass
class Example:
    name: str
    code: str
    expected_stdout: str
    expected_stderr: str


def read_example(name, question):
    answer = question['answer']
    stderr = question.get('expected_stderr', '')
    if 'expected' in question:
        if not all(isinstance(value, str) for value in (answer, question['expected'], stderr)):
            raise ValueError(f'{name}: answer, expected and expected_stderr must be strings')
        return Example(name, answer, question['expected'], stderr)
    if not isinstance(answer, str) or not isinstance(stderr, str):
        raise ValueError(f'{name}: answer and expected_stderr must be strings')
    blocks = BLOCK.findall(answer)
    if [language for language, _ in blocks] != ['python', 'text']:
        raise ValueError(f'{name}: expected one python block and one text block in that order')
    return Example(name, blocks[0][1] + '\n', blocks[1][1] + '\n', stderr)


def read_examples(paths, omit=(), selection=None):
    questions = {}
    for path in paths:
        submission = json.loads(path.read_text(encoding='utf-8'))
        entries = submission['main']
        if selection is not None:
            entries = entries + submission.get('reserve', [])
        for question in entries:
            name = f"{path.stem}:{question['id']}"
            if name in questions:
                raise ValueError(f'duplicate example ID: {name}')
            questions[name] = question
    names = questions.keys()
    omit = set(omit)
    if not omit.issubset(names):
        raise ValueError(f'unknown IDs to omit: {sorted(omit - names)}')
    if selection is None:
        selection = [name for name in names if name not in omit]
    elif not isinstance(selection, list) or not all(isinstance(name, str) for name in selection):
        raise ValueError('selection must be a JSON list of SUBMISSION:ID strings')
    elif len(selection) != len(set(selection)):
        raise ValueError('selection contains duplicate IDs')
    if not selection:
        raise ValueError('no examples selected for replay')
    missing = set(selection) - names
    if missing:
        raise ValueError(f'unknown selected IDs: {sorted(missing)}')
    return [read_example(name, questions[name]) for name in selection]


def as_text(output):
    if isinstance(output, bytes):
        return output.decode('utf-8', errors='replace')
    return output or ''


def run_example(example, interpreter, working_directory, timeout, stderr_pattern=None):
    started = perf_counter()
    source = example.code.encode('utf-8')
    with TemporaryDirectory(prefix='answer-', dir=working_directory) as directory:
        Path(directory, 'answer.py').write_bytes(source)
        process = subprocess.Popen(
            [str(interpreter), '-B', 'answer.py'],
            cwd=directory, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
            start_new_session=os.name == 'posix',
        )
        try:
            stdout, stderr = process.communicate(timeout=timeout)
            code = process.returncode
            output, error = as_text(stdout), as_text(stderr)
            stderr_matches = (stderr == example.expected_stderr.encode('utf-8')
                              if stderr_pattern is None else
                              re.fullmatch(stderr_pattern.encode('utf-8'), stderr) is not None)
            matched = stdout == example.expected_stdout.encode('utf-8') and stderr_matches
            status = 'passed' if code == 0 and matched else 'failed'
        except subprocess.TimeoutExpired as exc:
            code, output, error = None, as_text(exc.stdout), as_text(exc.stderr)
            status = 'timeout'
        finally:
            # 根进程结束不代表后代退出；超时和正常结束均回收本次进程组。
            try:
                if os.name == 'posix':
                    os.killpg(process.pid, signal.SIGKILL)
                elif process.poll() is None:
                    process.kill()
            except ProcessLookupError:
                pass
            process.wait()
            process.stdout.close()
            process.stderr.close()
    receipt = {
        'id': example.name, 'status': status, 'seconds': round(perf_counter() - started, 3),
        'source_sha256': sha256(source).hexdigest(),
        'exit_code': code, 'stdout': output, 'stderr': error,
        'expected_stdout': example.expected_stdout, 'expected_stderr': example.expected_stderr,
    }
    if stderr_pattern is not None:
        receipt['stderr_pattern'] = stderr_pattern
    return receipt


def read_stderr_patterns(path, examples):
    if path is None:
        return {}
    patterns = json.loads(path.read_text(encoding='utf-8'))
    if not isinstance(patterns, dict) or not all(isinstance(value, str) and value for value in patterns.values()):
        raise ValueError('stderr patterns must be a JSON object of SUBMISSION:ID to regex')
    expected = {example.name: example.expected_stderr for example in examples}
    missing = patterns.keys() - expected.keys()
    if missing:
        raise ValueError(f'stderr patterns for unselected IDs: {sorted(missing)}')
    for name, pattern in patterns.items():
        if expected[name]:
            raise ValueError(f'{name}: choose exact stderr or a pattern')
        re.compile(pattern.encode('utf-8'))
    return patterns


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('interpreter', type=Path, help='The interpreter already verified for this tutorial')
    parser.add_argument('submissions', type=Path, nargs='+', help='Reviewed JSON submissions')
    parser.add_argument('--work-dir', type=Path, required=True, help='Directory for per-answer temporary files')
    filter_group = parser.add_mutually_exclusive_group()
    filter_group.add_argument('--omit', action='append', default=[], metavar='SUBMISSION:ID')
    filter_group.add_argument('--selection', type=Path, help='JSON list of accepted SUBMISSION:ID values in scoring order')
    parser.add_argument('--stderr-patterns', type=Path, help='Reviewer-provided JSON regexes for complete variable stderr blocks')
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--timeout', type=int, default=30, help='Seconds per example')
    args = parser.parse_args()
    if args.jobs < 1 or args.timeout < 1:
        parser.error('--jobs and --timeout must be positive')
    try:
        selection = None
        if args.selection is not None:
            selection = json.loads(args.selection.read_text(encoding='utf-8'))
            if selection is None:
                raise ValueError('selection must be a JSON list of SUBMISSION:ID strings')
        examples = read_examples(args.submissions, args.omit, selection)
        patterns = read_stderr_patterns(args.stderr_patterns, examples)
        args.work_dir.mkdir(parents=True, exist_ok=True)
        # Keep the venv entry path. Resolving its symlink can lose the venv.
        interpreter = args.interpreter.absolute()
        started = perf_counter()
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(pool.map(
                lambda item: run_example(item, interpreter, args.work_dir, args.timeout, patterns.get(item.name)),
                examples,
            ))
        passed = sum(item['status'] == 'passed' for item in results)
        print(json.dumps({
            'interpreter': str(interpreter), 'jobs': args.jobs, 'timeout': args.timeout,
            'seconds': round(perf_counter() - started, 3), 'passed': passed,
            'total': len(results), 'results': results,
        }, indent=2, ensure_ascii=False))
        return int(passed != len(results))
    except (KeyError, OSError, TypeError, ValueError, re.error) as error:
        parser.error(str(error))


if __name__ == '__main__':
    sys.exit(main())
