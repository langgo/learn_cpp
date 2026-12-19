"""Prepare the declared dependencies once, before offline lesson execution."""

import os
from pathlib import Path
import subprocess

from runner import ROOT, SCRATCH, manifest, tool


def main():
    SCRATCH.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, CARGO_HOME=str(SCRATCH / 'cargo-home'), CARGO_TARGET_DIR=str(SCRATCH / 'target-web'))
    cargo = tool('cargo')
    env['RUSTC'] = tool('rustc')
    for profile in ('std', 'tokio', 'web'):
        directory = ROOT / 'runtime' / profile
        (directory / 'src').mkdir(parents=True, exist_ok=True)
        (directory / 'Cargo.toml').write_text(manifest(profile))
        (directory / 'src' / 'main.rs').write_text('fn main() {}\n')
        if not (directory / 'Cargo.lock').exists():
            subprocess.run([cargo, 'generate-lockfile'], cwd=directory, env=env, check=True)
        subprocess.run([cargo, 'fetch', '--locked'], cwd=directory, env=env, check=True)
        env['CARGO_TARGET_DIR'] = str(SCRATCH / ('target-' + profile))
        subprocess.run([cargo, 'build', '--locked'], cwd=directory, env=env, check=True)
        print('Prepared:', profile, flush=True)


if __name__ == '__main__':
    main()
