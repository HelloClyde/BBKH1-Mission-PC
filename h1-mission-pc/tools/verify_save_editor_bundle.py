"""Start the actual frozen EXE with Python/Tcl environment removed and verify its bundled UI."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
from save_editor.model import FIELDS


def verify(executable, report_path):
    """A successful Python-source launch is insufficient; execute the packaged program itself."""
    executable, report_path = Path(executable).resolve(), Path(report_path).resolve()
    if report_path.exists(): raise ValueError('Use a fresh startup report path')
    report_path.parent.mkdir(parents=True, exist_ok=True)
    environment = os.environ.copy()
    for name in ('PYTHONHOME', 'PYTHONPATH', 'TCL_LIBRARY', 'TK_LIBRARY', 'CONDA_PREFIX'):
        environment.pop(name, None)
    windows = environment.get('SYSTEMROOT', 'C:/Windows')
    environment['PATH'] = windows + '/System32;' + windows
    result = subprocess.run([str(executable), '--self-test-report', str(report_path)], env=environment,
                            cwd=executable.parent, timeout=45, capture_output=True)
    report = json.loads(report_path.read_text(encoding='utf-8'))
    assert result.returncode == 0 and report['complete'], report
    assert report['frozen'] and report['catalog_items'] == 163 and report['fields'] == len(FIELDS) and report['tabs'] == 3
    assert report['max_level'] == 99 and report['max_level_action']
    assert report['combat_repair_action']
    report['python_environment_removed'] = True
    report['executable_sha256'] = hashlib.sha256(executable.read_bytes()).hexdigest()
    internal = executable.parent / '_internal'
    assert internal.is_dir(), 'Keep the complete editor directory, including _internal'
    files = [executable] + sorted(path for path in internal.rglob('*') if path.is_file())
    report['distribution'] = 'complete-directory'
    report['bundle_bytes'] = sum(path.stat().st_size for path in files)
    report['files_sha256'] = {path.relative_to(executable.parent).as_posix(): hashlib.sha256(path.read_bytes()).hexdigest() for path in files}
    report_path.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({key: value for key, value in report.items() if key != 'files_sha256'}, ensure_ascii=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', type=Path, required=True); parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args(); verify(args.exe, args.out)
