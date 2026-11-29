"""Run a regression script in an isolated Cinema 4D process."""
import argparse
import os
from pathlib import Path
import subprocess
import json

p=argparse.ArgumentParser()
program_files = os.environ.get('ProgramW6432') or os.environ.get('ProgramFiles')
default_host = 'c4dpy.exe'
if program_files:
    installed_host = Path(program_files) / 'Maxon Cinema 4D 2026' / 'c4dpy.exe'
    if installed_host.is_file():
        default_host = str(installed_host)
p.add_argument('--host', default=default_host, help='Path to the Cinema 4D Python host')
p.add_argument('--modules',required=True,help='Directory containing the test plugin')
p.add_argument('--test',default='host_smoke.py',choices=['host_smoke.py','inspect_scene.py'])
p.add_argument('--report',default='scene-inventory-with-plugin.json')
a=p.parse_args()
root=Path(__file__).resolve().parents[1]
env=dict(os.environ)
env['g_additionalModulePath']=str(Path(a.modules).resolve())
env['MS_OCEAN_REPORT']=a.report
try:
    result = subprocess.run([a.host, str(root / 'tests' / a.test)], env=env)
except FileNotFoundError:
    p.error(f"Could not find '{a.host}'. Pass --host with the path to c4dpy.")
if result.returncode:
    raise SystemExit(result.returncode)
report_path=root/'tests/results'/('host-smoke.json' if a.test=='host_smoke.py' else a.report)
report=json.loads(report_path.read_text(encoding='utf-8'))
raise SystemExit(0 if report.get('stage')=='complete' and not report.get('error') else 1)
