"""Stage and install only complete NPC body/shadow textures; keep runtime archives and saves intact."""

import argparse
import hashlib
import json
from pathlib import Path
import uuid

from mission_assets.comfy_batch import atomic_json
from mission_assets.npc_catalog import inventory,coverage,TEXTURE_HEADER
from mission_assets.textures import load_profile,write_profile_texture


def file_digest(path):
    """Check the existing runtime's source archive without materializing it in memory."""
    digest=hashlib.sha256()
    with path.open('rb') as stream:
        while block:=stream.read(1024*1024):digest.update(block)
    return digest.hexdigest()


class DigestWriter:
    """Hash exactly the bytes streamed to a newly generated native texture."""
    def __init__(self,stream):
        self.stream=stream
        self.digest=hashlib.sha256()

    def write(self,data):
        """Forward a complete block and update its SHA-256."""
        count=self.stream.write(data)
        if count!=len(data):raise OSError('Short native texture write')
        self.digest.update(data)
        return count


def main():
    """Reject partial coverage and a mismatched game before writing the isolated staging directory."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,default=Path(__file__).resolve().parents[2]/'assets/mission')
    parser.add_argument('--profile',type=Path,required=True)
    parser.add_argument('--data',type=Path,required=True,help='Existing runtime data directory')
    args=parser.parse_args()
    assets,data=args.assets.resolve(),args.data.resolve()
    if data.is_relative_to(assets):parser.error('Do not write generated runtime data into original assets')
    manifest=json.loads((assets/'manifest.json').read_text(encoding='utf-8'))
    root,resources,profile=load_profile(args.profile,assets,manifest)
    for filename,key in [('DataLib.dat','data_sha256'),('DataLibIndex.dat','index_sha256')]:
        if file_digest(data/filename)!=manifest['archive'][key]:
            parser.error('Runtime archive differs from source: '+filename)
    catalog=inventory(assets)
    ready=coverage(catalog,args.profile)
    if ready['missing_or_invalid']:parser.error('Incomplete NPC coverage: '+str(ready['missing_or_invalid']))
    ids=sorted({layout['image_id'] for layout in catalog['npc_layouts']}|
               {layout['shadow_id'] for layout in catalog['npc_layouts'] if layout.get('shadow_id')})
    if set(ids)-resources.keys():parser.error('Missing required NPC shadow profiles')
    entries={entry['id']:entry for entry in manifest['entries']}
    staging=data.parent/('.npc-textures-'+uuid.uuid4().hex)
    staging.mkdir()
    results=[]
    # No existing texture is opened for writing. All inputs and all new files are
    # validated before the first atomic replacement; a failed build keeps its staging.
    for resource_id in ids:
        resource=resources[resource_id]
        path=staging/f'{resource_id:05d}.h1tx'
        with path.open('wb') as stream:
            output=DigestWriter(stream)
            write_profile_texture(output,resource,entries[resource_id]['image'],root)
            digest=output.digest.hexdigest()
        expected=TEXTURE_HEADER.size+resource['width']*resource['height']*resource['columns']*resource['rows']*4
        if path.stat().st_size!=expected:raise ValueError('Incomplete staged texture: '+str(resource_id))
        results.append(dict(resource_id=resource_id,bytes=expected,sha256=digest))
    target=data/'textures';target.mkdir(exist_ok=True)
    for resource_id in ids:
        path=staging/f'{resource_id:05d}.h1tx'
        path.replace(target/path.name)
    staging.rmdir()
    report=dict(format='h1-npc-texture-install',version=1,render=profile['render'],
                npc_atlases=catalog['npc_atlases'],npc_pose_slots=catalog['npc_pose_slots'],
                native_texture_files=len(ids),native_texture_bytes=sum(r['bytes'] for r in results),
                original_archives_verified=True,saves_modified=False,results=results,
                profile_sha256=file_digest(args.profile))
    atomic_json(data/'npc-texture-install.json',report)
    print(json.dumps({key:value for key,value in report.items() if key!='results'}))


if __name__=='__main__':
    main()
