#!/usr/bin/env python3
"""Build the original task engine for native runtime integration."""
import argparse
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('main', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--sanitize', action='store_true')
    parser.add_argument('--link', action='append', default=[])
    parser.add_argument('--extra', action='append', default=[])
    parser.add_argument('--include', action='append', default=[])
    parser.add_argument('--include-dir', action='append', default=[])
    parser.add_argument('--define', action='append', default=[])
    parser.add_argument('--quote-dir', action='append', default=[])
    parser.add_argument('--compiler-flag', action='append', default=[])
    args = parser.parse_args()
    sources = (ROOT / 'ports/runtime/task_sources.txt').read_text().splitlines()
    flags = ['-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer'] if args.sanitize else ['-O2']
    command = ['gcc', '-std=c17', '-Wall', '-Wextra', '-Werror', '-Wno-error=maybe-uninitialized', '-Wno-unused-parameter', '-Wno-cast-function-type', '-Wno-missing-braces', '-Wno-implicit-fallthrough',
               '-DAWDS_NATIVE=1', *['-D'+d for d in args.define], '-fno-strict-aliasing', *[a for d in args.quote_dir for a in ('-iquote',d)], '-iquote', 'ports/compat', '-iquote', 'include',
               '-Iports/runtime', *[arg for directory in args.include_dir for arg in ('-I', directory)],
               *[arg for header in args.include for arg in ('-include', header)], *flags, *args.compiler_flag, *sources, 'ports/runtime/task_runtime.c',
               *args.extra, str(args.main), *args.link, '-o', str(args.out)]
    args.out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(command, cwd=ROOT, check=True)


if __name__ == '__main__':
    main()
