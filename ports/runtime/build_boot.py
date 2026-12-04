#!/usr/bin/env python3
"""Build the current original startup integration; missing services remain fatal."""
from pathlib import Path
import subprocess
import sys
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
if not (ROOT / "build/native/startup.bin").is_file():
    subprocess.run([sys.executable, 'ports/tools/prepare_native_presentation.py'], cwd=ROOT, check=True)
command = [sys.executable, 'ports/runtime/build_task_runtime.py', 'ports/runtime/native_boot.c',
           '--out', 'build/native/awds_native_boot', '--include', 'ports/runtime/native_startup.h',
           '--extra', 'ports/runtime/native_data.c', '--include-dir', 'extracted/AWRE', '--include-dir', 'ports/common']
if '--sanitize' in sys.argv: command.append('--sanitize')
for source in (ROOT / 'ports/runtime/boot_sources.txt').read_text().splitlines():
    command.extend(['--extra', source])
subprocess.run(command, cwd=ROOT, check=True)
