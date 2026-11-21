"""Install one frozen, reviewed texture family with a retained backup and user-data proof."""

import argparse
import json
from pathlib import Path

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from merge_surface_profile import copy_immutable


def protected_files(game):
    """Select executable, configuration, saves and accepted world/UI files explicitly."""
    files=[game/'h1_mission.exe',game/'SDL2.dll',game/'mission-pc.ini']
    files.extend(game.glob('*.cmd'))
    files.extend(p for p in (game/'data').iterdir() if p.is_file()
                 and p.suffix.lower() in ('.lysav','.txt','.lib','.idx','.bin','.dat'))
    for name in ('terrain','fonts','ui'):
        files.extend(p for p in (game/'data'/name).rglob('*') if p.is_file())
    return files


def main():
    """Replace immutable texture links, preserving unrelated files and leaving processes alone."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('game','pack','review','test-report','backup','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args()
    game,pack,backup=[p.resolve() for p in (args.game,args.pack,args.backup)]
    if game==pack or backup.is_relative_to(game) or pack.is_relative_to(game):
        parser.error('Native candidates and retained backups must be outside the user runtime')
    review=json.loads(args.review.read_text());test=json.loads(args.test_report.read_text())
    if not test.get('cases') or any(c['exit_code'] or c['render_pending'] or c['bitmap_outside'] for c in test['cases']):
        raise ValueError('Affected native acceptance did not pass')
    selected=set(map(int,review['resources']))
    protected=protected_files(game);before={str(p.relative_to(game)):digest(p) for p in protected}
    previous={p.name:(p.stat().st_size,p.stat().st_mtime_ns) for p in (game/'data/textures').glob('*.h1tx')
              if int(p.stem) not in selected}
    installed=[]
    for rid in sorted(selected):
        decision=review['resources'][str(rid)];record=json.loads((pack/f'{rid:05d}.h1tx.json').read_text())
        assert decision['accepted'] and decision['receipt_sha256']==record['receipt_sha256']
        witness=test['native_versions'][str(rid)]
        assert witness['sha256']==record['sha256']
        source=pack/record['file'];stat=source.stat()
        assert stat.st_size==record['bytes'] and stat.st_mtime_ns==record['mtime_ns']
        target=game/'data/textures'/source.name
        if target.exists() and not source.samefile(target):
            retained=backup/source.name
            if not retained.exists():copy_immutable(target,retained)
        copy_immutable(source,target)
        identical=source.samefile(target)
        assert identical or digest(target)==record['sha256']
        installed.append(dict(id=rid,sha256=record['sha256'],bytes=record['bytes'],receipt_sha256=record['receipt_sha256'],
            same_file_as_staged_candidate=identical))
    after={str(p.relative_to(game)):digest(p) for p in protected}
    assert before==after
    unchanged={p.name:(p.stat().st_size,p.stat().st_mtime_ns) for p in (game/'data/textures').glob('*.h1tx')
               if int(p.stem) not in selected}
    assert previous==unchanged
    result=dict(status='family-installed',complete=False,installed=installed,installed_count=len(installed),
        current_native_textures=len(list((game/'data/textures').glob('*.h1tx'))),
        accepted_review_sha256=digest(args.review),test_report_sha256=digest(args.test_report),
        native_scope=test.get('scope'),protected_files_before=before,protected_files_after=after,
        protected_unchanged=True,unrelated_textures_unchanged=len(previous),
        user_process_stopped=False,user_saves_unchanged=True,game_relaunched=False)
    atomic_json(args.out,result)
    marker=game/'ASSET-COMPLETION-IN-PROGRESS.json'
    previous_marker=json.loads(marker.read_text()) if marker.exists() else dict(installed=[])
    combined={item['id']:item for item in previous_marker['installed']}
    combined.update({item['id']:item for item in installed})
    previous_marker.update(status='running',complete=False,installed=list(combined.values()),
        installed_count=len(combined),current_native_textures=result['current_native_textures'],
        latest_install_record=str(args.out),user_saves_unchanged=True,user_process_stopped=False)
    atomic_json(marker,previous_marker)
    print(json.dumps(dict(installed=len(installed),total=result['current_native_textures'],protected_unchanged=True)),flush=True)


if __name__=='__main__':main()
