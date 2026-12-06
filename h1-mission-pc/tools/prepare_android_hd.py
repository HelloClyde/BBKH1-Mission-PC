"""Extract only accepted compressed runtime data from a pinned, verified Windows/shared-data package."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import zipfile
from verify_runtime_package import verify

def prepare(archive,profile,destination,expected,platform='android'):
    if platform not in ('android','macos'):raise ValueError('Unsupported HD platform')
    archive,profile,destination=map(Path,(archive,profile,destination))
    if destination.exists():raise ValueError('Use a fresh HD staging directory')
    with archive.open('rb') as stream:actual=hashlib.file_digest(stream,'sha256').hexdigest()
    if actual!=expected:raise ValueError('Shared HD package SHA256 mismatch')
    result=verify(archive)
    with zipfile.ZipFile(archive) as source:
        identity=json.loads(source.read('data-build.json'))
        if identity['quality']!='2k' or identity['texture_count']!=1232 or identity['animation_count']!=105:
            raise ValueError('Not the complete accepted HD runtime')
        if identity['profile_sha256']!=hashlib.sha256(profile.read_bytes()).hexdigest():
            raise ValueError('Published HD data differs from the current accepted texture profile')
        destination.mkdir(parents=True)
        for member in source.infolist():
            name=member.filename
            if not (name.startswith('data/') or name in ['mission-pc.ini','data-build.json']):continue
            target=(destination/name).resolve()
            if not target.is_relative_to(destination.resolve()) or name.endswith(('.lysav','.tmp')):
                raise ValueError('Invalid distribution member')
            if member.is_dir():target.mkdir(parents=True,exist_ok=True);continue
            target.parent.mkdir(parents=True,exist_ok=True)
            with source.open(member) as incoming,target.open('wb') as output:shutil.copyfileobj(incoming,output,1048576)
    proof={'complete':True,'platform':platform,'archive_sha256':actual,'profile_sha256':identity['profile_sha256'],'runtime':result}
    (destination/(platform+'-hd-source.json')).write_text(json.dumps(proof,indent=2)+'\n')
    print(json.dumps(proof))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for name in ['archive','profile','out']:p.add_argument('--'+name,type=Path,required=True)
    p.add_argument('--sha256',required=True);p.add_argument('--platform',choices=('android','macos'),default='android')
    a=p.parse_args();prepare(a.archive,a.profile,a.out,a.sha256,a.platform)
