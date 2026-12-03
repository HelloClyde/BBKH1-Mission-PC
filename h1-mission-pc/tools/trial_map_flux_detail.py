"""Review three ground materials with high-strength FLUX Tile using true map-neighbor contexts."""
import argparse,functools,json
from pathlib import Path
import struct

import cv2
import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt
from mission_assets.ground_context import map_cells
from mission_assets.ground_edges import clean_source_tile,diamond_mask
from mission_assets.flux_surface import surface_workflow
from restore_map_lora import sha,write_json
from restore_tree_family import run_recorded
from restore_menu_flux_regions import color_match

CASES=[dict(id=1,name='road',label='光明城砖道',x=1504,y=688,slot=219,
    prompt='Repaint the existing small irregular flat paving stones: legible chipped stone edges, mineral grain, fine cracks and clean shallow mortar joints. Preserve the road footprint, diagonal stone-course direction and existing paving scale. Keep the pale warm limestone palette. No raised boulders or extra paving outside the road.'),
    dict(id=2,name='grass',label='光明城草地',x=2496,y=1248,slot=31,
    prompt='Repaint a close isometric ground surface of very short natural grass with fine small blades, sparse tiny dry tips, granular soil showing through and subtle organic variation. Preserve the original grass coverage and patch boundaries. No tall tufts, bushes, broad leaves, flowers or oversized plants.'),
    dict(id=3,name='soil',label='碎石土与草地过渡',x=1824,y=1456,slot=135,
    prompt='Repaint the existing pale compact dry earth and sparse short grass: explicit tiny mineral grains, little flat pebbles, shallow irregular cracks, worn soil texture and crisp existing grass-to-earth transitions. Retain the dry grey-beige palette and the original material distribution. No cobblestone road where there was none, mud, large rocks or new vegetation.')]
COMMON=('High-detail repaint of this exact isometric fantasy game ground texture. This is a '
        'crop of an actual continuous map, with its real adjacent tiles. Preserve the macro '
        'material layout, scale, camera, perspective and light direction, while replacing old '
        'blurry texture with explicit fine material structure. Use stable diffuse game lighting. '
        'This is ground only: no buildings, characters, signs, lettering, borders or objects '
        'casting shadows. No painterly smearing, sharpening halos or random white speckle. ')


class Ground:
    """Sample each world point from its owner diamond, matching the game's continuous atlas renderer."""
    def __init__(self,repo):
        self.repo=repo;self.assets=repo/'assets/mission';self.base=repo/'assets/mission-hd-scene'
        self.raw=(self.assets/'maps/00742.map').read_bytes();self.columns,self.rows=struct.unpack_from('<HH',self.raw,6)
        self.cells=np.frombuffer(self.raw,dtype='<u4',count=self.columns*self.rows,offset=36).reshape(self.rows,self.columns)
        self.resource=next(r for r in json.loads((self.base/'profile.json').read_text())['resources'] if r['id']==741)
        with Image.open(self.assets/'images/00741.png') as im:self.original=im.convert('RGBA')
        self.used={}

    @functools.lru_cache(maxsize=96)
    def frame(self,slot,current):
        if current:
            tile=self.resource['tiles'][slot]
            if not isinstance(tile,str):raise ValueError('Pilot context includes a solid/empty tile')
            path=(self.base/tile).resolve()
            if not path.is_relative_to(self.base):raise ValueError('Current tile path escaped profile')
            self.used[str(path)]=sha(path)
            with Image.open(path) as im:im=im.convert('RGBA')
        else:
            x,y=slot%10*64,slot//10*32;im,_=clean_source_tile(self.original.crop((x,y,x+64,y+32)))
        pixels=np.array(im);visible=pixels[:,:,3]>0
        if not visible.any():raise ValueError('Pilot context includes an empty source frame')
        distance,index=distance_transform_edt(~visible,return_indices=True)
        rgb=pixels[:,:,:3].copy();rgb[~visible]=rgb[index[0][~visible],index[1][~visible]]
        return rgb,visible,distance

    def render(self,box,current,density=6):
        left,top,right,bottom=box;width=(right-left)*density;height=(bottom-top)*density
        yy,xx=np.mgrid[:height,:width];wx=left+(xx+.5)/density;wy=top+(yy+.5)/density
        u=wx/64+wy/32-.5;v=-wx/64+wy/32+.5;a=np.floor(u).astype(int);b=np.floor(v).astype(int)
        col=a-b;row=2*(a+b)
        if col.min()<0 or row.min()<0 or col.max()>=self.columns or row.max()>=self.rows:raise ValueError('Context crosses map boundary')
        slots=self.cells[row,col]&0x7fff;result=np.zeros((height,width,3),np.uint8)
        fu=u-a;fv=v-b
        for slot in np.unique(slots):
            rgb,visible,distance=self.frame(int(slot),current);h,w=visible.shape;mask=slots==slot
            tx=np.minimum(w-1,np.maximum(0,((fu[mask]-fv[mask]+1)*.5*w).astype(int)))
            ty=np.minimum(h-1,np.maximum(0,((fu[mask]+fv[mask])*.5*h).astype(int)))
            # Extend the discrete raster edge only; refuse real transparent ground cutouts here.
            if distance[ty,tx].max()>3:raise ValueError(f'Pilot context has alpha distance {distance[ty,tx].max():.2f} in slot {slot}, current={current}')
            result[mask]=rgb[ty,tx]
        key=(result[:,:,0]>245)&(result[:,:,1]<20)&(result[:,:,2]>245)
        if key.any():raise ValueError('Reserved magenta reached model context')
        return Image.fromarray(result)


def main():
    """Produce review candidates only; center exports explicitly do not authorize game installation."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path,required=True);parser.add_argument('--comfy-input',type=Path,required=True)
    parser.add_argument('--url',default='http://127.0.0.1:8188');parser.add_argument('--prepare-only',action='store_true')
    args=parser.parse_args();repo=args.repo.resolve();out=args.out.resolve();out.mkdir(parents=True,exist_ok=True)
    ground=Ground(repo);jobs=[];geometry=diamond_mask();alpha=Image.fromarray(geometry.astype(np.uint8)*255)
    for case in CASES:
        slot=case['slot'];folder=out/case['name'];folder.mkdir(exist_ok=True)
        placements=[(c*32,row*8) for row in range(0,ground.rows,2)
                    for c in range((row//2)%2,ground.columns,2)
                    if int(ground.cells[row,c])&0x7fff==slot]
        placements.sort(key=lambda p:abs(p[0]-case['x'])+abs(p[1]-case['y']))
        # Reuse this same artwork at an actual placement with fully opaque neighbors.
        # Transparent shore/key-transition samples are a separate future workflow.
        for x,y in placements:
            box=[x-64,y-32,x+128,y+64]
            try:
                original=ground.render(box,False);current=ground.render(box,True)
                break
            except ValueError as error:
                if not any(s in str(error) for s in ['alpha distance','empty source','solid/empty','map boundary']):raise
        else:raise ValueError('No opaque actual-map context for '+case['name'])
        original.save(folder/'original-context.png');current.save(folder/'current-context.png')
        source=ground.original.crop((slot%10*64,slot//10*32,slot%10*64+64,slot//10*32+32));source,_=clean_source_tile(source);source.save(folder/'original-center.png')
        current_path=ground.base/ground.resource['tiles'][slot]
        with Image.open(current_path) as im:im.convert('RGBA').save(folder/'current-center.png')
        jobs.append(dict(case,x=x,y=y,world_box=box,logical_context=[192,96],physical_context=[1152,576],
            inference_context=[2304,1152],center_crop=[384,192,768,384],map_id=742,image_id=741,
            input_sha256=sha(folder/'current-context.png'),prompt=COMMON+case['prompt']))
    identity=dict(format='h1-map-flux-detail-pilot',version=1,pilot_only=True,game_installed=False,
        source='current accepted LoRA V17B ground PNGs, real surrounding map positions',
        map_sha256=sha(ground.assets/'maps/00742.map'),original_atlas_sha256=sha(ground.assets/'images/00741.png'),
        terrain_profile_sha256=__import__('hashlib').sha256(json.dumps(ground.resource,sort_keys=True).encode()).hexdigest(),
        used_frame_sha256=ground.used,jobs=jobs,strengths=[.875,1.0],tile_size=1024,overlap=128,seed=42,
        model='flux-2-klein-9b-fp8.safetensors',target_density=6,inference_density=12,
        alpha_policy='opaque ground cases only; export uses fixed diamond geometry, never enlarged original subject alpha')
    old=out/'plan.json'
    if old.exists() and json.loads(old.read_text())!=identity:raise ValueError('Pilot inputs changed; use another output directory')
    write_json(old,identity);print('Prepared three true-map contexts; no key-colored input or real alpha cutouts.',flush=True)
    if args.prepare_only:return
    all_results=[]
    for job in jobs:
        folder=out/job['name'];current=Image.open(folder/'current-context.png').convert('RGB')
        reference='h1_map_flux_detail/'+job['input_sha256']+'.png';upload=args.comfy_input.resolve()/reference
        upload.parent.mkdir(parents=True,exist_ok=True);current.save(upload)
        variants=[]
        for strength in identity['strengths']:
            label='strength-'+str(strength).replace('.','');candidate=folder/label;candidate.mkdir(exist_ok=True)
            graph=surface_workflow(reference,(2304,1152),job['prompt'],'h1_map_flux_detail/'+job['name']+'/'+label,denoise=strength)
            write_json(candidate/'workflow.api.json',graph);record=run_recorded(graph,candidate,args.url)
            with Image.open(candidate/'tile-rgb.png') as im:native=im.convert('RGB')
            if native.size!=(2304,1152):raise ValueError('Unexpected model output geometry')
            context=native.resize((1152,576),Image.Resampling.LANCZOS)
            context=color_match(current,context);context.save(candidate/'context.png')
            center=context.crop((384,192,768,384)).convert('RGBA');center.putalpha(alpha)
            pixels=np.array(center);pixels[~geometry]=0;center=Image.fromarray(pixels);center.save(candidate/'center.png')
            replaced=current.convert('RGBA');replaced.alpha_composite(center,(384,192));replaced.save(candidate/'center-replaced.png')
            report=dict(denoise=strength,steps=graph['14']['inputs']['steps'],prompt_id=record['prompt_id'],
                raw_native_sha256=record['output_sha256'],context_sha256=sha(candidate/'context.png'),
                center_sha256=sha(candidate/'center.png'),center_size=[384,192],
                fixed_diamond_geometry=True,context_native_size=[2304,1152],source_mask_reapplied=False,
                warning='Continuous-context rendering is a candidate; isolated center reuse can expose material/style seams.')
            write_json(candidate/'result.json',report);variants.append(report)
            print('Ground candidate ready '+job['name']+' '+str(strength),flush=True)
        all_results.append(dict(job=job,variants=variants));write_json(out/'progress.json',dict(completed=len(all_results),total=3))
    write_json(out/'result.json',dict(complete=True,pilot_only=True,game_installed=False,cases=all_results,
        limit='Three opaque city materials only; no batch restoration, runtime installation, transparent shore handling or all-map seam guarantee.'))


if __name__=='__main__':main()
