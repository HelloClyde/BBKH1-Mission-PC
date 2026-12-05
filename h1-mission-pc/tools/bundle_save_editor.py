"""Build a small standalone Windows editor without packaging game data or player saves."""
import argparse
from pathlib import Path
import subprocess
import sys


def main():
    """Use local, reviewed source and the checked catalog; outputs are kept outside the source tree."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--work', type=Path, required=True)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    if sys.platform != 'win32': raise SystemExit('Standalone EXE packaging requires Windows; source runs with Python/Tk on other desktop platforms.')
    args.out.mkdir(parents=True, exist_ok=True); args.work.mkdir(parents=True, exist_ok=True)
    subprocess.run([sys.executable, '-m', 'PyInstaller', '--noconfirm', '--clean', '--onefile', '--windowed',
        '--name', 'H1-Mission-Save-Editor', '--icon', str(root / 'assets/branding/mission-hd/mission.ico'),
        '--add-data', str(root / 'h1-mission-pc/tools/save_editor/catalog.json') + ';save_editor',
        '--distpath', str(args.out.resolve()), '--workpath', str((args.work / 'work').resolve()),
        '--specpath', str(args.work.resolve()), str(root / 'h1-mission-pc/tools/save_editor.py')], check=True)


if __name__ == '__main__': main()
