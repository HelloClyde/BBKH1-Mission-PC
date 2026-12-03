"""Compare entire original, accepted LoRA, and FLUX terrain maps with synchronized navigation."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
from urllib.parse import quote

from PIL import Image
from mission_assets.ground_context import map_cells
from restore_map_lora import write_json


def label_withdrawn_flux(template):
    """Distinguish the retained FLUX experiment from the restored, active V17B game art."""
    replacements = {
        '替换前 · LoRA V17B': '当前游戏 · LoRA V17B',
        '本次 · FLUX Tile 1.0': '试验 · FLUX Tile 1.0（未采用）',
        '替换前高清地图': '当前游戏 V17B 地图',
        '本次 FLUX 地图': '未采用的 FLUX 试验地图',
        '2 替换前': '2 当前 V17B',
        '3 本次': '3 FLUX 试验',
        '本次 1:1': 'FLUX 1:1',
        '本地图已全部替换': 'FLUX 已生成；游戏使用 V17B',
        '替换前：已验收 LoRA V17B。 本次：': '当前游戏：LoRA V17B。 未采用试验：',
        '原始、已验收 LoRA、FLUX 1.0 的地面母版对比。': '原始、当前游戏 LoRA V17B、未采用的 FLUX 1.0 地面母版对比。',
    }
    for original, replacement in replacements.items():
        template = template.replace(original, replacement)
    return template


def build(repo, latest, out):
    """Reuse the verified original layers and expose every FLUX center at its true map position."""
    plan = json.loads((latest/'plan.json').read_text())
    source = repo/'docs/map-comparison'
    out.mkdir(parents=True,exist_ok=True)
    for sub in ('data','overviews'): (out/sub).mkdir(exist_ok=True)
    resources = {r['id']:r for r in plan['source_resources']}
    progress = json.loads((latest/'progress.json').read_text())
    ready_keys = {key for job in plan['jobs'][:progress['completed_patches']] for key in job['frames']}
    allowed = set(); index = []; thumbs = {}; coverage = {}
    def url(path):
        value = quote(os.path.relpath(path,out).replace('\\','/'),safe='/._-')
        allowed.add(value)
        return value
    def thumb(path):
        path = path.resolve()
        if path not in thumbs:
            with Image.open(path) as im:
                rgba = im.convert('RGBA')
                thumbnail = rgba.resize((32,16),Image.Resampling.LANCZOS)
                thumbnail.putalpha(rgba.getchannel('A').resize((32,16),Image.Resampling.NEAREST))
                thumbs[path] = thumbnail
        return thumbs[path]
    # Predeclare only this plan's exact output PNGs so the local server can keep
    # the same confined whitelist while successive snapshots become complete.
    for resource in resources.values():
        for tile in resource['tiles']:
            if isinstance(tile,str): url(latest/'tiles'/Path(tile).name)
    for meta in plan['maps']:
        mid,rid = meta['map_id'],meta['image_id']
        record = json.loads((source/'data'/f'{mid}.js').read_text().split('=',1)[1].rstrip(';\n'))
        for key in ('world','latestBefore','overviewBefore','latestInputPolicy','latestFixPolicy'): record.pop(key,None)
        record['atlas'] = url(repo/'assets/mission'/meta['atlas_file'])
        resource = resources[rid]; before = []; after = []; tile_thumbs = []; old_thumbs = []; ready = 0; total = 0
        for tile in resource['tiles']:
            if isinstance(tile,str):
                old = repo/'assets/mission-hd-scene'/tile; new = latest/'tiles'/Path(tile).name
                before.append(url(old)); total += 1
                if Path(tile).stem in ready_keys:
                    if not new.is_file(): raise ValueError('Completed frame is missing: '+str(new))
                    ready += 1
                else: new = old
                after.append(url(new)); tile_thumbs.append(thumb(new)); old_thumbs.append(thumb(old))
            else:
                before.append(tile); after.append(tile)
                tile_thumbs.append(Image.new('RGBA',(32,16),tuple(tile['solid'])))
                old_thumbs.append(tile_thumbs[-1])
        record.update(current=before,latest=after,physical=[[384,192],[384,192]],flux_ready=ready,flux_total=total)
        _,_,_,cells = map_cells((repo/'assets/mission'/meta['map_file']).read_bytes(),len(after))
        canvas = Image.new('RGBA',(record['width']//2,record['height']//2)); before_canvas = Image.new('RGBA',canvas.size)
        for cell in cells:
            position = (cell['x']//2,cell['y']//2)
            canvas.alpha_composite(tile_thumbs[cell['slot']],position)
            before_canvas.alpha_composite(old_thumbs[cell['slot']],position)
        overviews = []
        for layer in range(3):
            target = out/'overviews'/f'{mid}-{layer}.webp'
            if layer==2: canvas.save(target,lossless=True,method=4)
            elif layer==1: before_canvas.save(target,lossless=True,method=4)
            else:
                original = source/record['overviews'][0 if layer==0 else 2]
                shutil.copyfile(original,target)
            overviews.append(url(target))
        record['overviews'] = overviews
        path = out/'data'/f'{mid}.js'
        path.write_text('window.MAP_COMPARE_DATA['+str(mid)+']='+json.dumps(record,ensure_ascii=False,separators=(',',':'))+';\n',encoding='utf-8')
        url(path)
        index.append(dict(id=mid,image=rid,width=record['width'],height=record['height'],label='光明城' if mid==742 else '地图 '+str(mid)))
        coverage[str(mid)] = dict(ready=ready,total=total)
    template = Path(__file__).with_name('map_comparison_template.html').read_text(encoding='utf-8')
    template = template.replace('__MAP_INDEX__',json.dumps(index,ensure_ascii=False))
    template = template.replace('替换前 · SeedVR / 高清','替换前 · LoRA V17B').replace('本次 · LoRA V17B','本次 · FLUX Tile 1.0')
    template = template.replace('本次 LoRA 地图','本次 FLUX 地图')
    template = re.sub(r'<select id="latestMode".*?</select>','<select id="latestMode" hidden><option value="after">FLUX Tile 1.0</option></select>',template)
    template = re.sub(r'function updateLatestLabel\(\).*?(?=\nfunction visiblePanes)',
        "function updateLatestLabel(){if(!map)return;$('latestMode').disabled=true;$('latestHeading').innerHTML='<b>03</b>本次 · FLUX Tile 1.0';panes[2].badge.textContent='真实邻接上下文 · 6× 图块';$('reviewNote').textContent=map.flux_ready===map.flux_total?'本地图已全部替换':'生成中：'+map.flux_ready+' / '+map.flux_total+' 个图格，未完成位置暂用旧版';}",template,flags=re.S)
    template = re.sub(r"\$\('sourceNote'\)\.textContent=map\.world\?.*?;\$\('reviewNote'\)",
        "$('sourceNote').textContent='替换前：已验收 LoRA V17B。 本次：真实相邻大块 → FLUX Tile 1.0 → 原位置提取中心。';$('reviewNote')",template)
    template = re.sub(r'<div class="help">.*?</div></details>',
        '<div class="help"><p>滚轮缩放、按住拖动，三栏共用地图坐标。F 全图；1 / 2 / 3 单栏；Esc 返回三栏。</p><p>原始、已验收 LoRA、FLUX 1.0 的地面母版对比。未叠加建筑和人物，未经过成品包有损压缩。自动模式放大后加载原生图块。</p><p>FLUX 使用真实相邻上下文、1024 空间图块、128 重叠、12 倍推理后缩回 6 倍；维持已验收的 6 倍透明度。新纹理重复使用仍可能出现明暗或材质接缝，请同时查看全图和细节。</p></div></details>',template,flags=re.S)
    completion = latest/'completion.json'
    if completion.exists() and json.loads(completion.read_text()).get('user_visual_accepted') is False:
        template = label_withdrawn_flux(template)
    (out/'index.html').write_text(template,encoding='utf-8')
    write_json(out/'viewer.json',dict(allowedImages=sorted(allowed),coverage=coverage,complete=all(v['ready']==v['total'] for v in coverage.values())))
    print(json.dumps(dict(maps=len(index),complete=all(v['ready']==v['total'] for v in coverage.values()),files=len(allowed))),flush=True)


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2]); p.add_argument('--latest',type=Path,required=True); p.add_argument('--out',type=Path,required=True)
    a = p.parse_args(); build(a.repo.resolve(),a.latest.resolve(),a.out.resolve())
