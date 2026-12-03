"""Build an offline, synchronized map viewer referencing the existing native-resolution assets."""
import argparse
import base64
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
from urllib.parse import quote

from PIL import Image
from mission_assets.ground_context import map_cells


def fingerprint(path):
    with path.open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()


def write_html(out, db=None):
    """Refresh just the UI while reusing the already verified map/image exports."""
    if db is None:
        db=[]
        for data in sorted((out/'data').glob('*.js')):
            m=json.loads(data.read_text(encoding='utf-8').split('=',1)[1].rstrip(';\n'))
            db.append(dict(id=m['id'],image=m['image'],width=m['width'],height=m['height'],label='光明城' if m['id']==742 else '地图 '+str(m['id'])))
        if not db:raise ValueError('Build the map data before using --html-only')
    template=Path(__file__).with_name('map_comparison_template.html').read_text(encoding='utf-8')
    (out/'index.html').write_text(template.replace('__MAP_INDEX__',json.dumps(db,ensure_ascii=False,separators=(',',':'))),encoding='utf-8')


def update_latest(repo, out, latest, only_maps=None):
    """Reuse validated original/current layers; add repaired LoRA with a raw-result toggle."""
    completed=json.loads((latest/'completion.json').read_text(encoding='utf-8'))
    assert completed['complete'] and completed['map_count']==30
    resources={r['id']:r for r in json.loads((latest/'profile.json').read_text(encoding='utf-8'))['resources']}
    plan=json.loads((latest/'plan.json').read_text(encoding='utf-8'))
    cache={}
    def url(path):return quote(os.path.relpath(path,out).replace('\\','/'),safe='/._-')
    for meta in plan['maps']:
        if only_maps and meta['map_id'] not in only_maps:continue
        mid,iid=meta['map_id'],meta['image_id'];data_path=out/'data'/f'{mid}.js'
        record=json.loads(data_path.read_text(encoding='utf-8').split('=',1)[1].rstrip(';\n'))
        assert (record['id'],record['image'])==(mid,iid)
        if 'latestBefore' not in record:
            record['latestBefore']=record['latest']
            record['overviewBefore']=f'overviews/{mid}-before.webp'
            shutil.copyfile(out/record['overviews'][2],out/record['overviewBefore'])
        assert fingerprint(repo/'assets/mission'/meta['map_file'])==meta['map_sha256']
        _,_,_,cells=map_cells((repo/'assets/mission'/meta['map_file']).read_bytes(),len(resources[iid]['tiles']))
        canvas=Image.new('RGBA',(record['width']//2,record['height']//2));frames=[];thumbs=[]
        with Image.open(repo/'assets/mission'/meta['atlas_file']) as im:atlas=im.convert('RGBA')
        for entry in resources[iid]['tiles']:
            if isinstance(entry,str):
                path=(latest/entry).resolve();assert path.is_relative_to(repo) and path.is_file()
                if str(path) not in cache:
                    with Image.open(path) as im:cache[str(path)]=im.convert('RGBA').resize((32,16),Image.Resampling.NEAREST)
                thumbs.append(cache[str(path)]);frames.append(url(path))
            elif 'solid' in entry:
                thumbs.append(Image.new('RGBA',(32,16),tuple(entry['solid'])));frames.append({'solid':entry['solid']})
            else:
                slot=entry['original_frame'];x,y=slot%10*64,slot//10*32
                thumbs.append(atlas.crop((x,y,x+64,y+32)).resize((32,16),Image.Resampling.NEAREST));frames.append({'original':slot})
        for cell in cells:canvas.alpha_composite(thumbs[cell['slot']],(cell['x']//2,cell['y']//2))
        canvas.save(out/record['overviews'][2],lossless=True,method=4)
        record.update(latest=frames,latestFixPolicy=completed['policy'])
        refresh=completed.get('input_refresh',{})
        refreshed=set(refresh.get('keys',[]))
        if any(isinstance(t,str) and Path(t).stem in refreshed for t in resources[iid]['tiles']):
            record['latestInputPolicy']=refresh['input_policy']
        data_path.write_text('window.MAP_COMPARE_DATA['+str(mid)+']='+json.dumps(record,ensure_ascii=False,separators=(',',':')).replace('<','\\u003c')+';\n',encoding='utf-8')
        print(f'Updated repaired LoRA map {mid}; original/current exports reused',flush=True)
    write_html(out)
    info=json.loads((out/'build-info.json').read_text(encoding='utf-8'));info.update(latest_edge_policy=completed['policy'],raw_lora_toggle=True)
    (out/'build-info.json').write_text(json.dumps(info,ensure_ascii=False,indent=2),encoding='utf-8')


def build(repo,out):
    """Write small overviews and per-map JS; native images remain in their original directories."""
    assets=repo/'assets/mission';current=repo/'assets/mission-hd-scene';latest=repo/'assets/mission-map-lora-v17b'
    out.mkdir(parents=True,exist_ok=True)
    for sub in ('data','overviews'):(out/sub).mkdir(exist_ok=True)
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    # Keep the accepted comparison's SeedVR baseline after promoting LoRA to the game profile.
    baseline=current/'profile-before-map-lora-v17b-20261201.json'
    if not baseline.exists():baseline=current/'profile.json'
    profiles=[{r['id']:r for r in json.loads(p.read_text())['resources']} for p in (baseline,latest/'profile.json')]
    sources=json.loads((current/'sources.json').read_text())
    plan=json.loads((latest/'plan.json').read_text())
    world_root=current/'world-ground';world=json.loads((world_root/'manifest.json').read_text())
    assert world['complete'] and world['map_id']==742
    db=[];counts={};thumb_cache={};checked_world=False
    def url(path):return quote(os.path.relpath(path,out).replace('\\','/'),safe='/._-')
    def thumb(path):
        key=str(path)
        if key not in thumb_cache:
            with Image.open(path) as im:thumb_cache[key]=im.convert('RGBA').resize((32,16),Image.Resampling.NEAREST)
        return thumb_cache[key]
    for meta in sorted(plan['maps'],key=lambda m:m['map_id']):
        mid,iid=meta['map_id'],meta['image_id']
        raw=(assets/meta['map_file']).read_bytes();assert fingerprint(assets/meta['map_file'])==meta['map_sha256']
        _,cols,rows,cells=map_cells(raw,entries[iid]['image']['tile_count'])
        assert cols%2==rows%2==0
        width,height=cols*32+32,rows*8+32
        atlas_path=assets/meta['atlas_file']
        with Image.open(atlas_path) as im:atlas=im.convert('RGBA')
        original_tiles={}
        def original(slot):
            if slot not in original_tiles:
                x,y=slot%10*64,slot//10*32
                original_tiles[slot]=atlas.crop((x,y,x+64,y+32)).resize((32,16),Image.Resampling.NEAREST)
            return original_tiles[slot]
        representations=[];layers=[]
        original_canvas=Image.new('RGBA',(width//2,height//2))
        for c in cells:original_canvas.alpha_composite(original(c['slot']),(c['x']//2,c['y']//2))
        original_canvas.save(out/'overviews'/f'{mid}-0.webp',lossless=True,method=4)
        for index,(root,profile) in enumerate(zip((current,latest),profiles),1):
            resource=profile[iid];canvas=Image.new('RGBA',(width//2,height//2));frame_thumbs=[];frames=[]
            for slot,entry in enumerate(resource['tiles']):
                if isinstance(entry,str):
                    path=root/entry
                    if not path.is_file():raise FileNotFoundError(path)
                    frame_thumbs.append(thumb(path));frames.append(url(path))
                elif 'solid' in entry:
                    frame_thumbs.append(Image.new('RGBA',(32,16),tuple(entry['solid'])));frames.append({'solid':entry['solid']})
                else:
                    frame_thumbs.append(original(entry['original_frame']));frames.append({'original':entry['original_frame']})
            for c in cells:canvas.alpha_composite(frame_thumbs[c['slot']],(c['x']//2,c['y']//2))
            if index==1 and mid==world['map_id']:
                assert world['resource_id']==iid and world['logical_size']==[width,height] and world['map_sha256']==meta['map_sha256']
                for chunk in world['chunks']:
                    path=world_root/chunk['png']
                    if not checked_world and fingerprint(path)!=chunk['sha256']:raise ValueError('Current world master changed')
                    with Image.open(path) as im:
                        expected=(chunk['width']*world['density'],chunk['height']*world['density'])
                        assert im.mode=='RGBA' and im.size==expected
                        tile=im.resize((chunk['width']//2,chunk['height']//2),Image.Resampling.NEAREST)
                    canvas.alpha_composite(tile,(chunk['x']//2,chunk['y']//2))
                checked_world=True
            canvas.save(out/'overviews'/f'{mid}-{index}.webp',lossless=True,method=4)
            layers.append(frames);representations.append([resource['width'],resource['height']])
        method_counts=Counter()
        for t in profiles[0][iid]['tiles']:
            if isinstance(t,str):method_counts[sources.get(Path(t).stem,{}).get('method','现有高清母版')]+=1
        record=dict(id=mid,image=iid,width=width,height=height,columns=cols,rows=rows,
            atlas=url(atlas_path),atlasColumns=10,current=layers[0],latest=layers[1],physical=representations,
            cells=base64.b64encode(struct.pack('<'+'H'*len(cells),*[c['slot'] for c in cells])).decode(),
            overviews=[f'overviews/{mid}-{i}.webp' for i in range(3)],methods=dict(method_counts))
        if mid==742:
            record['world']=dict(density=world['density'],excluded=world['excluded_original_slots'],
                chunks=[dict(x=c['x'],y=c['y'],width=c['width'],height=c['height'],url=url(world_root/c['png'])) for c in world['chunks']])
        (out/'data'/f'{mid}.js').write_text('window.MAP_COMPARE_DATA['+str(mid)+']='+json.dumps(record,ensure_ascii=False,separators=(',',':')).replace('<','\\u003c')+';\n',encoding='utf-8')
        db.append(dict(id=mid,image=iid,width=width,height=height,label='光明城' if mid==742 else '地图 '+str(mid)))
        counts[str(mid)]=dict(cells=len(cells),native_tiles=len(layers[1]),world_chunks=len(record.get('world',{}).get('chunks',[])))
        print(f'Viewer map {mid}: {len(cells)} placements; native images referenced without duplication',flush=True)
    write_html(out,db)
    result=dict(maps=len(db),columns=['原始素材','当前高清素材（光明城 SeedVR 世界地面）','本次 LoRA V17B'],
        coordinate_space='original logical map pixels; shared camera',overview_density=.5,
        native_images_reused=True,current_world_master_verified=checked_world,map_counts=counts,
        note='Original and latest are actual atlas reconstructions. Current city overlays accepted world-ground masters; other maps show current HD atlas materials without runtime terrain smoothing, grass-detail synthesis or package lossy compression.')
    (out/'build-info.json').write_text(json.dumps(result,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (out/'README.txt').write_text('地图三栏对比\n\n双击 index.html 可离线打开，保留此目录与仓库素材的相对位置。\n'
        '滚轮任意缩放，按住左键拖动；三栏共享世界坐标。全图按钮看全局，本次像素1:1按6倍逻辑缩放看原生像素。'
        '也可切单栏并用1/2/3切换版本。触屏支持单指拖动、双指缩放。\n'
        '概览使用0.5倍无损缩略图；放大后按需载入原生PNG，可切换“原生图块”强制精细显示。'
        '光明城当前列叠加已接受的整图SeedVR世界地面，水面沿用现有图集；其他地图为当前高清图集拼接。'
        '这里比较可编辑素材，未叠加建筑、角色或运行时地面处理，也不包含成品包有损压缩。\n'
        '原始列保留原图占位色；本次10、418号过渡图块仍带边缘复核标记。相应定位按钮可直接检查。\n',encoding='utf-8-sig')
    return result


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path)
    parser.add_argument('--html-only',action='store_true',help='Reuse existing map data and overviews, update only HTML')
    parser.add_argument('--update-latest',type=Path,help='Update only LoRA from this repaired export, retaining a before/after toggle')
    parser.add_argument('--maps',type=int,nargs='+',help='Restrict --update-latest to changed map IDs')
    args=parser.parse_args();repo=args.repo.resolve();out=(args.out or repo/'docs/map-comparison').resolve()
    if args.html_only:
        write_html(out);print('Viewer HTML updated; verified source exports reused',flush=True);return
    if args.update_latest:
        update_latest(repo,out,args.update_latest.resolve(),set(args.maps or []));return
    print(json.dumps(build(repo,out),ensure_ascii=False)[:250],flush=True)


if __name__=='__main__':main()
