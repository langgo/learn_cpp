import sys
import unittest
import json
import os
import signal
import shlex
import subprocess
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from io import BytesIO
from pathlib import Path
from unittest.mock import patch
from zipfile import ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from runner import ROOT, Runner, SCRATCH, kill, tool
from serve import Handler


class RunnerTests(unittest.TestCase):
    def setUp(self):
        self.runner = Runner(run_timeout=2)

    def test_scratch_and_execution_stay_inside_course(self):
        self.assertEqual(SCRATCH, ROOT / '.agents' / 'rust-course' / 'build')
        result = self.runner.execute({'main.rs': 'fn main(){println!("local");}'})
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'local\n')
        self.assertEqual(Path(result['cwd']).parent, SCRATCH)

    def test_compiler_budget_does_not_expand_program_output_limit(self):
        SCRATCH.mkdir(parents=True, exist_ok=True)
        command = [sys.executable, '-c', 'import sys; sys.stdout.write("x" * int(sys.argv[1]))']
        for compiling, size, expected in [(True, 150000, 'complete'), (False, 150000, 'output_limit'),
                                          (True, 1100000, 'output_limit')]:
            with self.subTest(compiling=compiling, size=size), tempfile.TemporaryDirectory(dir=SCRATCH) as directory:
                job = {'cancel': threading.Event(), 'process': None}
                out, _, code, status = self.runner._process(command + [str(size)], directory,
                    dict(os.environ), '', 4, job, compiling=compiling)
                self.assertEqual(status, expected)
                self.assertLessEqual(len(out.encode()), 1024 * 1024 if compiling else self.runner.output_limit)
                if expected == 'complete':
                    self.assertEqual(code, 0)
                    self.assertEqual(len(out), size)

    def test_fast_exit_output_limit_returns_a_receipt(self):
        runner = Runner(output_limit=128 * 1024)
        for _ in range(3):
            result = runner.execute({'main.rs': 'fn main(){print!("{}", "x".repeat(150000));}'})
            self.assertEqual(result['status'], 'output_limit', result)
            self.assertEqual(len(result['stdout']), 128 * 1024)

    def test_cancel_at_pipe_eof_is_not_reported_complete(self):
        job = {'cancel': threading.Event(), 'process': None}
        read = os.read
        def cancel_on_eof(fd, size):
            chunk = read(fd, size)
            if not chunk:
                job['cancel'].set()
            return chunk
        with patch('runner.os.read', side_effect=cancel_on_eof):
            _, _, _, status = self.runner._process([sys.executable, '-c', 'print("done")'],
                ROOT, dict(os.environ), '', 3, job)
        self.assertEqual(status, 'canceled')

    def test_cleanup_permission_error_is_not_hidden_for_a_live_process(self):
        class LiveProcess:
            pid = 123
            def wait(self, timeout=None):
                raise subprocess.TimeoutExpired('live process', timeout)
        process = LiveProcess()
        with patch('runner.os.killpg', side_effect=PermissionError('live group denied')):
            with self.assertRaises(PermissionError):
                kill(process)
        self.assertFalse(getattr(process, 'group_reclaimed', False))

    def test_configuration_lesson_rejects_residual_carriage_returns(self):
        lesson = ROOT / 'content/07-text-collections-iteration/lessons/modeling-054/main.rs'
        source = lesson.read_text().split('fn main()')[0] + r'''
fn main() {
    for text in ["owner:ops\r\r\nname:old", "owner:ops\r", "own\rer:ops"] {
        assert_eq!(Config::parse(text).unwrap_err(), "residual carriage return");
    }
    let mut config = Config::parse("owner:ops\r\nname:old\r\n").unwrap();
    config.set("name", "new").unwrap();
    assert_eq!(config.render(), "owner:ops\nname:new");
    assert_eq!(Config::parse(&config.render()).unwrap().render(), config.render());
    let before = config.render();
    assert!(config.set("name", "bad\rvalue").is_err());
    assert_eq!(config.render(), before);
    println!("configuration CR boundaries passed");
}
'''
        result = self.runner.execute({'main.rs': source})
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'configuration CR boundaries passed\n')

    def test_current_source_receives_input_and_arguments(self):
        source = '''use std::io::{self, Read};
fn main() {
    let mut text = String::new();
    io::stdin().read_to_string(&mut text).unwrap();
    println!("{}:{}", std::env::args().nth(1).unwrap(), text.trim());
}'''
        result = self.runner.execute({'main.rs': source}, input_text='Rust\n', args=['edited'])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'edited:Rust\n')

    def test_move_error_retains_code_and_location(self):
        result = self.runner.execute({'main.rs': 'fn main(){let a=String::from("x");let b=a;println!("{a}{b}");}'})
        self.assertNotEqual(result['exit_code'], 0)
        self.assertEqual(result['phase'], 'compile')
        self.assertTrue(any(d.get('code') == 'E0382' for d in result['diagnostics']))
        self.assertIn('main.rs', result['stderr'])

    def test_runtime_panic_is_separate_from_compile_error(self):
        result = self.runner.execute({'main.rs': 'fn main(){panic!("runtime marker");}'})
        self.assertNotEqual(result['exit_code'], 0)
        self.assertEqual(result['phase'], 'run')
        self.assertIn('runtime marker', result['stderr'])

    def test_multiple_files_participate_in_test(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
            'src/lib.rs': 'pub fn doubled(n:i32)->i32 {n*2}',
            'tests/behavior.rs': '#[test] fn actual(){assert_eq!(lesson::doubled(7),14);}',
        }
        result = self.runner.execute(files, action='test')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertIn('1 passed', result['stdout'])
        files['src/lib.rs'] = 'pub fn doubled(n:i32)->i32 {n+2}'
        wrong = self.runner.execute(files, action='test')
        self.assertNotEqual(wrong['exit_code'], 0)
        self.assertIn('actual', wrong['stdout'])

    def test_no_fail_fast_finishes_later_test_targets_and_preserves_failure(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
            'src/lib.rs': 'pub fn count() -> usize { 2 }',
            'tests/alpha.rs': '#[test] fn first_count() { assert_eq!(lesson::count(), 1); }',
            'tests/beta.rs': '#[test] fn second_count() { assert_eq!(lesson::count(), 3); }',
            'tests/omega.rs': '#[test] fn valid_count() { assert_eq!(lesson::count(), 2); }',
        }
        for options, continued in [([], False), (['--no-fail-fast'], True)]:
            with self.subTest(options=options):
                step = {'action': 'cargo', 'args': ['test', '--tests', *options], 'cwd': '.'}
                result = self.runner.execute(files, action='test', commands=[step])
                self.assertNotEqual(result['exit_code'], 0, result)
                self.assertIn('first_count ... FAILED', result['stdout'])
                self.assertEqual('second_count ... FAILED' in result['stdout'], continued)
                self.assertEqual('valid_count ... ok' in result['stdout'], continued)

    def test_rejects_file_outside_execution_directory(self):
        with self.assertRaises(ValueError):
            self.runner.execute({'../escaped.rs': 'fn main(){}'})

    def test_doctest_reads_current_markdown_source(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
            'src/lib.rs': '#![doc = include_str!("../README.md")]\n'
                          'pub fn total(values: &[u32]) -> u32 { values.iter().sum() }\n',
            'README.md': '```rust\nassert_eq!(lesson::total(&[3, 4]), 7);\n```\n',
        }
        try:
            result = self.runner.execute(files, action='doc-test')
        except ValueError as error:
            self.fail(f'README.md was rejected before Rustdoc could read it: {error}')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertIn('1 passed; 0 failed', result['stdout'])

        files['README.md'] = files['README.md'].replace(', 7)', ', 8)')
        changed = self.runner.execute(files, action='doc-test')
        self.assertEqual(changed['exit_code'], 101, changed)
        self.assertIn('0 passed; 1 failed', changed['stdout'])

    def test_timeout_stops_executed_program(self):
        result = self.runner.execute({'main.rs': 'fn main(){loop {std::thread::park();}}'})
        self.assertEqual(result['phase'], 'run')
        self.assertEqual(result['status'], 'timeout')

    def test_cargo_recipe_runs_current_feature_and_checks_artifact(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n[features]\nextra=[]\n',
            'src/main.rs': 'fn main(){println!("{}", cfg!(feature="extra"));}',
        }
        result = self.runner.execute(files, commands=[
            {'action': 'cargo', 'args': ['run', '--quiet', '--features', 'extra']},
            {'action': 'assert-file', 'file': 'debug/lesson', 'artifact': True},
        ])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertIn('true\n', result['stdout'])
        self.assertEqual(len(result['commands']), 2)

    def test_cargo_recipe_runs_selected_example_with_program_args(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
            'src/main.rs': 'fn main(){println!("main program");}',
            'examples/check.rs': 'fn main(){println!("example: {}", std::env::args().nth(1).unwrap());}',
        }
        for target in (['--example', 'check'], ['--example=check']):
            with self.subTest(target=target):
                result = self.runner.execute(files, commands=[
                    {'action': 'cargo', 'args': ['run', '--quiet', *target, '--', 'sample']},
                ])
                self.assertEqual(result['exit_code'], 0, result)
                self.assertEqual(result['stdout'], 'example: sample\n')

    def test_cargo_run_builds_only_the_configured_default_binary(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n'
                          'default-run="report"\n',
            'src/bin/report.rs': 'fn main(){println!("report");}',
            'src/bin/broken.rs': 'fn main(){let _: u32 = "wrong";}',
        }
        recipe = [{'action': 'cargo', 'args': ['run', '--quiet']}]
        for commands in (None, recipe):
            with self.subTest(commands=commands):
                result = self.runner.execute(files, commands=commands)
                self.assertEqual(result['exit_code'], 0, result)
                self.assertEqual(result['stdout'], 'report\n')

        result = self.runner.execute(files, commands=[
            {'action': 'cargo', 'args': ['run', '--quiet', '--bin=broken']},
        ])
        self.assertEqual(result['exit_code'], 101, result)
        self.assertTrue(any(item.get('code') == 'E0308' for item in result['diagnostics']))

    def test_cargo_runs_library_tests_before_integration_artifacts(self):
        files = {
            'src/lib.rs': '#[cfg(test)] mod tests { #[test] fn library_case() {} }',
            'tests/api.rs': '#[test] fn integration_case() {}',
        }
        process = self.runner._process

        def reordered(argv, *args, **kwargs):
            out, err, code, status = process(argv, *args, **kwargs)
            if 'test' not in argv or '--no-run' not in argv:
                return out, err, code, status
            lines = out.splitlines(keepends=True)
            artifacts = []
            for index, line in enumerate(lines):
                if not line.startswith('{'):
                    continue
                record = json.loads(line)
                if record.get('reason') == 'compiler-artifact' and record.get('profile', {}).get('test'):
                    artifacts.append((index, 'lib' in record['target']['kind'], line))
            self.assertEqual(len(artifacts), 2)
            self.assertEqual({library for _, library, _ in artifacts}, {False, True})
            for (index, _, _), (_, _, line) in zip(artifacts, sorted(artifacts, key=lambda item: item[1])):
                lines[index] = line
            return ''.join(lines), err, code, status

        with patch.object(self.runner, '_process', side_effect=reordered):
            result = self.runner.execute(files, commands=[{'action': 'cargo', 'args': ['test']}])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertLess(result['stdout'].index('test tests::library_case'),
                        result['stdout'].index('test integration_case'))

    def test_build_recipe_distinguishes_embedded_and_edited_fixture(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
            'src/main.rs': 'fn main(){println!("{}",include_str!("../fixture.txt"));}',
            'fixture.txt': 'A',
        }
        result = self.runner.execute(files, commands=[
            {'action': 'cargo', 'args': ['build', '--quiet']}, {'action': 'run-binary'},
            {'action': 'write', 'file': 'fixture.txt', 'content': 'B'}, {'action': 'run-binary'},
            {'action': 'cargo', 'args': ['build', '--quiet']}, {'action': 'run-binary'},
        ])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'A\nA\nB\n')

    def test_cancel_before_start_prevents_later_execution(self):
        self.runner.cancel('before-start')
        result = self.runner.execute({'main.rs': 'fn main(){println!("should not run");}'}, job_id='before-start')
        self.assertEqual(result['status'], 'canceled')
        self.assertEqual(result['stdout'], '')

    def test_concurrent_cargo_runs_keep_each_current_source(self):
        def run(marker):
            files = {
                'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
                'src/main.rs': 'fn main(){println!("' + marker + '");}',
            }
            result = self.runner.execute(files)
            return marker, result
        for batch in range(3):
            markers = [f'concurrent-{batch}-left', f'concurrent-{batch}-right']
            with ThreadPoolExecutor(max_workers=2) as executor:
                results = list(executor.map(run, markers))
            for marker, result in results:
                self.assertEqual(result['exit_code'], 0, result)
                self.assertEqual(result['stdout'], marker + '\n')

    def test_cargo_runs_binary_named_by_edited_manifest(self):
        files = {
            'Cargo.toml': '[package]\nname="renamed-lesson"\nversion="0.1.0"\nedition="2024"\n',
            'src/main.rs': 'fn main(){println!("renamed current source");}',
        }
        result = self.runner.execute(files)
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'renamed current source\n')

    def test_recipe_build_uses_current_package_binary(self):
        files = {
            'Cargo.toml': '[package]\nname="recipe-renamed"\nversion="0.1.0"\nedition="2024"\n',
            'src/main.rs': 'fn main(){println!("recipe current source");}',
        }
        result = self.runner.execute(files, commands=[{'action': 'cargo', 'args': ['build', '--quiet']}, {'action': 'run-binary'}])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'recipe current source\n')

    def test_recipe_uses_explicit_binary_target_from_manifest(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n[[bin]]\nname="explicit-target"\npath="src/main.rs"\n',
            'src/main.rs': 'fn main(){println!("explicit target source");}',
        }
        result = self.runner.execute(files, commands=[{'action': 'cargo', 'args': ['build', '--quiet']}, {'action': 'run-binary'}])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'explicit target source\n')

    def test_custom_manifest_preserves_declared_main_path(self):
        files = {
            'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n[[bin]]\nname="lesson"\npath="main.rs"\n',
            'main.rs': 'fn main(){println!("declared main path");}',
        }
        result = self.runner.execute(files)
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'declared main path\n')

    def test_exited_parent_does_not_leave_pipe_holding_child(self):
        self._assert_descendant_reclaimed(inherit_pipes=True)

    def test_successful_parent_does_not_leave_detached_pipe_child(self):
        self._assert_descendant_reclaimed(inherit_pipes=False)

    def _assert_descendant_reclaimed(self, inherit_pipes):
        redirect = '' if inherit_pipes else ', stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL'
        source = ('import subprocess\np = subprocess.Popen(["sleep", "30"]' + redirect +
                  ')\nprint(p.pid, flush=True)\n')
        job = {'cancel': threading.Event(), 'process': None}
        out, err, code, status = self.runner._process(
            [sys.executable, '-c', source], Path.cwd(), os.environ.copy(), '', .3, job)
        child = int(out.strip())
        try:
            self.assertEqual(code, 0, (out, err, code, status))
            self.assertEqual(status, 'timeout' if inherit_pipes else 'complete')
            # 被回收后可能短暂处于zombie状态；它已经不能继续执行或持有管道。
            state = subprocess.run(['ps', '-o', 'stat=', '-p', str(child)],
                                   capture_output=True, text=True).stdout.strip()
            self.assertTrue(not state or state.startswith('Z'), f'child {child} still running: {state}')
        finally:
            try:
                os.kill(child, signal.SIGKILL)
            except ProcessLookupError:
                pass

    def test_hanging_cargo_tests_release_build_lock_and_use_run_timeout(self):
        self._assert_hang_isolated('test')

    def test_hanging_cargo_recipe_tests_release_build_lock_and_use_run_timeout(self):
        self._assert_hang_isolated('test', recipe=True)

    def test_hanging_cargo_recipe_run_releases_build_lock_and_uses_run_timeout(self):
        self._assert_hang_isolated('run', recipe=True)

    def test_hanging_doctest_releases_build_lock_and_uses_run_timeout(self):
        self._assert_hang_isolated('doc-test')

    def _assert_hang_isolated(self, action, recipe=False):
        runner = Runner(run_timeout=1.5, compile_timeout=6)
        SCRATCH.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='hang-regression-', dir=SCRATCH) as temp:
            marker = Path(temp) / 'started.txt'
            statement = 'std::fs::write(' + json.dumps(str(marker)) + ', "started").unwrap(); std::thread::sleep(std::time::Duration::from_secs(20));'
            files = {'Cargo.toml': '[package]\nname="hang-regression"\nversion="0.1.0"\nedition="2024"\n'}
            if action == 'doc-test':
                files['src/lib.rs'] = '/// ```\n/// ' + statement + '\n/// ```\npub fn documented() {}'
            elif action == 'test':
                files['src/lib.rs'] = '#[test] fn hangs() {' + statement + '}'
            else:
                files['src/main.rs'] = 'fn main() {' + statement + '}'
            commands = [{'action': 'cargo', 'args': [action, '--quiet']}] if recipe else None
            with ThreadPoolExecutor(max_workers=2) as executor:
                future = executor.submit(runner.execute, files, action if not recipe else 'run', commands=commands)
                deadline = time.monotonic() + 8
                while not marker.exists() and not future.done() and time.monotonic() < deadline:
                    threading.Event().wait(.02)
                self.assertTrue(marker.exists(), future.result() if future.done() else 'test did not start')
                started = time.monotonic()
                check = runner.execute({'Cargo.toml': '[package]\nname="parallel-check"\nversion="0.1.0"\nedition="2024"\n',
                                        'src/main.rs': 'fn main() {}'}, action='check')
                duration = time.monotonic() - started
                result = future.result()
            self.assertEqual(check['exit_code'], 0, check)
            self.assertLess(duration, 1.1, f'check blocked by running {action}: {duration}s')
            self.assertEqual(result['status'], 'timeout', result)
            self.assertLess(result['seconds'], 4, result)

    def test_custom_manifest_without_explicit_entry_is_completed(self):
        files = {'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
                 'main.rs': 'fn main(){println!("automatic src entry");}'}
        result = self.runner.execute(files)
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['stdout'], 'automatic src entry\n')

    def test_default_doctests_respect_each_workspace_library_setting(self):
        files = {
            'Cargo.toml': '[workspace]\nmembers=["enabled", "disabled"]\nresolver="3"\n',
            'enabled/Cargo.toml': '[package]\nname="doc-enabled"\nversion="0.1.0"\nedition="2024"\n',
            'enabled/src/lib.rs': '/// ```\n/// println!("ENABLED_DOC_BODY");\n/// assert_eq!(doc_enabled::value(), 7);\n/// ```\npub fn value()->u32{7}\n',
            'disabled/Cargo.toml': '[package]\nname="doc-disabled"\nversion="0.1.0"\nedition="2024"\n[lib]\ndoctest=false\n',
            'disabled/src/lib.rs': '/// ```\n/// println!("DISABLED_DOC_BODY");\n/// assert_eq!(doc_disabled::value(), 8);\n/// ```\npub fn value()->u32{7}\n',
        }
        result = self.runner.execute(files, commands=[{'action': 'cargo', 'args': [
            'test', '--workspace', '--', '--nocapture', '--test-threads=1']}])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertIn('enabled/src/lib.rs - value', result['stdout'])
        self.assertNotIn('disabled/src/lib.rs - value', result['stdout'])
        invocations = result['commands'][0]['test_commands']
        docs = [item for item in invocations if '--test' in item['command']]
        self.assertEqual(len(docs), 1, docs)
        self.assertIn('doc_enabled', docs[0]['command'])
        explicit = self.runner.execute(files, commands=[{'action': 'cargo', 'args': [
            'test', '-p', 'doc-disabled', '--doc', '--', '--nocapture']}])
        self.assertNotEqual(explicit['exit_code'], 0, explicit)
        self.assertIn('disabled/src/lib.rs - value', explicit['stdout'])
        self.assertIn('0 passed; 1 failed', explicit['stdout'])

    def test_single_library_can_disable_default_but_not_explicit_doctests(self):
        files = {'Cargo.toml': '[package]\nname="doc-policy"\nversion="0.1.0"\nedition="2024"\n[lib]\ndoctest=false\n',
                 'src/lib.rs': '/// ```\n/// assert_eq!(doc_policy::value(), 8);\n/// ```\npub fn value()->u32{7}\n'}
        result = self.runner.execute(files, action='test')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertFalse(any('--test' in row['command'] for row in result['test_commands']))
        explicit = self.runner.execute(files, action='doc-test')
        self.assertNotEqual(explicit['exit_code'], 0, explicit)
        self.assertIn('test result: FAILED', explicit['stdout'])

    def test_cargo_tests_keep_all_targets_and_harness_arguments(self):
        files = {'Cargo.toml': '[package]\nname="all-tests"\nversion="0.1.0"\nedition="2024"\n',
                 'src/lib.rs': '#[test] fn lib_test(){println!("library marker");}',
                 'src/main.rs': 'fn main(){} #[test] fn bin_test(){println!("binary marker");}',
                 'tests/integration.rs': '#[test] fn integration_test(){println!("integration marker");}'}
        result = self.runner.execute(files, action='test', args=['--nocapture', '--test-threads=2'])
        self.assertEqual(result['exit_code'], 0, result)
        for marker in ('library marker', 'binary marker', 'integration marker'):
            self.assertIn(marker, result['stdout'])

    def export_project(self, files, **options):
        body = json.dumps({'files': files, **options}).encode()
        handler = Handler.__new__(Handler)
        handler.path, handler.rfile, handler.wfile = '/api/export', BytesIO(body), BytesIO()
        handler.headers = {'Content-Length': str(len(body))}
        handler.local_request = lambda: True
        responses = []
        headers = {}
        handler.send_response = responses.append
        handler.send_header = headers.__setitem__
        handler.end_headers = lambda: None
        handler.do_POST()
        self.assertEqual(responses, [200])
        return ZipFile(BytesIO(handler.wfile.getvalue())), headers

    def test_export_run_guide_preserves_readme_used_by_rustdoc(self):
        readme = '```rust\nassert_eq!(lesson::total(), 7);\n```\n'
        files = {
            'src/lib.rs': '#![doc = include_str!("../README.md")]\npub fn total() -> i32 { 7 }\n',
            'README.md': readme,
            'RUNNING.md': 'User notes must remain unchanged.\n',
        }
        archive, headers = self.export_project(files, action='doc-test')
        guide = headers['X-Rust-Tutorial-Run-Guide']
        self.assertNotEqual(guide, 'RUNNING.md')
        with tempfile.TemporaryDirectory(prefix='export-guide-', dir=SCRATCH) as temporary:
            with archive:
                self.assertEqual(archive.read('README.md').decode(), readme)
                self.assertEqual(archive.read('RUNNING.md').decode(), files['RUNNING.md'])
                self.assertIn('cargo test --doc --offline --locked', archive.read(guide).decode())
                archive.extractall(temporary)
            result = subprocess.run([tool('cargo'), 'test', '--doc', '--offline', '--locked', '--quiet'],
                                    cwd=temporary, capture_output=True, text=True, timeout=30,
                                    env=dict(os.environ, RUSTC=tool('rustc'), CARGO_TARGET_DIR=str(Path(temporary)/'target')))
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn('1 passed; 0 failed', result.stdout)

    def test_export_run_guide_replays_current_input_and_arguments(self):
        source = '''use std::io::{self, Read};
fn main() {
    let mut input = String::new();
    io::stdin().read_to_string(&mut input).unwrap();
    let args: Vec<_> = std::env::args().skip(1).collect();
    println!("{}:{}", args.join("|"), input.trim());
}
'''
        args = ['north gate', '$(echo should-remain-literal)']
        text = 'current input\n'
        archive, headers = self.export_project({'main.rs': source}, input=text, args=args)
        with tempfile.TemporaryDirectory(prefix='export-input-guide-', dir=SCRATCH) as temporary:
            with archive:
                guide = archive.read(headers['X-Rust-Tutorial-Run-Guide']).decode()
                command = next(line for line in guide.splitlines() if line.startswith('cargo run '))
                words = shlex.split(command)
                split = words.index('<')
                self.assertEqual(words[split-2:split], args)
                self.assertEqual(archive.read(words[split+1]).decode(), text)
                archive.extractall(temporary)
            result = subprocess.run([tool('cargo'), *words[1:split]], cwd=temporary,
                                    input=text, capture_output=True, text=True, timeout=30,
                                    env=dict(os.environ, RUSTC=tool('rustc'), CARGO_TARGET_DIR=str(Path(temporary)/'target')))
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stdout, 'north gate|$(echo should-remain-literal):current input\n')

    def replay_export_guide(self, files, **options):
        archive, headers = self.export_project(files, **options)
        with tempfile.TemporaryDirectory(prefix='export-recipe-guide-', dir=SCRATCH) as temporary:
            with archive:
                guide = archive.read(headers['X-Rust-Tutorial-Run-Guide']).decode()
                archive.extractall(temporary)
            import re
            blocks = re.findall(r'```bash\n(.*?)\n```', guide, re.S)
            script = '\n'.join(block for block in blocks if block != 'cargo fetch --locked')
            result = subprocess.run(['bash', '-c', script], cwd=temporary, capture_output=True,
                                    text=True, timeout=30, env=dict(os.environ, RUSTC=tool('rustc'),
                                    PATH=str(Path(tool('cargo')).parent) + os.pathsep + os.environ['PATH']))
            return guide, result

    def test_export_recipe_uses_actual_test_and_run_instead_of_doc_action(self):
        files = {'main.rs': 'fn main(){println!("recipe hello");} #[test] fn binary_unit(){assert_eq!(2+3,5);}'}
        guide, result = self.replay_export_guide(files, action='doc-test', commands=[
            {'action': 'cargo', 'args': ['test', '--quiet']},
            {'action': 'cargo', 'args': ['run', '--quiet']},
        ])
        self.assertNotIn('cargo test --doc', guide)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('1 passed', result.stdout)
        self.assertIn('recipe hello', result.stdout)

    def test_export_recipe_preserves_write_build_and_direct_run_order(self):
        files = {'main.rs': 'fn main(){print!("{}",include_str!("../message.txt"));}',
                 'message.txt': 'original\n'}
        guide, result = self.replay_export_guide(files, commands=[
            {'action': 'cargo', 'args': ['build', '--quiet']},
            {'action': 'write', 'file': 'message.txt', 'content': 'changed\n'},
            {'action': 'run-binary'},
            {'action': 'assert-file', 'file': 'message.txt', 'contains': 'changed\n'},
            {'action': 'cargo', 'args': ['build', '--quiet']},
            {'action': 'run-binary'},
        ])
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, 'original\nchanged\n')

    def test_export_recipe_new_project_retains_unlocked_build_and_source_alias(self):
        guide, result = self.replay_export_guide({'main.rs': 'fn main(){println!("new package");}'}, commands=[
            {'action': 'cargo', 'args': ['new', 'created', '--vcs', 'none', '--name', 'created']},
            {'action': 'write', 'file': 'created/src/main.rs', 'from_file': 'main.rs'},
            {'action': 'cargo', 'args': ['build', '--quiet'], 'cwd': 'created'},
            {'action': 'run-binary', 'cwd': 'created'},
        ])
        self.assertIn('cargo --offline new created', guide)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, 'new package\n')

    def test_export_recipe_builds_library_without_copying_a_binary(self):
        guide, result = self.replay_export_guide({'src/lib.rs': 'pub fn total()->u32{3}'}, commands=[
            {'action': 'cargo', 'args': ['build', '--quiet']},
            {'action': 'assert-file', 'file': 'debug/liblesson.rlib', 'artifact': True},
        ])
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_export_recipe_direct_run_uses_manifest_default_binary(self):
        manifest = '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\ndefault-run="status"\n'
        guide, result = self.replay_export_guide({'Cargo.toml': manifest,
            'src/main.rs': 'fn main(){println!("package binary");}',
            'src/bin/status.rs': 'fn main(){println!("default binary");}'}, commands=[
            {'action': 'cargo', 'args': ['build', '--quiet']}, {'action': 'run-binary'},
        ])
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, 'default binary\n')

    def test_exported_custom_manifest_entries_build_independently(self):
        for explicit in (False, True):
            with self.subTest(explicit=explicit):
                manifest = '[package]\nname="export-lesson"\nversion="0.1.0"\nedition="2024"\n'
                if explicit:
                    manifest += '[[bin]]\nname="export-lesson"\npath="main.rs"\n'
                archive, headers = self.export_project({'Cargo.toml': manifest, 'main.rs': 'fn main() {}'})
                self.assertEqual(headers['X-Rust-Tutorial-Cargo-Lock'], 'included')
                SCRATCH.mkdir(parents=True, exist_ok=True)
                with tempfile.TemporaryDirectory(prefix='export-regression-', dir=SCRATCH) as temp:
                    with archive:
                        self.assertIn('Cargo.lock', archive.namelist())
                        self.assertIn('main.rs' if explicit else 'src/main.rs', archive.namelist())
                        archive.extractall(temp)
                    result = subprocess.run([tool('cargo'), 'check', '--offline', '--locked', '--quiet'], cwd=temp,
                                            env=dict(os.environ, RUSTC=tool('rustc'), CARGO_TARGET_DIR=str(Path(temp) / 'target')),
                                            capture_output=True, text=True, timeout=20)
                    self.assertEqual(result.returncode, 0, result.stderr)

    def test_export_root_module_keeps_entry_and_module_paths(self):
        files = {'main.rs': 'mod fixture; fn main(){println!("{}",fixture::value());}',
                 'fixture.rs': 'pub fn value()->u32{7}'}
        archive, _ = self.export_project(files)
        self.assertEqual(archive.read('main.rs').decode(), files['main.rs'])
        self.assertEqual(archive.read('fixture.rs').decode(), files['fixture.rs'])
        self.assertIn('path="main.rs"', archive.read('Cargo.toml').decode())
        guide, result = self.replay_export_guide(files)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, '7\n')

    def test_export_keeps_draft_when_manifest_cannot_be_resolved(self):
        manifest = '[package]\nname =\n'
        source = 'fn main() {}'
        archive, headers = self.export_project({'Cargo.toml': manifest, 'main.rs': source})
        self.assertEqual(headers['X-Rust-Tutorial-Cargo-Lock'], 'missing')
        with archive:
            self.assertNotIn('Cargo.lock', archive.namelist())
            self.assertEqual(archive.read('Cargo.toml').decode(), manifest)
            self.assertEqual(archive.read('src/main.rs').decode(), source)

    def test_export_checks_supplied_lock_and_preserves_edited_files(self):
        manifest = '[package]\nname="lock-export"\nversion="0.2.0"\nedition="2024"\n'
        lock = 'version = 4\n\n[[package]]\nname = "lock-export"\nversion = "{}"\n'
        source = 'fn main() { println!("edited"); }'
        for version, status in [('0.2.0', 'included'), ('0.1.0', 'unverified')]:
            with self.subTest(version=version):
                supplied = lock.format(version)
                archive, headers = self.export_project({
                    'Cargo.toml': manifest, 'Cargo.lock': supplied, 'src/main.rs': source,
                })
                with archive:
                    self.assertEqual(archive.read('Cargo.lock').decode(), supplied)
                    self.assertEqual(archive.read('Cargo.toml').decode(), manifest)
                    self.assertEqual(archive.read('src/main.rs').decode(), source)
                self.assertEqual(headers['X-Rust-Tutorial-Cargo-Lock'], status)

    def test_execution_receipts_include_actual_commands_and_directory(self):
        result = self.runner.execute({'main.rs': 'fn main(){}'})
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['compile_command'][0], tool('rustc'))
        self.assertEqual(Path(result['run_command'][0]).parent, Path(result['cwd']))
        result = self.runner.execute({'src/lib.rs': '#[test] fn succeeds(){}'}, action='test')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertEqual(result['compile_command'][0], tool('cargo'))
        self.assertTrue(result['test_commands'])
        self.assertTrue(all(Path(item['command'][0]).is_absolute() and Path(item['cwd']).is_absolute()
                            for item in result['test_commands']))

    def test_recipe_test_preserves_positional_filter(self):
        files = {'src/lib.rs': '#[test] fn selected(){println!("selected marker");} #[test] fn other(){panic!("must stay filtered");}'}
        result = self.runner.execute(files, commands=[{'action': 'cargo', 'args': ['test', '--lib', 'selected', '--quiet', '--', '--nocapture']}])
        self.assertEqual(result['exit_code'], 0, result)
        self.assertIn('selected marker', result['stdout'])
        self.assertIn('1 filtered out', result['stdout'])

    @unittest.skipUnless(os.name == 'posix', 'requires Unix file identities')
    def test_recipe_repeated_tests_replace_executable_files(self):
        files = {
            'Cargo.toml': '[package]\nname="recipe-copy"\nversion="0.1.0"\nedition="2024"\n',
            'src/main.rs': 'fn main() { print!("{}", include_str!("../fixture.txt")); }',
            'tests/copies.rs': '''
use std::{fs, os::unix::fs::MetadataExt, process::Command};

#[test]
fn runs_current_binary() {
    let binary = env!("CARGO_BIN_EXE_recipe-copy");
    let output = Command::new(binary).output().unwrap();
    assert!(output.status.success());
    assert_eq!(output.stdout, include_bytes!("../fixture.txt"));
    let harness = std::env::current_exe().unwrap();
    println!("copies {} {}", fs::metadata(harness).unwrap().ino(), fs::metadata(binary).unwrap().ino());
}
''',
            'fixture.txt': 'first',
        }
        test = {'action': 'cargo', 'args': ['test', '--test', 'copies', '--', '--nocapture']}
        result = self.runner.execute(files, commands=[
            test, {'action': 'write', 'file': 'fixture.txt', 'content': 'second'}, test,
        ])
        self.assertEqual(result['exit_code'], 0, result)
        copies = [line.partition('copies ')[2].split() for line in result['stdout'].splitlines() if 'copies ' in line]
        self.assertEqual(len(copies), 2, result)
        self.assertNotEqual(copies[0][0], copies[1][0], 'test harness was overwritten in place')
        self.assertNotEqual(copies[0][1], copies[1][1], 'tested binary was overwritten in place')

    def test_workspace_tests_run_from_their_package_directory(self):
        files = {'Cargo.toml': '[workspace]\nmembers=["member"]\nresolver="3"\n',
                 'member/Cargo.toml': '[package]\nname="member"\nversion="0.1.0"\nedition="2024"\n',
                 'member/src/lib.rs': '#[test] fn fixture(){assert_eq!(std::fs::read_to_string("fixture.txt").unwrap(),"member fixture"); assert!(std::env::var("CARGO_MANIFEST_DIR").unwrap().ends_with("/member"));}',
                 'member/fixture.txt': 'member fixture'}
        result = self.runner.execute(files, action='test')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertTrue(result['test_commands'][0]['cwd'].endswith('/member'))

    def test_integration_test_binary_path_survives_neighbor_build(self):
        runner = Runner(run_timeout=4, compile_timeout=8)
        SCRATCH.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='binary-regression-', dir=SCRATCH) as temp:
            started, release = Path(temp) / 'started.txt', Path(temp) / 'release.txt'
            source = ('#[test] fn binary(){std::fs::write(' + json.dumps(str(started)) + ', "started").unwrap();'
                      'while !std::path::Path::new(' + json.dumps(str(release)) + ').exists(){std::thread::sleep(std::time::Duration::from_millis(10));}'
                      'let output=std::process::Command::new(env!("CARGO_BIN_EXE_lesson")).output().unwrap();'
                      'assert_eq!(String::from_utf8(output.stdout).unwrap(), "first source\\n");}')
            files = {'Cargo.toml': '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n',
                     'src/main.rs': 'fn main(){println!("first source");}', 'tests/binary.rs': source}
            with ThreadPoolExecutor(max_workers=2) as executor:
                future = executor.submit(runner.execute, files, 'test')
                try:
                    deadline = time.monotonic() + 8
                    while not started.exists() and not future.done() and time.monotonic() < deadline:
                        threading.Event().wait(.02)
                    self.assertTrue(started.exists(), future.result() if future.done() else 'test did not start')
                    neighbor = runner.execute({'Cargo.toml': files['Cargo.toml'], 'src/main.rs': 'fn main(){println!("neighbor source");}'})
                    self.assertEqual(neighbor['stdout'], 'neighbor source\n')
                finally:
                    release.write_text('released')
                result = future.result()
            self.assertEqual(result['exit_code'], 0, result)

    def test_cargo_test_wrapper_preserves_jobserver_without_warnings(self):
        result = self.runner.execute({'src/lib.rs': '#[test] fn succeeds(){}'}, action='test')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertFalse(any(item['level'] == 'warning' for item in result['diagnostics']), result['stderr'])
        self.assertNotIn('jobserver', result['stderr'])

    def test_dependency_library_does_not_enable_doctests_for_binary_package(self):
        result = self.runner.execute({'main.rs': '#[test] fn succeeds(){} fn main(){}'}, action='test', profile='tokio')
        self.assertEqual(result['exit_code'], 0, result)
        self.assertIn('1 passed', result['stdout'])
        self.assertTrue(all('--doc' not in command for command in result['compile_commands']))


if __name__ == '__main__':
    unittest.main()
