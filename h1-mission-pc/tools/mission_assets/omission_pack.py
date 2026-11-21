"""Reassemble restored runtime poses into unchanged original compression slots."""

import hashlib
import json
from pathlib import Path

from PIL import Image

from .comfy_batch import atomic_json
from .hybrid_plan import atomic_png
from .omission_mattes import matte_quality


def digest(path):
    """Hash one explicit candidate or source file without scanning unrelated caches."""
    hasher = hashlib.sha256()
    with Path(path).open('rb') as stream:
        while chunk := stream.read(1024*1024):
            hasher.update(chunk)
    return hasher.hexdigest()


def candidate_frames(work, record):
    """Require every original pose/direction; partial model jobs never become a resource."""
    rid = record['id']
    if record['kind'] in ('actor','actor-alt','shadow','matte'):
        family = 'actor-results' if record['kind'] in ('actor','actor-alt') else 'shadow-results'
        root = work / family / f'{rid:05d}'
        reports, frames = [], []
        for direction in range(record['virtual']['rows']):
            folder = root / f'direction-{direction}'
            report = json.loads((folder/'result.json').read_text())
            if family=='actor-results':
                report=dict(report,identity=json.loads((folder/'identity.json').read_text()))
            if report.get('source_mask_reapplied') is not False:
                raise ValueError(f'Unverified new matte: {rid}/{direction}')
            if len(report['rgba']) != record['virtual']['columns']:
                raise ValueError(f'Incomplete pose set: {rid}/{direction}')
            frames.extend(folder / name for name in report['rgba'])
            reports.append(report)
    else:
        root = work/'still-results'/f'{rid:05d}'
        report = json.loads((root/'resource.json').read_text())
        if report['record'] != record:
            raise ValueError('Still restoration plan changed')
        frames = [root / name for name in report['rgba']]
        reports = report['restorations']
    if len(frames) != record['virtual']['columns']*record['virtual']['rows']:
        raise ValueError(f'Incomplete virtual grid: {rid}')
    if not all(path.is_file() for path in frames):
        raise ValueError(f'Missing candidate PNG: {rid}')
    return frames, reports


def compression_tiles(record, frames):
    """Map logical grid boundaries once, including whole-sheet compression resources.

    Runtime pose grids and the source compression grid need not coincide. New
    frames are resized by at most rounding differences to shared integer bounds;
    cropping then preserves every logical slot and the original full image ratio.
    """
    columns, rows = record['virtual']['columns'], record['virtual']['rows']
    tile_width, tile_height = record['size']
    full_width, full_height = record['full_target']
    if len(frames) != columns*rows:
        raise ValueError('Incomplete runtime pose grid')
    bounds_x = [round(i*full_width/columns) for i in range(columns+1)]
    bounds_y = [round(i*full_height/rows) for i in range(rows+1)]
    for row in range(record['rows']):
        for column in range(record['columns']):
            left, top = column*tile_width, row*tile_height
            right, bottom = left+tile_width, top+tile_height
            tile = Image.new('RGBA', (tile_width, tile_height))
            for pose_row in range(rows):
                if bounds_y[pose_row]>=bottom or bounds_y[pose_row+1]<=top:
                    continue
                for pose_column in range(columns):
                    x0, x1 = bounds_x[pose_column:pose_column+2]
                    y0, y1 = bounds_y[pose_row:pose_row+2]
                    if x0>=right or x1<=left:
                        continue
                    with Image.open(frames[pose_row*columns+pose_column]) as image:
                        image = image.convert('RGBA')
                        if image.size != (x1-x0,y1-y0):
                            image = image.resize((x1-x0,y1-y0),Image.Resampling.LANCZOS)
                        overlap = max(left,x0),max(top,y0),min(right,x1),min(bottom,y1)
                        fragment = image.crop((overlap[0]-x0,overlap[1]-y0,
                                               overlap[2]-x0,overlap[3]-y0))
                        tile.paste(fragment,(overlap[0]-left,overlap[1]-top))
            yield tile


def copy_jobs(work, output, record, reports):
    """Package actual model graphs/hashes once; local runtime caches are not dependencies."""
    jobs = {}
    if record['kind'] in ('actor','actor-alt'):
        paths = [work/'actor-results'/f"{record['id']:05d}"/f'direction-{direction}'/name
                 for direction in range(record['virtual']['rows'])
                 for name in ('seed-video-job.json','birefnet-job.json')]
    else:
        paths = []
        def visit(value):
            if isinstance(value,dict):
                if 'job' in value:
                    paths.append(Path(value['job']))
                for child in value.values():
                    visit(child)
            elif isinstance(value,list):
                for child in value:
                    visit(child)
        visit(reports)
    for path in paths:
        if not path.exists():
            # A checkpoint may predate a cross-volume cache relocation.
            for marker in ('shadow-cache','still-cache'):
                if marker in path.parts:
                    path = work.joinpath(*path.parts[path.parts.index(marker):])
                    break
        job = json.loads(path.read_text())
        if job.get('status')!='complete' or not job.get('output_sha256'):
            raise ValueError(f'Model job is incomplete: {path}')
        if not job['identity']['engine'].startswith(('seedvr','birefnet')):
            raise ValueError('Unexpected restoration model')
        name = f"jobs/{job['prompt_id']}.json"
        data = path.read_bytes()
        target = output/name
        target.parent.mkdir(parents=True,exist_ok=True)
        if target.exists() and target.read_bytes()!=data:
            raise ValueError('Model record changed after packaging')
        if not target.exists():
            target.write_bytes(data)
        jobs[job['prompt_id']] = name
    if record['kind']!='primitive' and not any(
            json.loads((output/name).read_text())['identity']['engine'].startswith('seedvr')
            for name in jobs.values()):
        raise ValueError('An omitted non-primitive resource requires SeedVR')
    return jobs


def assemble_resource(work, assets, output, record):
    """Write editable PNGs and QA evidence, leaving accepted base artwork untouched."""
    folder = output/'completion'/f"{record['id']:05d}"
    receipt = folder/'resource.json'
    if receipt.exists():
        previous = json.loads(receipt.read_text())
        if previous['record']!=record:
            raise ValueError('Assembly input changed')
        if any(digest(output/p)!=h for p,h in previous['output_sha256'].items()):
            raise ValueError('Packaged candidate changed')
        if any(digest(work/p)!=h for p,h in previous['input_sha256'].items()):
            raise ValueError('Restored pose changed after candidate assembly')
        return previous
    frames, reports = candidate_frames(work,record)
    jobs = copy_jobs(work,output/'completion',record,reports)
    paths, hashes = [], {}
    for slot, tile in enumerate(compression_tiles(record,frames)):
        name = f"completion/{record['id']:05d}/{slot:05d}.png"
        atomic_png(tile,output/name)
        paths.append(name); hashes[name] = digest(output/name)
    resource = dict(id=record['id'],columns=record['columns'],rows=record['rows'],
                    width=record['size'][0],height=record['size'][1],tiles=paths)
    # QA compares original logical poses, independent of compression layout.
    with Image.open(assets/record['source']) as atlas:
        width,height = record['virtual']['frame_width'],record['virtual']['frame_height']
        quality = []
        for index,path in enumerate(frames):
            x,y = index%record['virtual']['columns']*width,index//record['virtual']['columns']*height
            source = atlas.crop((x,y,x+width,y+height)).convert('RGBA')
            with Image.open(path) as candidate:
                quality.append(matte_quality(source,candidate))
    result = dict(record=record,resource=resource,jobs=jobs,quality=quality,restoration_reports=reports,
                  output_sha256=hashes,input_sha256={str(p.relative_to(work)):digest(p) for p in frames},
                  source_mask_reapplied=False,status='visual-review-required',complete=False)
    atomic_json(receipt,result)
    return result
