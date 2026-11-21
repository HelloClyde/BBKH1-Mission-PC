"""Render accepted new item icons through the real inventory UI in a private SDL runtime."""

import argparse
import json
import os
from pathlib import Path
import shutil
import struct

from mission_assets.comfy_batch import atomic_json
from merge_surface_profile import copy_immutable
from prepare_tree_fixtures import save_codec
from verify_surface_runtime import file_hash,run_case


def main():
    """Set legal inventory inputs only; run original UI logic without changing user saves."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('game','assets','pack','accepted-review','save','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args()
    game,assets,pack,source,out=[p.resolve() for p in (args.game,args.assets,args.pack,args.save,args.out)]
    if out.exists() or any(out.is_relative_to(p) for p in (game,assets,pack)):
        parser.error('Use a new independent runtime directory')
    source_hash=file_hash(source);payload=source.read_bytes()
    review=json.loads(args.accepted_review.read_text())
    (out/'data/textures').mkdir(parents=True)
    for name in ('h1_mission.exe','SDL2.dll','mission-pc.ini'):shutil.copy2(game/name,out/name)
    for path in (game/'data').iterdir():
        if path.is_file():
            if path.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(path,out/'data'/path.name)
            else:copy_immutable(path,out/'data'/path.name)
    for name in ('textures','terrain','fonts','ui'):
        shutil.copytree(game/'data'/name,out/'data'/name,dirs_exist_ok=True,copy_function=copy_immutable)
    versions={}
    for key,decision in review['resources'].items():
        rid=int(key);record=json.loads((pack/f'{rid:05d}.h1tx.json').read_text())
        assert decision['accepted'] and decision['receipt_sha256']==record['receipt_sha256']
        native=pack/record['file'];stat=native.stat()
        assert stat.st_size==record['bytes'] and stat.st_mtime_ns==record['mtime_ns']
        destination=out/'data/textures'/native.name;copy_immutable(native,destination)
        assert native.samefile(destination) or file_hash(destination)==record['sha256']
        versions[key]=dict(sha256=record['sha256'],receipt_sha256=record['receipt_sha256'],
            staged_file_identity=native.samefile(destination))
    manifest=json.loads((assets/'manifest.json').read_text());entries={e['id']:e for e in manifest['entries']}
    item_ids=[6002,6014,6202,6302,6402,6502,6602,6702,6802]
    definitions=[]
    for rid in item_ids:
        entry=entries[rid];assert entry['type']==6
        record=(assets/entry['editable']).read_bytes();icon=struct.unpack_from('<H',record,0x12)[0]
        assert str(icon) in review['resources']
        definitions.append(dict(item_id=rid,icon_id=icon,
            name=record[4:17].split(b'\0')[0].decode('gbk')))
    decode,encode=save_codec()
    actors=bytearray(payload[16:16+0x2738].translate(decode))
    state=payload[16+0x2738:16+0x2738+0x96].translate(decode);active=state[0x35]
    assert active<5
    for slot,rid in enumerate(item_ids):struct.pack_into('<HH',actors,active*0x7d8+0xb8+slot*4,1,rid)
    fixture=bytearray(payload);fixture[16:16+0x2738]=actors.translate(encode)
    (out/'data/lyxz1.lysav').write_bytes(fixture)
    atomic_json(out/'fixture-provenance.json',dict(source_sha256=source_hash,private_fixture_sha256=file_hash(out/'data/lyxz1.lysav'),
        changed='First9 inventory quantity/item-ID records of active actor only;original item definitions,plot,map and UI logic unchanged',
        item_definitions=definitions,scope='Render-only inventory inputs;not progression or quest completion'))
    config=(out/'data/LyxzConfigInf.txt').read_bytes();controls=struct.unpack_from('<17H',config,11)
    assert controls[2]==25 # Original P inventory binding in this fixture.
    load=(Path(__file__).resolve().parents[1]/'tests/load.txt').read_text()
    inventory=load+'\n2500 19 1\n2670 19 0\n'
    environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    item_pointer=(68<<16)|58
    select_item=f'\n4000 0 {0xc0000000|item_pointer}\n4170 0 {0x80000000|item_pointer}\n'
    results=[]
    for name,script,expected in [
        ('inventory',inventory,[14,6001,6013,6201]),
        ('inventory-details',inventory+select_item+'\n4500 40 1\n4670 40 0\n',[14,6001])]:
        result=run_case(out,name,script,6500,expected,environment)
        result['new_still_resources_loaded']=sorted(set(result['loaded_textures'])&set(map(int,review['resources'])))
        results.append(result)
        atomic_json(out/'results.json',dict(cases=results,native_versions=versions,executable_sha256=file_hash(out/'h1_mission.exe'),
            private_source_unchanged=file_hash(source)==source_hash,
            scope='Actual SDL inventory icons/item details with legal private inventory inputs;remaining portraits/effects reviewed offline'))
    assert file_hash(source)==source_hash


if __name__=='__main__':main()
