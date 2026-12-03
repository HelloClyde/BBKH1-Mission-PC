"""Build a synchronized review of six foreground pilots, including real map placements."""
import argparse
from functools import lru_cache
import json
import os
from pathlib import Path
import struct
from urllib.parse import quote

from PIL import Image
from mission_assets.ground_context import map_cells
from restore_map_lora import sha,write_json


def build(repo,pilot,out,inventory):
    """Export independent comparison assets only; never alter the accepted game profile."""
    out.mkdir(parents=True,exist_ok=True);scenes=out/'scenes';scenes.mkdir(exist_ok=True)
    plan=json.loads((pilot/'plan.json').read_text())
    assets=repo/'assets/mission';base=repo/'assets/mission-hd-scene'
    profile={r['id']:r for r in json.loads((base/'profile.json').read_text())['resources']}
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    inventory=json.loads(inventory.read_text());refs={r['id']:r for r in inventory['resources']}
    maps={};data=[];allowed=set()
    def url(path):
        path=path.resolve()
        if not path.is_relative_to(repo):raise ValueError('Viewer source outside repository')
        result=quote(os.path.relpath(path,out).replace('\\','/'),safe='/.-_')
        allowed.add(result);return result
    @lru_cache(maxsize=24)
    def image(path):
        with Image.open(path) as im:return im.convert('RGBA')
    def frame(rid,slot=0):
        r=profile[rid];tile=r['tiles'][slot]
        if isinstance(tile,str):return image(str((base/tile).resolve()))
        if 'solid' in tile:return Image.new('RGBA',(r['width'],r['height']),tuple(tile['solid']))
        raise ValueError('Unsupported foreground scene source')
    def map_data(mid):
        if mid not in maps:
            raw=(assets/entries[mid]['editable']).read_bytes()
            terrain,cols,rows,cells=map_cells(raw,len(profile[struct.unpack_from('<H',raw,2)[0]]['tiles']))
            count=struct.unpack_from('<H',raw,14)[0];offset=struct.unpack_from('<I',raw,20)[0];objects=[]
            for index in range(count):
                col,row,descriptor,slot,flags=struct.unpack_from('<3H2B',raw,offset+index*8)
                entry=entries.get(descriptor)
                if not entry or entry['type']!=4:continue
                record=(assets/entry['editable']).read_bytes()
                if len(record)<20:continue
                ax,ay,w,h,rid=struct.unpack_from('<hh3H',record)
                if rid not in profile:continue
                wx=col*32+((row+1)%2)*16+16;wy=row*8+8
                objects.append(dict(id=rid,slot=slot,index=index,left=wx-ax-16,top=wy-ay-8,
                                    width=w,height=h,depth=wy,col=col,row=row))
            maps[mid]=(terrain,cols,rows,cells,objects)
        return maps[mid]
    for job in plan.get('samples',plan['jobs']):
        rid=job['id'];key=f'{rid:05d}';record=json.loads((pilot/'records'/(key+'.json')).read_text())
        if sha(pilot/'tiles'/(key+'.png'))!=record['tile_sha256']:raise ValueError('Pilot PNG changed')
        if sha(Path(job['current']))!=job['current_sha256']:raise ValueError('Current comparison PNG changed')
        reference=next((r for r in refs[rid]['references'] if r['map_id']==742),refs[rid]['references'][0])
        mid=reference['map_id'];terrain,cols,rows,cells,objects=map_data(mid)
        focus=next(o for o in objects if o['id']==rid and o['col']==reference['col'] and o['row']==reference['row'])
        width=max(480,focus['width']+100);height=max(340,focus['height']+90)
        left=round(focus['left']+focus['width']/2-width/2);top=round(focus['top']+focus['height']/2-height/2)
        density=3;size=(width*density,height*density)
        ground=Image.new('RGBA',size,(32,33,29,255))
        for cell in cells:
            x,y=cell['x'],cell['y']
            if x+64<left or y+32<top or x>left+width or y>top+height:continue
            tile=frame(terrain,cell['slot']).resize((64*density,32*density),Image.Resampling.LANCZOS)
            ground.alpha_composite(tile,((x-left)*density,(y-top)*density))
        layers=[]
        originals=image(job['source']);restored=image(str(pilot/'tiles'/(key+'.png')))
        for layer in range(3):
            scene=ground.copy()
            for obj in sorted(objects,key=lambda o:(o['depth'],o['index'])):
                x,y,w,h=obj['left'],obj['top'],obj['width'],obj['height']
                if x+w<left or y+h<top or x>left+width or y>top+height:continue
                r=profile[obj['id']];slot=obj['slot']%(r['columns']*r['rows'])
                tile=(originals if layer==0 else restored) if obj['id']==rid and layer!=1 else frame(obj['id'],slot)
                tile=tile.resize((w*density,h*density),Image.Resampling.LANCZOS)
                scene.alpha_composite(tile,((x-left)*density,(y-top)*density))
            dest=scenes/f'{key}-{layer}.jpg';scene.convert('RGB').save(dest,quality=95,subsampling=0);layers.append(url(dest))
        data.append(dict(id=rid,label=job['label'],logical=job['logical'],physical=job['size'],
            images=[url(Path(job['source'])),url(Path(job['current'])),url(pilot/'tiles'/(key+'.png'))],
            sceneImages=layers,sceneSize=[width,height],map_id=mid,original_placements=refs[rid]['placements'],
            alpha_iou=record['source_mask_iou_for_review_only'],native=url(pilot/'native'/(key+'.png')),
            input=url(Path(job['input'])),source_alpha_reapplied=False))
        print('Built foreground comparison '+key,flush=True)
    document=dict(format='h1-foreground-pilot-comparison',version=1,pilot_only=True,bulk_authorized=False,
        resources_total=len(refs),placements_total=sum(r['placements'] for r in refs.values()),cases=data,
        lora_sha256=plan['lora_sha256'],seed=2026,strength=1,allowedImages=sorted(allowed),
        scene_note='Original map coordinates and anchors; only selected foreground category varies, ground and other objects fixed to the current accepted profile. Static preview without actors or runtime effects.')
    write_json(out/'viewer.json',document)
    template=Path(__file__).with_name('foreground_comparison_template.html').read_text(encoding='utf-8')
    (out/'index.html').write_text(template.replace('__FOREGROUND_DATA__',json.dumps(document,ensure_ascii=False).replace('<','\\u003c')),encoding='utf-8')
    write_json(pilot/'review.json',dict(complete=True,pilot_only=True,bulk_authorized=False,samples=6,
        generated_alpha_only=True,source_mask_reapplied=False,current_game_changed=False,viewer='../../docs/foreground-comparison/index.html',
        sample_resource_ids=[r['id'] for r in data],limitations='Ground-trained LoRA; foreground generalization and shape preservation require user review.'))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--pilot',type=Path,required=True);parser.add_argument('--inventory',type=Path,required=True)
    args=parser.parse_args();repo=args.repo.resolve();build(repo,args.pilot.resolve(),repo/'docs/foreground-comparison',args.inventory)


if __name__=='__main__':main()
