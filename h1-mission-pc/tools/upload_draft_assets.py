"""Attach checked installers only to the explicitly selected draft at the running source commit."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess


def upload(repository, tag, commit, assets):
    """Reject published releases and source mismatches; upload binaries with SHA256 sidecars."""
    if not re.fullmatch(r'v[0-9][A-Za-z0-9._-]*', tag):
        raise ValueError('Expected an explicit version tag')
    run = subprocess.run(['gh','release','view',tag,'--repo',repository,'--json','isDraft,targetCommitish'],
                         capture_output=True,text=True,check=True)
    release = json.loads(run.stdout)
    if not release['isDraft'] or release['targetCommitish'] != commit:
        raise ValueError('Release must be a draft at this exact source commit')
    uploads = []
    for asset in assets:
        path = Path(asset)
        if not path.is_file() or not path.stat().st_size or path.stat().st_size >= 2*1024**3:
            raise ValueError('Missing, empty or oversized installer: '+str(path))
        with path.open('rb') as source:
            digest = hashlib.file_digest(source,'sha256').hexdigest()
        checksum = path.with_name(path.name+'.sha256')
        checksum.write_text(digest+'  '+path.name+'\n',encoding='utf-8')
        uploads.extend((str(path),str(checksum)))
    if not uploads:
        raise ValueError('No installers supplied')
    subprocess.run(['gh','release','upload',tag,'--repo',repository,'--clobber',*uploads],check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',required=True)
    parser.add_argument('--tag',required=True)
    parser.add_argument('--commit',required=True)
    parser.add_argument('assets',type=Path,nargs='+')
    args = parser.parse_args()
    upload(args.repo,args.tag,args.commit,args.assets)
