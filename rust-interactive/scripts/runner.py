"""Execute edited Rust lessons on a trusted, single-user workstation."""

import json
import fcntl
import hashlib
from contextlib import contextmanager, nullcontext
import os
from pathlib import Path, PurePosixPath
import re
import selectors
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
import uuid

ROOT = Path(__file__).resolve().parents[1]
SCRATCH = ROOT / '.agents' / 'rust-course' / 'build'
MANIFESTS = {
    'std': '',
    'tokio': 'tokio = { version = "=1.54.2", features = ["full", "test-util"] }\n',
    'web': '''tokio = { version = "=1.54.2", features = ["full", "test-util"] }
axum = "=0.8.9"
serde = { version = "=1.0.230", features = ["derive"] }
serde_json = "=1.0.157"
tower = { version = "=0.5.3", features = ["util", "timeout"] }
http-body-util = "=0.1.5"
reqwest = { version = "=0.13.5", default-features = false, features = ["json"] }
''',
}


def tool(name):
    override = os.environ.get('RUST_TUTORIAL_' + name.upper())
    if override:
        return override
    candidates = sorted((SCRATCH / 'rustup' / 'toolchains').glob('1.100.1-*/bin/' + name))
    return str(candidates[0]) if candidates else shutil.which(name) or name


def manifest(profile):
    text = '[package]\nname="lesson"\nversion="0.1.0"\nedition="2024"\n\n[dependencies]\n' + MANIFESTS[profile]
    if profile != 'std':
        # 固定课程依赖篮子可包含当前课未使用的库；不改变Rust源码的警告设置。
        text += '\n[lints.cargo]\nunused_dependencies = "allow"\n'
    return text


@contextmanager
def cargo_lock(profile):
    with (SCRATCH / ('cargo-' + profile + '.lock')).open('a') as lock_file:
        fcntl.flock(lock_file.fileno(), fcntl.LOCK_EX)
        try:
            yield
        finally:
            fcntl.flock(lock_file.fileno(), fcntl.LOCK_UN)


def refresh_sources(directory, target_directory):
    # 排队前写的源码可能早于邻课产物；取得构建锁后再更新当前源码时间。
    # 只触及本次执行目录中的正常输入文件，保留已复制的可执行文件。
    for path in directory.rglob('*'):
        if path.is_file() and not path.is_symlink() and path.suffix in ('.rs', '.toml', '.txt', '.json', '.lock'):
            os.utime(path, None)
    # 缓存仅保留依赖。当前目录内的package每次重新编译，避免新执行目录与旧
    # fingerprint的时间判断复用上一次根crate或本地path依赖。
    names = set()
    for path in directory.rglob('Cargo.toml'):
        if path.is_symlink():
            continue
        text = path.read_text()
        package = re.search(r'(?ms)^\s*\[package\]\s*(.*?)(?=^\s*\[|\Z)', text)
        name = re.search(r'''(?m)^\s*name\s*=\s*["']([^"']+)["']''', package.group(1)) if package else None
        if name and re.fullmatch(r'[A-Za-z0-9_-]+', name.group(1)):
            names.add(name.group(1))
    fingerprints = Path(target_directory) / 'debug' / '.fingerprint'
    for name in names:
        for path in fingerprints.glob(name + '-*'):
            if path.is_dir() and not path.is_symlink():
                shutil.rmtree(path)


def package_binary(directory, *, default_only=False):
    manifest_path = directory / 'Cargo.toml'
    if default_only and not manifest_path.is_file():
        return None
    text = manifest_path.read_text()
    package = re.search(r'(?ms)^\s*\[package\]\s*(.*?)(?=^\s*\[|\Z)', text)
    if not package:
        if default_only:
            return None
        raise ValueError('多package工程须明确要运行的binary。')
    keys = ('default-run',) if default_only else ('default-run', 'name')
    for key in keys:
        match = re.search(r'''(?m)^\s*''' + key + r'''\s*=\s*["']([^"']+)["']''', package.group(1))
        if match:
            return match.group(1)
    if default_only:
        return None
    raise ValueError('Cargo清单缺少package名称。')


def compiled_binary(output, name, kind='bin'):
    binaries = []
    for line in output.splitlines():
        try:
            item = json.loads(line)
        except ValueError:
            continue
        if isinstance(item, dict) and item.get('reason') == 'compiler-artifact' and item.get('executable'):
            if kind in item.get('target', {}).get('kind', []):
                binaries.append((item['target']['name'], Path(item['executable'])))
    return next((path for target, path in binaries if target == name), binaries[0][1] if len(binaries) == 1 else None)


def _copy_executable(source, destination):
    # 配方可能反复发布不同的可执行文件。原子替换使用新的文件，
    # 保留路径，并避免覆盖 macOS 已验证过签名的文件内容。
    with tempfile.TemporaryDirectory(prefix='executable-', dir=destination.parent) as staging:
        staged = Path(staging) / destination.name
        shutil.copy2(source, staged)
        os.replace(staged, destination)


def validate_files(files):
    if not isinstance(files, dict) or not 1 <= len(files) <= 32:
        raise ValueError('源码文件数量须在 1–32 之间。')
    size = 0
    for name, source in files.items():
        if not isinstance(name, str) or not isinstance(source, str):
            raise ValueError('文件名与源码必须是文字。')
        path = PurePosixPath(name)
        if path.is_absolute() or '..' in path.parts or '\\' in name or not re.fullmatch(r'[A-Za-z0-9_./-]+', name):
            raise ValueError('文件路径必须位于当前课节目录。')
        if path.suffix not in ('.rs', '.toml', '.txt', '.lock', '.json', '.md'):
            raise ValueError('课节文件类型不受支持。')
        size += len(source.encode('utf-8'))
    if size > 256 * 1024:
        raise ValueError('源码总量超过 256 KiB。')


def prepare_cargo_files(files, profile):
    prepared = dict(files)
    prepared.setdefault('Cargo.toml', manifest(profile))
    # Cargo默认发现src/main.rs；显式声明的入口则必须保留在原位置。
    explicit_main = re.search(r'''(?m)^\s*path\s*=\s*["'](?:\./)?main\.rs["']''', prepared['Cargo.toml'])
    if 'main.rs' in prepared and 'src/main.rs' not in prepared and not explicit_main:
        if any(name != 'main.rs' and '/' not in name and name.endswith('.rs') for name in files):
            package = re.search(r'''(?ms)^\s*\[package\]\s*(.*?)(?=^\s*\[|\Z)''', prepared['Cargo.toml'])
            name = re.search(r'''(?m)^\s*name\s*=\s*["']([^"']+)["']''', package.group(1)) if package else None
            if not name:
                raise ValueError('根目录多文件入口需要 package 名称。')
            # 保留根入口和同级模块，避免移动 main.rs 改变模块与 include! 的基准。
            prepared['Cargo.toml'] += '\n[[bin]]\nname=' + json.dumps(name.group(1)) + '\npath="main.rs"\n'
        else:
            prepared['src/main.rs'] = prepared.pop('main.rs')
    lock_file = ROOT / 'runtime' / profile / 'Cargo.lock'
    if 'Cargo.lock' not in prepared and 'Cargo.toml' not in files and lock_file.exists():
        prepared['Cargo.lock'] = lock_file.read_text()
    return prepared


def prepare_export_files(files, profile):
    prepared = prepare_cargo_files(files, profile)
    had_lock = 'Cargo.lock' in prepared
    status = 'unverified' if had_lock else 'missing'
    SCRATCH.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='export-', dir=SCRATCH) as temporary:
        directory = Path(temporary)
        for name, source in prepared.items():
            path = directory / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(source, encoding='utf-8')
        rustc = tool('rustc')
        env = dict(os.environ, CARGO_HOME=str(SCRATCH / 'cargo-home'),
                   CARGO_TERM_COLOR='never', RUSTC=rustc)
        if had_lock:
            # Resolve the graph without building or rewriting a supplied lock.
            options = ['metadata', '--offline', '--locked', '--format-version', '1']
        else:
            options = ['generate-lockfile', '--offline', '--quiet']
        try:
            result = subprocess.run(
                [tool('cargo'), *options],
                cwd=directory, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=15,
            )
        except (OSError, subprocess.TimeoutExpired):
            return prepared, status
        lock_file = directory / 'Cargo.lock'
        if result.returncode == 0 and lock_file.is_file():
            if not had_lock:
                prepared['Cargo.lock'] = lock_file.read_text(encoding='utf-8')
            status = 'included'
    return prepared, status


def add_export_guide(files, lock_status, action='run', input_text='', args=None, commands=None):
    prepared = dict(files)
    if not isinstance(input_text, str) or len(input_text.encode()) > 16 * 1024:
        raise ValueError('导出输入须为不超过 16 KiB 的文字。')
    args = args or []
    if not isinstance(args, list) or not all(isinstance(value, str) for value in args):
        raise ValueError('导出参数须为字符串数组。')
    def available(stem, suffix):
        name, number = stem + suffix, 2
        while name in prepared:
            name = f'{stem}-{number}{suffix}'
            number += 1
        return name
    guide_name = available('RUNNING', '.md')
    cargo_action = {'run': ['run'], 'check': ['check'], 'test': ['test'],
                    'doc-test': ['test', '--doc']}.get(action)
    if cargo_action is None:
        raise ValueError('导出执行方式不受支持。')
    input_name = None
    if input_text:
        input_name = available('tutorial-input', '.txt')
        prepared[input_name] = input_text
    command = ['cargo', *cargo_action, '--offline', '--locked']
    if args:
        command += ['--', *args]
    line = shlex.join(command)
    if input_name:
        line += ' < ' + shlex.quote(input_name)
    lines = ['# 运行导出的 Rust 项目', '',
             '课程验证版本为 Rust/Cargo 1.100.1。解压后，在 Cargo.toml 所在目录执行。', '',
             '首次使用且依赖尚未下载时，先准备锁文件对应的依赖：', '',
             '```bash', 'cargo fetch --locked', '```', '',
             '网页的程序运行使用“构建后直接执行产物”，不是原生 cargo run。原生 cargo run/test 会提供 Cargo 的运行环境；直接运行产物不保证这些变量存在。不要根据网页的环境变量结果推断原生 Cargo 行为。', '',
             '下方 cargo run/test 命令走原生 Cargo 路径；run-binary 步骤直接执行已保存产物。需要比较两条路径时，分别执行并核对环境、工作目录及参数，不用手工注入固定变量冒充 Cargo。', '',
             '以下命令使用本次导出的源码、程序参数和标准输入：', '']
    if commands:
        lines += ['按顺序执行所有步骤。命令保留本节的 Cargo 选项；未指定 --locked 的构建可以生成锁文件。', '',
                  '```bash', 'set -e', 'tutorial_root="$PWD"',
                  'export CARGO_TARGET_DIR="$tutorial_root/target"', '```', '']
        virtual = dict(files)
        previous_binary = None
        def root_path(name):
            return '"$tutorial_root"/' + shlex.quote(name)
        for index, operation in enumerate(commands, 1):
            kind = operation.get('action')
            cwd = operation.get('cwd', '.')
            prefix = f'cd {root_path(cwd)} && '
            lines += [f'{index}. {dict(cargo="执行 Cargo 命令", write="准备文件", **{"run-binary": "直接运行上一次构建的程序", "assert-file": "检查文件"}).get(kind, kind)}', '']
            if kind == 'cargo':
                argv = operation.get('args', [])
                if not argv or not all(isinstance(value, str) for value in argv):
                    raise ValueError('Cargo操作不受支持。')
                step = prefix + shlex.join(['cargo', '--offline', *argv])
                if argv[0] == 'run' and input_name:
                    step += ' < ' + root_path(input_name)
                if argv[0] in ('new', 'init'):
                    # 后续写入和构建在新项目中执行，不向新清单注入 --locked。
                    destination = next((a for a in argv[1:] if not a.startswith('-')), '.')
                    name = argv[argv.index('--name') + 1] if '--name' in argv else PurePosixPath(destination).name
                    virtual[str(PurePosixPath(cwd) / destination / 'Cargo.toml')] = f'[package]\nname="{name}"\n'
                needs_binary = False
                for following in commands[index:]:
                    if following.get('action') == 'run-binary':
                        needs_binary = True
                        break
                    if following.get('action') == 'cargo' and following.get('args', [None])[0] in ('build', 'run'):
                        break
                if argv[0] == 'build' and needs_binary:
                    text = virtual.get(str(PurePosixPath(cwd) / 'Cargo.toml'), '')
                    package = re.search(r'(?ms)^\s*\[package\]\s*(.*?)(?=^\s*\[|\Z)', text)
                    section = package.group(1) if package else ''
                    match = next((m for key in ('default-run', 'name')
                                  if (m := re.search(r'''(?m)^\s*''' + key + r'''\s*=\s*["']([^"']+)["']''', section))), None)
                    name = operation.get('binary')
                    for flag in ('--bin', '--example'):
                        if flag in argv:
                            name = argv[argv.index(flag) + 1]
                    name = name or (match.group(1) if match else None)
                    if name:
                        profile = argv[argv.index('--profile') + 1] if '--profile' in argv else ('release' if '--release' in argv else 'debug')
                        profile = 'debug' if profile == 'dev' else profile
                        target = argv[argv.index('--target') + 1] + '/' if '--target' in argv else ''
                        output = target + profile + ('/examples/' if '--example' in argv else '/') + name
                        saved = available(f'tutorial-program-{index}', '')
                        previous_binary = root_path(saved)
                        step += f' && cp "$CARGO_TARGET_DIR"/{shlex.quote(output)} {previous_binary}'
                step = '(' + step + ')'
            elif kind == 'write':
                source = operation.get('from_file')
                if source and source not in files and source == 'main.rs' and 'src/main.rs' in files:
                    source = 'src/main.rs'
                content = files[source] if source else operation.get('content', '')
                fixture = available(f'tutorial-source-{index}', '.txt')
                prepared[fixture] = content
                destination = operation['file']
                virtual[destination] = content
                step = f'mkdir -p {root_path(str(PurePosixPath(destination).parent))} && cp {root_path(fixture)} {root_path(destination)}'
            elif kind == 'run-binary':
                if previous_binary is None:
                    raise ValueError('导出配方须先构建可识别的二进制目标。')
                step = prefix + previous_binary
                values = operation.get('args', args)
                if values:
                    step += ' ' + shlex.join(values)
                if input_name:
                    step += ' < ' + root_path(input_name)
                step = '(' + step + ')'
            elif kind == 'assert-file':
                target = ('"$CARGO_TARGET_DIR"/' + shlex.quote(operation['file'])) if operation.get('artifact') else root_path(operation['file'])
                contains = operation.get('contains', [])
                contains = [contains] if isinstance(contains, str) else contains
                code = ('import pathlib,sys; p=pathlib.Path(sys.argv[1]); '
                        'assert p.is_file(), str(p); '
                        f'assert all(s in p.read_text(errors="replace") for s in {contains!r}), str(p)')
                step = 'python3 -c ' + shlex.quote(code) + ' ' + target
            else:
                raise ValueError('未知课程操作。')
            if operation.get('continue_on_error'):
                step += ' || true'
                lines += ['这一步允许失败，执行后继续下一步。', '']
            lines += ['```bash', step, '```', '']
    else:
        lines += ['```bash', line, '```', '']
    if lock_status != 'included':
        lines += ['当前归档未通过离线锁定解析检查。检查 Cargo.toml、本地依赖和 Cargo.lock 后再执行。', '']
        if lock_status == 'missing':
            lines += ['清单完整后生成锁文件：', '', '```bash', 'cargo generate-lockfile', '```', '']
    if commands:
        lines += ['原始操作记录：', '',
                  '```json', json.dumps(commands, ensure_ascii=False, indent=2), '```', '']
    prepared[guide_name] = '\n'.join(lines)
    return prepared, guide_name


def kill(process):
    # 每个Popen使用独立session；根进程退出不意味着进程组内的后代退出。
    cleanup_lock = process.__dict__.setdefault('group_cleanup_lock', threading.Lock())
    with cleanup_lock:
        if not getattr(process, 'group_reclaimed', False):
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            except PermissionError as error:
                # macOS退出竞态可能留下未回收根进程；确认退出并回收后再试，不吞存活组的权限错误。
                try:
                    process.wait(timeout=1)
                except subprocess.TimeoutExpired:
                    raise error
                try:
                    os.killpg(process.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
            process.group_reclaimed = True
    process.wait()


class Runner:
    def __init__(self, run_timeout=12, compile_timeout=90, output_limit=128 * 1024):
        self.run_timeout = run_timeout
        self.compile_timeout = compile_timeout
        self.output_limit = output_limit
        self.jobs = {}
        self.pending_cancellations = {}
        self.lock = threading.Lock()
        self.compile_lock = threading.Lock()
        self.slots = threading.BoundedSemaphore(2)

    def cancel(self, job_id):
        with self.lock:
            job = self.jobs.get(job_id)
            if job:
                job['cancel'].set()
                if job.get('process'):
                    kill(job['process'])
            else:
                now = time.monotonic()
                self.pending_cancellations = {i: t for i, t in self.pending_cancellations.items() if now - t < 120}
                if len(self.pending_cancellations) >= 256:
                    self.pending_cancellations.pop(next(iter(self.pending_cancellations)))
                self.pending_cancellations[job_id] = now
        return bool(job)

    def _process(self, command, directory, env, input_text, timeout, job, *, compiling=False):
        # 编译JSON含依赖绝对路径，单独限1MiB；程序与测试输出仍使用原预算。
        output_limit = 1024 * 1024 if compiling else self.output_limit
        if job['cancel'].is_set():
            return '', '', -1, 'canceled'
        process = subprocess.Popen(command, cwd=directory, env=env, stdin=subprocess.PIPE,
                                   stdout=subprocess.PIPE, stderr=subprocess.PIPE, start_new_session=True)
        process.group_cleanup_lock = threading.Lock()
        process.group_reclaimed = False
        with self.lock:
            job['process'] = process
            if job['cancel'].is_set():
                kill(process)
        try:
            process.stdin.write(input_text.encode('utf-8'))
            process.stdin.close()
        except BrokenPipeError:
            pass
        buffers = {process.stdout: bytearray(), process.stderr: bytearray()}
        status = 'complete'
        deadline = time.monotonic() + timeout
        with selectors.DefaultSelector() as selector:
            for stream in buffers:
                selector.register(stream, selectors.EVENT_READ)
            while selector.get_map():
                if job['cancel'].is_set():
                    status = 'canceled'
                    break
                if time.monotonic() >= deadline:
                    status = 'timeout'
                    break
                for key, _ in selector.select(min(.1, max(0, deadline - time.monotonic()))):
                    chunk = os.read(key.fd, 16384)
                    if not chunk:
                        selector.unregister(key.fileobj)
                        continue
                    target = buffers[key.fileobj]
                    remaining = output_limit - len(target)
                    target.extend(chunk[:remaining])
                    if len(chunk) > remaining:
                        status = 'output_limit'
                        break
                if status != 'complete':
                    break
        if status == 'complete':
            try:
                process.wait(timeout=max(.01, deadline - time.monotonic()))
            except subprocess.TimeoutExpired:
                status = 'timeout'
        if status == 'complete' and job['cancel'].is_set():
            status = 'canceled'
        # 正常结束也回收仍存活的后代，保留已经取得的根进程退出码。
        kill(process)
        for stream in buffers:
            stream.close()
        with self.lock:
            job['process'] = None
        return (buffers[process.stdout].decode('utf-8', errors='replace'),
                buffers[process.stderr].decode('utf-8', errors='replace'), process.returncode, status)

    def execute(self, files, action='run', profile='std', input_text='', args=None, job_id=None, commands=None):
        validate_files(files)
        if action not in ('run', 'check', 'test', 'doc-test') or profile not in MANIFESTS:
            raise ValueError('执行方式或依赖配置不受支持。')
        if commands is not None and (not isinstance(commands, list) or not 1 <= len(commands) <= 32):
            raise ValueError('操作序列须为1–32项。')
        if not isinstance(input_text, str) or len(input_text.encode()) > 16 * 1024:
            raise ValueError('输入超过 16 KiB 或类型不正确。')
        args = args or []
        if not isinstance(args, list) or not all(isinstance(a, str) for a in args) or sum(map(len, args)) > 8192:
            raise ValueError('程序参数格式不正确。')
        job_id = job_id or str(uuid.uuid4())
        if not self.slots.acquire(blocking=False):
            raise ValueError('已有两个程序在执行，请稍后重试。')
        job = {'cancel': threading.Event(), 'process': None}
        with self.lock:
            if job_id in self.jobs:
                self.slots.release()
                raise ValueError('运行 ID 已在使用。')
            self.jobs[job_id] = job
            canceled_at = self.pending_cancellations.pop(job_id, None)
            if canceled_at is not None and time.monotonic() - canceled_at < 120:
                job['cancel'].set()
        started = time.monotonic()
        try:
            SCRATCH.mkdir(parents=True, exist_ok=True)
            with tempfile.TemporaryDirectory(prefix='run-', dir=SCRATCH) as temporary:
                directory = Path(temporary)
                cargo = bool(commands) or profile != 'std' or 'Cargo.toml' in files or 'src/lib.rs' in files or 'src/main.rs' in files
                prepared = dict(files)
                if cargo:
                    prepared = prepare_cargo_files(files, profile)
                for name, source in prepared.items():
                    path = directory / name
                    path.parent.mkdir(parents=True, exist_ok=True)
                    path.write_text(source, encoding='utf-8')
                env = dict(os.environ, CARGO_TARGET_DIR=str(SCRATCH / ('target-' + profile)),
                           CARGO_HOME=str(SCRATCH / 'cargo-home'), CARGO_TERM_COLOR='never', RUST_BACKTRACE='0')
                rustc = tool('rustc')
                cargo_executable = tool('cargo')
                env['RUSTC'] = rustc
                env['PATH'] = str(Path(rustc).parent) + os.pathsep + env.get('PATH', '')
                executable = directory / 'program'
                if commands:
                    result = self._recipe(commands, files, directory, env, input_text, args, job, profile, cargo_executable)
                    result['seconds'] = round(time.monotonic() - started, 3)
                    return result
                if cargo and action in ('test', 'doc-test'):
                    options = ['test', '--quiet'] + (['--locked'] if (directory / 'Cargo.lock').exists() else [])
                    if action == 'doc-test':
                        options.append('--doc')
                    result = self._cargo_tests(options + ['--'] + args, directory, directory, env, job, profile, cargo_executable)
                    result.update(phase='test', seconds=round(time.monotonic() - started, 3))
                    return result
                if cargo:
                    command = [cargo_executable, 'check' if action == 'check' else 'test' if action in ('test', 'doc-test') else 'build',
                               '--offline', '--message-format=json', '--quiet']
                    if (directory / 'Cargo.lock').exists():
                        command.append('--locked')
                    if action == 'run':
                        default_binary = package_binary(directory, default_only=True)
                        if default_binary:
                            command += ['--bin', default_binary]
                    if action == 'doc-test':
                        command.append('--doc')
                    if action in ('test', 'doc-test'):
                        command += ['--', '--test-threads=1']
                else:
                    entry = 'main.rs' if 'main.rs' in prepared else next(n for n in prepared if n.endswith('.rs'))
                    command = [rustc, '--edition=2024', '-W', 'warnings', '--error-format=json', entry, '-o', str(executable)]
                    if action == 'check':
                        command += ['--emit=metadata']
                    if action == 'test':
                        command.append('--test')
                # Cargo 的公共目标目录共享依赖；复制当前可执行文件后才让下一次构建开始。
                with self.compile_lock if cargo else nullcontext():
                  with cargo_lock(profile) if cargo else nullcontext():
                    if cargo:
                        refresh_sources(directory, env['CARGO_TARGET_DIR'])
                    out, errors, code, status = self._process(command, directory, env, '', self.compile_timeout, job, compiling=True)
                    if cargo and action == 'run' and code == 0 and status == 'complete':
                        built = compiled_binary(out, package_binary(directory))
                        if built is None:
                            raise ValueError('本课没有明确可运行的binary，请选择测试或编译检查。')
                        _copy_executable(built, executable)
                diagnostics, rendered, clean_stdout = parse_diagnostics(out if cargo else errors, cargo)
                if cargo:
                    errors += rendered
                    out = clean_stdout
                else:
                    errors = rendered or errors
                phase = 'check' if action == 'check' else 'test' if cargo and action in ('test', 'doc-test') else 'compile'
                evidence = {'compile_command': command, 'cwd': str(directory)}
                if code == 0 and status == 'complete' and action != 'check' and not (cargo and action in ('test', 'doc-test')):
                    run_command = [str(executable)] + (self._harness_args(args) if action == 'test' else args)
                    evidence['run_command'] = run_command
                    out, runtime_errors, code, status = self._process(run_command, directory, env, input_text, self.run_timeout, job)
                    errors += runtime_errors
                    phase = 'test' if action == 'test' else 'run'
                return {'stdout': out, 'stderr': errors, 'exit_code': code, 'status': status, 'phase': phase,
                        'diagnostics': diagnostics, 'seconds': round(time.monotonic() - started, 3), **evidence}
        finally:
            with self.lock:
                self.jobs.pop(job_id, None)
            self.slots.release()

    @staticmethod
    def _path(base, name):
        if not isinstance(name, str) or '\\' in name or PurePosixPath(name).is_absolute() or '..' in PurePosixPath(name).parts:
            raise ValueError('操作路径必须位于当前项目。')
        path = (base / name).resolve()
        if path != base.resolve() and base.resolve() not in path.parents:
            raise ValueError('操作路径超出当前项目。')
        return path

    @staticmethod
    def _harness_args(args, quiet=False):
        args = list(args)
        if not any(a == '--test-threads' or a.startswith('--test-threads=') for a in args):
            args.insert(0, '--test-threads=1')
        if quiet and '--quiet' not in args and '-q' not in args:
            args.append('--quiet')
        return args

    @staticmethod
    def _json_args(args):
        result = []
        skip = False
        for arg in args:
            if skip:
                skip = False
                continue
            if arg == '--message-format':
                skip = True
            elif not arg.startswith('--message-format='):
                result.append(arg)
        return result + ['--message-format=json']

    @staticmethod
    def _test_filter(options):
        value_options = {'--package', '-p', '--exclude', '--features', '-F', '--target', '--target-dir',
                         '--manifest-path', '--jobs', '-j', '--profile', '--config', '--color',
                         '--message-format', '--lockfile-path', '-Z', '--bin', '--test', '--example', '--bench'}
        skip = False
        for index, arg in enumerate(options):
            if skip:
                skip = False
            elif arg in value_options:
                skip = True
            elif not arg.startswith('-'):
                return index, arg
        return None, None

    @staticmethod
    def _test_binary_path(directory, executable):
        return directory / 'test-binaries' / hashlib.sha256(str(executable).encode()).hexdigest() / Path(executable).name

    def _test_compile_env(self, directory, env):
        # env!(CARGO_BIN_EXE_name)在测试编译时固化。把Cargo给出的实际产物路径
        # 指向本job副本，避免集成测试启动邻课后来覆盖的共享binary。
        wrapper = SCRATCH / 'test-rustc-wrapper.py'
        source = '#!' + sys.executable + '\n' + (
            'import hashlib, os, subprocess, sys\n'
            'from pathlib import Path\n'
            'env = dict(os.environ)\n'
            'for key, value in list(env.items()):\n'
            '    if key.startswith("CARGO_BIN_EXE_"):\n'
            '        env[key] = str(Path(env["RUST_TUTORIAL_JOB_DIRECTORY"]) / "test-binaries" / hashlib.sha256(value.encode()).hexdigest() / Path(value).name)\n'
            'sys.exit(subprocess.call(sys.argv[1:], env=env, close_fds=False))\n')
        if not wrapper.exists() or wrapper.read_text() != source:
            with tempfile.NamedTemporaryFile(mode='w', prefix='rustc-wrapper-', dir=SCRATCH, delete=False) as temporary:
                temporary.write(source)
            Path(temporary.name).chmod(0o700)
            os.replace(temporary.name, wrapper)
        return dict(env, RUSTC_WRAPPER=str(wrapper), RUST_TUTORIAL_JOB_DIRECTORY=str(directory))

    def _capture_doctests(self, command, cwd, directory, env, job):
        # Cargo知道实际feature、extern及build-script环境。先让它完成编译并记录
        # rustdoc --test调用，随后锁外执行原调用；不重建依赖或仿造rustdoc接口。
        capture = directory / ('doc-invocations-' + uuid.uuid4().hex + '.jsonl')
        wrapper = directory / ('capture-rustdoc-' + uuid.uuid4().hex + '.py')
        wrapper.write_text('#!' + sys.executable + '\n' +
            'import json, os, subprocess, sys\n'
            'if "--test" in sys.argv[1:]:\n'
            '    record = {"args": sys.argv[1:], "cwd": os.getcwd(), "env": {k:v for k,v in os.environ.items() if (k.startswith(("CARGO_", "DEP_")) or k == "OUT_DIR") and k != "CARGO_MAKEFLAGS"}}\n'
            '    with open(os.environ["RUST_TUTORIAL_DOC_CAPTURE"], "a") as output:\n'
            '        output.write(json.dumps(record) + "\\n")\n'
            'else:\n'
            '    sys.exit(subprocess.call([os.environ["RUST_TUTORIAL_REAL_RUSTDOC"]] + sys.argv[1:], close_fds=False))\n')
        wrapper.chmod(0o700)
        doc_env = dict(env, RUSTDOC=str(wrapper), RUST_TUTORIAL_REAL_RUSTDOC=tool('rustdoc'),
                       RUST_TUTORIAL_DOC_CAPTURE=str(capture))
        out, err, code, status = self._process(command, cwd, doc_env, '', self.compile_timeout, job, compiling=True)
        records = [json.loads(line) for line in capture.read_text().splitlines()] if capture.exists() else []
        if records and code == 0 and status == 'complete':
            # 下次构建可覆盖根crate及本地path依赖。文档测试也需保留自己的库快照。
            snapshot = directory / ('doc-artifacts-' + uuid.uuid4().hex)
            mappings = {}
            for record in records:
                for arg in record['args']:
                    if arg.startswith('dependency='):
                        source = Path(arg.split('=', 1)[1])
                        if str(source) not in mappings:
                            target = snapshot / str(len(mappings))
                            target.mkdir(parents=True, exist_ok=True)
                            for artifact in source.iterdir():
                                if artifact.is_file() and artifact.suffix in ('.rlib', '.rmeta', '.so', '.dylib', '.dll', '.a'):
                                    shutil.copy2(artifact, target / artifact.name)
                            mappings[str(source)] = str(target)
                for index, arg in enumerate(record['args']):
                    if index and record['args'][index - 1] == '--extern' and '=' in arg:
                        source = Path(arg.split('=', 1)[1])
                        if source.is_file() and str(source) not in mappings:
                            target = snapshot / str(len(mappings)) / source.name
                            target.parent.mkdir(parents=True, exist_ok=True)
                            shutil.copy2(source, target)
                            mappings[str(source)] = str(target)
                out_dir = record['env'].get('OUT_DIR')
                if out_dir and Path(out_dir).is_dir() and out_dir not in mappings:
                    target = snapshot / str(len(mappings))
                    shutil.copytree(out_dir, target)
                    mappings[out_dir] = str(target)
            for record in records:
                for old, new in sorted(mappings.items(), key=lambda item: len(item[0]), reverse=True):
                    record['args'] = [arg.replace(old, new) for arg in record['args']]
                    record['env'] = {k: v.replace(old, new) for k, v in record['env'].items()}
        return out, err, code, status, records

    def _cargo_tests(self, argv, cwd, directory, env, job, profile, cargo_executable):
        separator = argv.index('--') if '--' in argv else len(argv)
        options, harness = list(argv[1:separator]), argv[separator + 1:]
        quiet = '--quiet' in options or '-q' in options
        filter_index, test_filter = self._test_filter(options)
        if test_filter:
            harness = [test_filter] + harness
        doc_harness = self._harness_args(harness)
        harness = self._harness_args(harness, quiet)
        doc_only, no_run = '--doc' in options, '--no-run' in options
        explicit_targets = ('--all-targets', '--lib', '--bins', '--bin', '--tests', '--test',
                            '--examples', '--example', '--benches', '--bench')
        include_docs = doc_only or not any(a.split('=', 1)[0] in explicit_targets for a in options)
        commands, test_commands, artifacts, docs = [], [], [], []
        test_binaries = []
        test_kind_order = {'bin': 1, 'example': 2, 'test': 3, 'bench': 4}
        outputs, errors, diagnostics = [], [], []
        has_library = False
        default_doc_sources = set()
        code, status = 0, 'complete'
        with self.compile_lock:
          with cargo_lock(profile):
            refresh_sources(directory, env['CARGO_TARGET_DIR'])
            if not doc_only:
                build_options = self._json_args(options)
                if not no_run:
                    build_options.append('--no-run')
                command = [cargo_executable, '--offline', 'test'] + build_options
                commands.append(command)
                out, err, code, status = self._process(command, cwd, self._test_compile_env(directory, env), '', self.compile_timeout, job, compiling=True)
                found, rendered, plain = parse_diagnostics(out, True)
                outputs.append(plain)
                errors.append(err + rendered)
                diagnostics += found
                if code == 0 and status == 'complete' and not no_run:
                    seen = set()
                    for line in out.splitlines():
                        try:
                            item = json.loads(line)
                        except ValueError:
                            continue
                        if not isinstance(item, dict) or item.get('reason') != 'compiler-artifact':
                            continue
                        executable = item.get('executable')
                        target = item.get('target', {})
                        kinds = target.get('kind', [])
                        library = 'lib' in kinds or 'proc-macro' in kinds
                        if library and target.get('doctest', True) and target.get('src_path'):
                            default_doc_sources.add(str(Path(target['src_path']).resolve()))
                        if library and (item.get('profile', {}).get('test') or item.get('manifest_path') == str(cwd / 'Cargo.toml')):
                            has_library = True
                        if executable and 'bin' in kinds and not item.get('profile', {}).get('test'):
                            local_binary = self._test_binary_path(directory, executable)
                            local_binary.parent.mkdir(parents=True, exist_ok=True)
                            _copy_executable(executable, local_binary)
                            test_binaries.append({'source': executable, 'path': str(local_binary)})
                        if executable and item.get('profile', {}).get('test') and executable not in seen:
                            seen.add(executable)
                            local = directory / ('test-program-' + str(len(artifacts)))
                            _copy_executable(executable, local)
                            package_cwd = Path(item.get('manifest_path', str(cwd / 'Cargo.toml'))).parent
                            package_env = dict(env, CARGO_MANIFEST_DIR=str(package_cwd), CARGO_MANIFEST_PATH=str(package_cwd / 'Cargo.toml'))
                            priority = 0 if library else test_kind_order.get(next(iter(kinds), ''), 5)
                            order = (str(package_cwd), priority, target.get('name', ''))
                            artifacts.append((order, local, package_cwd, package_env))
            if include_docs and (doc_only or (has_library and default_doc_sources)) and not no_run and code == 0 and status == 'complete':
                doc_options = self._json_args([arg for index, arg in enumerate(options) if index != filter_index])
                if '--doc' not in doc_options:
                    doc_options.append('--doc')
                command = [cargo_executable, '--offline', 'test'] + doc_options + ['--'] + doc_harness
                commands.append(command)
                out, err, code, status, docs = self._capture_doctests(command, cwd, directory, env, job)
                if not doc_only:
                    # 显式--doc用于捕获Cargo的真实调用，但默认test仍尊重各库doctest设置。
                    docs = [record for record in docs if str((Path(record['cwd']) / record['args'][record['args'].index('--test') + 1]).resolve()) in default_doc_sources]
                found, rendered, plain = parse_diagnostics(out, True)
                outputs.append(plain)
                errors.append(err + rendered)
                diagnostics += found
        deadline = time.monotonic() + self.run_timeout
        # Cargo's artifact messages can arrive in parallel build completion order.
        artifacts.sort(key=lambda artifact: artifact[0])
        executions = [([str(path)] + harness, package_cwd, package_env)
                      for _, path, package_cwd, package_env in artifacts]
        executions += [([tool('rustdoc')] + record['args'], Path(record['cwd']), dict(env, **record['env'])) for record in docs]
        if code == 0 and status == 'complete':
            fail_fast = '--no-fail-fast' not in options
            for command, run_cwd, run_env in executions:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    code, status = -1, 'timeout'
                    break
                test_commands.append({'command': command, 'cwd': str(run_cwd)})
                out, err, target_code, status = self._process(command, run_cwd, run_env, '', remaining, job)
                outputs.append(out)
                errors.append(err)
                if status != 'complete':
                    code = target_code
                    break
                if target_code != 0:
                    code = target_code
                    if fail_fast:
                        break
        return {'stdout': ''.join(outputs), 'stderr': ''.join(errors), 'exit_code': code, 'status': status,
                'diagnostics': diagnostics, 'compile_command': commands[0] if commands else None,
                'compile_commands': commands, 'test_commands': test_commands, 'test_binaries': test_binaries, 'cwd': str(cwd)}

    def _cargo_run(self, argv, cwd, directory, env, input_text, job, profile, cargo_executable, binary):
        separator = argv.index('--') if '--' in argv else len(argv)
        options = argv[1:separator]
        is_example = any(arg.split('=', 1)[0] == '--example' for arg in options)
        explicit_selection = any(
            arg.split('=', 1)[0] in ('--bin', '--example', '--package', '--manifest-path') or arg.startswith('-p')
            for arg in options
        )
        if not explicit_selection:
            # 运行配方先用 build 取得产物。显式选择清单的默认程序，避免 build 构建同包的其他程序。
            default_binary = package_binary(cwd, default_only=True)
            if default_binary:
                options += ['--bin', default_binary]
        command = [cargo_executable, '--offline', 'build'] + self._json_args(options)
        with self.compile_lock:
          with cargo_lock(profile):
            refresh_sources(directory, env['CARGO_TARGET_DIR'])
            out, err, code, status = self._process(command, cwd, env, '', self.compile_timeout, job, compiling=True)
            if code == 0 and status == 'complete':
                kind = 'example' if is_example else 'bin'
                name = None if is_example else package_binary(cwd)
                built = compiled_binary(out, name, kind)
                if built is None:
                    raise ValueError('找不到指定的 Cargo 可执行目标。')
                _copy_executable(built, binary)
        found, rendered, plain = parse_diagnostics(out, True)
        evidence = {'compile_command': command, 'cwd': str(cwd)}
        err += rendered
        if code == 0 and status == 'complete':
            run_command = [str(binary)] + argv[separator + 1:]
            evidence['run_command'] = run_command
            plain, run_err, code, status = self._process(run_command, cwd, env, input_text, self.run_timeout, job)
            err += run_err
        return {'stdout': plain, 'stderr': err, 'exit_code': code, 'status': status, 'diagnostics': found, **evidence}

    def _recipe(self, commands, submitted, directory, env, input_text, args, job, profile, cargo_executable):
        receipts, outputs, errors, diagnostics = [], [], [], []
        final_code, status = 0, 'complete'
        binary = directory / 'recipe-program'
        for operation in commands:
            kind = operation.get('action')
            cwd = self._path(directory, operation.get('cwd', '.'))
            out, err, code, state = '', '', 0, 'complete'
            receipt = {'action': kind, 'cwd': str(cwd)}
            if kind == 'cargo':
                argv = operation.get('args', [])
                allowed = ('build', 'check', 'run', 'test', 'fmt', 'clippy', 'doc', 'metadata', 'generate-lockfile', 'new', 'init')
                if not isinstance(argv, list) or not argv or argv[0] not in allowed or not all(isinstance(x, str) for x in argv):
                    raise ValueError('Cargo操作不受支持。')
                if argv[0] in ('run', 'test'):
                    result = (self._cargo_run(argv, cwd, directory, env, input_text, job, profile, cargo_executable, binary)
                              if argv[0] == 'run' else self._cargo_tests(argv, cwd, directory, env, job, profile, cargo_executable))
                    out, err, code, state = (result[k] for k in ('stdout', 'stderr', 'exit_code', 'status'))
                    diagnostics += result['diagnostics']
                    receipt.update({k: v for k, v in result.items() if k in ('compile_command', 'compile_commands', 'run_command', 'test_commands')})
                    receipt['command'] = result['compile_command']
                else:
                    actual_args = list(argv)
                    if argv[0] == 'build':
                        actual_args = self._json_args(actual_args)
                    command = [cargo_executable, '--offline'] + actual_args
                    receipt['command'] = command
                    with self.compile_lock:
                      with cargo_lock(profile):
                        refresh_sources(directory, env['CARGO_TARGET_DIR'])
                        out, err, code, state = self._process(command, cwd, env, '', self.compile_timeout, job, compiling=True)
                        if argv[0] == 'build' and code == 0 and state == 'complete':
                            output_name = operation.get('binary') or package_binary(cwd)
                            built = compiled_binary(out, output_name)
                            if built is not None and built.exists():
                                _copy_executable(built, binary)
                    found, rendered, plain = parse_diagnostics(out, True)
                    diagnostics += found
                    if found or any(a == '--message-format=json' for a in actual_args):
                        out = plain
                        err += rendered
            elif kind == 'run-binary':
                if not binary.exists():
                    raise ValueError('先构建需要直接运行的程序。')
                receipt['command'] = [str(binary)] + operation.get('args', args)
                out, err, code, state = self._process(receipt['command'], cwd, env,
                                                     input_text, self.run_timeout, job)
            elif kind == 'write':
                target = self._path(directory, operation['file'])
                target.parent.mkdir(parents=True, exist_ok=True)
                content = submitted[operation['from_file']] if 'from_file' in operation else operation.get('content', '')
                if not isinstance(content, str):
                    raise ValueError('写入内容必须为文字。')
                target.write_text(content)
                receipt['file'] = operation['file']
            elif kind == 'assert-file':
                base = Path(env['CARGO_TARGET_DIR']) if operation.get('artifact') else directory
                target = self._path(base, operation['file'])
                exists = target.is_file()
                contains = operation.get('contains', [])
                if isinstance(contains, str):
                    contains = [contains]
                matched = exists and (not contains or all(s in target.read_text(errors='replace') for s in contains))
                receipt.update(file=operation['file'], exists=exists, contents_match=bool(matched))
                if not matched:
                    code, err = 1, '文件验收失败: ' + operation['file'] + '\n'
            else:
                raise ValueError('未知课程操作。')
            receipt.update(stdout=out, stderr=err, exit_code=code, status=state)
            receipts.append(receipt)
            outputs.append(out)
            errors.append(err)
            final_code, status = code, state
            if state != 'complete' or (code != 0 and not operation.get('continue_on_error', False)):
                break
        return {'stdout': ''.join(outputs), 'stderr': ''.join(errors), 'exit_code': final_code, 'status': status,
                'phase': 'commands', 'diagnostics': diagnostics, 'commands': receipts}


def parse_diagnostics(text, cargo=False):
    diagnostics, rendered, plain = [], [], []
    for line in text.splitlines(keepends=True):
        try:
            item = json.loads(line)
        except (ValueError, TypeError):
            plain.append(line)
            continue
        if not isinstance(item, dict):
            plain.append(line)
            continue
        message = item.get('message') if cargo and item.get('reason') == 'compiler-message' else item if not cargo else None
        if not isinstance(message, dict) or 'level' not in message:
            if not cargo or item.get('reason') not in ('compiler-artifact', 'build-script-executed', 'build-finished'):
                plain.append(line)
            continue
        spans = message.get('spans', [])
        span = next((s for s in spans if s.get('is_primary')), spans[0] if spans else {})
        diagnostics.append({'level': message['level'], 'message': message.get('message', ''),
                            'code': (message.get('code') or {}).get('code'), 'file': span.get('file_name'),
                            'line': span.get('line_start'), 'column': span.get('column_start')})
        rendered.append(message.get('rendered') or message.get('message', '') + '\n')
    return diagnostics, ''.join(rendered), ''.join(plain)


DEFAULT = Runner()
execute = DEFAULT.execute
