#!/usr/bin/env python3
"""Build original direct-map preparation; this does not start gameplay."""
from pathlib import Path
import subprocess
import sys
import prepare_battle
ROOT=Path(__file__).resolve().parents[2]
if '--retail-ai' in sys.argv and '--legacy-cpu' in sys.argv:raise SystemExit('Choose retail AI or legacy CPU, not both')
native_data = ROOT / 'build/native'
overlays = ROOT / 'extract/arm9_overlays'
if not (native_data / 'ui_data.bin').is_file() and (overlays / 'ov000.bin').is_file():
 subprocess.run([sys.executable,'ports/tools/prepare_native_ui.py'],cwd=ROOT,check=True)
if (overlays / 'ov001.bin').is_file() and not all(
 (native_data / name).is_file() for name in ('campaign_events.bin', 'campaign_credits.bin', 'map_catalog.bin')
):
 subprocess.run([sys.executable,'ports/tools/prepare_native_campaign.py'],cwd=ROOT,check=True)
if (overlays / 'ov000.bin').is_file() and not all(
 (native_data / name).is_file() for name in ('presentation.bin', 'commander_rules.bin', 'startup.bin', 'survival.bin')
):
 subprocess.run([sys.executable,'ports/tools/prepare_native_presentation.py'],cwd=ROOT,check=True)
if not (native_data / 'intro_data_v2.bin').is_file() and (overlays / 'ov004.bin').is_file():
 subprocess.run([sys.executable,'ports/tools/prepare_native_intro.py'],cwd=ROOT,check=True)
if (overlays / 'ov002.bin').is_file() and not all((native_data / name).is_file() for name in ('land.bin','factory.bin','corner.bin','cutscene.bin','field_v3.bin','cpu.bin','day.bin','tilefx.bin','capture.bin','objectfx.bin','blastfx.bin','cargo.bin')):
 subprocess.run([sys.executable,'ports/tools/prepare_native_battle_art.py'],cwd=ROOT,check=True)
prepare_battle.main()
battle_menu='--battle-menu-checks' in sys.argv
ai_checks='--retail-ai-checks' in sys.argv
live='--live' in sys.argv
cutscene='--cutscene-checks' in sys.argv
cos='--co-checks' in sys.argv
menu='--menu-checks' in sys.argv
versus='--versus-checks' in sys.argv
fuel='--fuel-checks' in sys.argv
weather='--weather-checks' in sys.argv
match='--match-checks' in sys.argv
command=[sys.executable,'ports/runtime/build_task_runtime.py','ports/tests/battle_menu_checks.c' if battle_menu else 'ports/tests/retail_ai_checks.c' if ai_checks else 'ports/windows/battle_main.c' if live else 'ports/tests/cutscene_checks.c' if cutscene else 'ports/tests/co_checks.c' if cos else 'ports/tests/versus_checks.c' if versus else 'ports/tests/menu_checks.c' if menu else 'ports/tests/fuel_checks.c' if fuel else 'ports/tests/weather_checks.c' if weather else 'ports/tests/match_checks.c' if match else 'ports/tests/archive/battle_checks.c' if '--archived-battle-checks' in sys.argv else 'ports/tests/battle_menu_checks.c',
 '--out','build/native/awds_battle_menu_checks' if battle_menu else 'build/native/awds_retail_ai_checks' if ai_checks else 'build/native/awds_battle_live' if live else 'build/native/awds_cutscene_checks' if cutscene else 'build/native/awds_co_checks' if cos else 'build/native/awds_versus_checks' if versus else 'build/native/awds_menu_checks' if menu else 'build/native/awds_fuel_checks' if fuel else 'build/native/awds_weather_checks' if weather else 'build/native/awds_match_checks' if match else 'build/native/awds_battle_checks' if '--archived-battle-checks' in sys.argv else 'build/native/awds_battle_menu_checks','--include','ports/runtime/native_startup.h',
 '--include-dir','extracted/AWRE',
 '--include-dir','ports/common','--include-dir','build/gen','--include-dir','ports/runtime/retail_ai','--include-dir','ports/runtime/intro_original','--include-dir','build/gen/native-intro']
command+=['--compiler-flag=-Wno-unknown-pragmas']
if '--sanitize' in sys.argv: command.append('--sanitize')
if sys.platform!='win32':command+=['--link=-lm']
sources=[]
for name in ['boot_sources.txt','battle_sources.txt']:
 sources+=(ROOT/'ports/runtime'/name).read_text().splitlines()
sources+=(ROOT/'build/gen/native-intro/sources.txt').read_text().splitlines()
if live:
 sources+=['ports/windows/sdl_runtime.c','ports/windows/controller_input.c']
 if sys.platform!='win32': command+=['--link=-ldl']
if '--retail-ai' in sys.argv or ai_checks or (live and '--legacy-cpu' not in sys.argv):
 if not (live or ai_checks or battle_menu): raise SystemExit('--retail-ai requires --live or dedicated retail/menu checks')
 import prepare_retail_ai
 prepare_retail_ai.main()
 subprocess.run([sys.executable,'ports/tools/resolve_retail_ai_support.py'],cwd=ROOT,check=True)
 sources=[s for s in sources if not s.startswith(('src/game/main/ai/','build/gen/native-battle/cpu_')) and s not in ('ports/runtime/cpu_policy.c','ports/runtime/cpu_jump.c')]
 for manifest in ('retail_ai_sources.txt','retail_ai_support_sources.txt'):
  sources+=(ROOT/'ports/runtime'/manifest).read_text().splitlines()
 command+=['--compiler-flag=-Wno-error','--define','AWDS_RETAIL_AI_INTEGRATION=1','--quote-dir','ports/runtime/retail_ai/include','--quote-dir','ports/runtime/retail_ai']
if ai_checks: command+=['--compiler-flag=-O0']
for source in dict.fromkeys(sources): command+=['--extra',source]
subprocess.run(command,cwd=ROOT,check=True)
