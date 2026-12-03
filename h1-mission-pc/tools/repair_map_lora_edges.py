"""Export corrected terrain edges from immutable V17B native masters, without AI inference."""
import argparse
from collections import Counter
import hashlib
from io import BytesIO
import json
import os
from pathlib import Path
import time

import cv2
import numpy as np
from PIL import Image

from mission_assets.ground_edges import EDGE_POLICY, KEY_TRANSITION_POLICY, diamond_mask, magenta_chroma, repair_center


def fingerprint(path):
    """Fingerprint only this export's actual dependencies."""
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def write_json(path, value):
    """Publish complete receipts atomically, never overwriting the native masters."""
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_suffix('.new')
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    temporary.replace(path)


def export(repo, source, out):
    """Check every distinct frame once and export only changed PNGs plus a full profile."""
    assert out != source and not out.is_relative_to(source)
    source_profile_path = source / 'profile.json'
    original_profile_sha = fingerprint(source_profile_path)
    original_manifest_sha = fingerprint(repo / 'assets/mission/manifest.json')
    profile = json.loads(source_profile_path.read_text(encoding='utf-8'))
    plan = json.loads((source / 'plan.json').read_text(encoding='utf-8'))
    out.mkdir(parents=True, exist_ok=True)
    write_json(out / 'completion.json', dict(complete=False, policy=EDGE_POLICY, stage='checking-and-exporting'))
    (out / 'tiles').mkdir(exist_ok=True)
    maps = {m['map_id']: m for m in plan['maps']}
    atlases = {}
    for mid, meta in maps.items():
        atlas_path = repo / 'assets/mission' / meta['atlas_file']
        map_path = repo / 'assets/mission' / meta['map_file']
        assert fingerprint(atlas_path) == meta['atlas_sha256']
        assert fingerprint(map_path) == meta['map_sha256']
        with Image.open(atlas_path) as atlas:
            atlases[mid] = atlas.convert('RGBA')
    geometry = diamond_mask()
    distance = cv2.distanceTransform(geometry.astype(np.uint8), cv2.DIST_L2, cv2.DIST_MASK_PRECISE)
    paths, reports = {}, []
    summary = Counter()
    for index, job in enumerate(plan['jobs'], 1):
        key = job['key']
        record = json.loads((source / 'records' / (key + '.json')).read_text(encoding='utf-8'))
        native_bytes = (source / 'native-centers' / (key + '.png')).read_bytes()
        original_bytes = (source / 'tiles' / (key + '.png')).read_bytes()
        context_bytes = (source / 'inputs' / (key + '.png')).read_bytes()
        assert hashlib.sha256(native_bytes).hexdigest() == record['native_sha256']
        assert hashlib.sha256(original_bytes).hexdigest() == record['tile_sha256']
        assert hashlib.sha256(context_bytes).hexdigest() == record['input_sha256']
        native = Image.open(BytesIO(native_bytes)).convert('RGBA')
        original = Image.open(BytesIO(original_bytes)).convert('RGBA')
        context = Image.open(BytesIO(context_bytes)).convert('RGBA').crop((64, 32, 128, 64))
        atlas, slot = atlases[job['map_id']], job['slot']
        x, y = slot % 10 * 64, slot // 10 * 32
        source_tile = atlas.crop((x, y, x + 64, y + 32))
        corrected, report = repair_center(native, source_tile, context)
        before, after = np.array(original), np.array(corrected)
        assert corrected.size == (384, 192) and corrected.mode == 'RGBA'
        assert not after[~geometry].any()
        if not report['key_transition']:
            assert np.array_equal(before[..., 3], after[..., 3]), 'Ordinary ground alpha changed'
            key_margin = cv2.dilate(magenta_chroma(before[..., :3]).astype(np.uint8), np.ones((5, 5), np.uint8)) > 0
            untouched_core = (distance > 14) & ~key_margin
            assert np.array_equal(before[untouched_core], after[untouched_core]), 'Unaffected ground interior changed'
        else:
            assert np.all(after[..., 3] <= before[..., 3]), 'Key correction added foreground'
        changed = bool(np.any(before != after))
        if changed:
            destination = out / 'tiles' / (key + '.png')
            temporary = destination.with_suffix('.new.png')
            corrected.save(temporary)
            temporary.replace(destination)
        else:
            destination = source / 'tiles' / (key + '.png')
        paths[key] = os.path.relpath(destination, out).replace('\\', '/')
        receipt = dict(key=key, **report, changed=changed,
                       native_sha256=record['native_sha256'],
                       original_tile_sha256=record['tile_sha256'],
                       input_sha256=record['input_sha256'],
                       original_tile_pixels_sha256=hashlib.sha256(source_tile.tobytes()).hexdigest(),
                       corrected_sha256=fingerprint(destination),
                       native_neighbor_context=dict(map_id=job['map_id'], x=job['x'], y=job['y']),
                       raw_native_reusable_across_contexts=False,
                       reused_export_requires_policy=EDGE_POLICY,
                       source_references=job['references'])
        write_json(out / 'records' / (key + '.json'), receipt)
        reports.append(receipt)
        summary['checked_unique_frames'] += 1
        summary['changed_frames'] += changed
        summary['repaired_rgb_pixels'] += report['boundary_rgb_repaired']
        summary['key_transition_frames'] += report['key_transition']
        summary['key_spill_pixels'] += report['key_spill_pixels']
        summary['remaining_key_spill'] += report['remaining_key_spill']
        if not report['key_transition']:
            summary['remaining_foreign_hot_edge'] += report['remaining_hot_edge']
        if index % 100 == 0 or index == len(plan['jobs']):
            print(f'Ground edges {index}/{len(plan["jobs"])}: {summary["changed_frames"]} corrected frames', flush=True)
    assert summary['remaining_key_spill'] == 0, 'Unresolved key spill; inspect export receipts'
    assert summary['remaining_foreign_hot_edge'] == 0, 'Unresolved foreign hot edge; inspect export receipts'
    for resource in profile['resources']:
        resource['tiles'] = [paths[Path(frame).stem] if isinstance(frame, str) else frame
                             for frame in resource['tiles']]
    profile['provenance'].update(edge_policy=EDGE_POLICY, native_source='../' + source.name,
                                 source_profile_sha256=original_profile_sha,
                                 method='Qwen LoRA V17B native detail with source-aware boundary RGB repair and fresh-matte key despill',
                                 raw_native_reusable_across_contexts=False)
    write_json(out / 'profile.json', profile)
    plan['edge_export'] = dict(policy=EDGE_POLICY, source='../' + source.name,
                              source_profile_sha256=original_profile_sha)
    write_json(out / 'plan.json', plan)
    # These assertions establish that the export never modified source or accepted game profiles.
    assert fingerprint(source_profile_path) == original_profile_sha
    assert fingerprint(repo / 'assets/mission/manifest.json') == original_manifest_sha
    completion = dict(complete=True, created=time.time(), policy=EDGE_POLICY, stats=dict(summary),
                      key_transition_revision=KEY_TRANSITION_POLICY,
                      map_count=len(maps), source_profile_sha256=original_profile_sha,
                      original_manifest_sha256=original_manifest_sha,
                      partial_terrain_profile=True, game_runtime_installed=False,
                      original_and_native_masters_modified=False,
                      pixel_checks=['opaque-ground alpha unchanged', 'ground interior beyond 14 native pixels unchanged except diagnosed magenta specks',
                                    'fresh key matte only loses coverage', 'geometry and native crop dimensions preserved',
                                    'no detected key spill or unsupported hot boundary remains'],
                      limitation='This fixes foreign RGB/key contamination. Independent model texture/layout or lighting seams can still require art review.')
    write_json(out / 'completion.json', completion)
    (out / 'README.txt').write_text('V17B 地图边缘修复导出\n\n'
        '原生推理图保留在 ../' + source.name + '，本目录只保存修改过的 PNG。完整地表 profile 引用本目录覆盖图及未改动母版。\n'
        '窄边颜色从模型内部有效像素重建；普通地面 Alpha 保持逐字节一致，内部仅修复确诊的洋红斑点。'
        '近洋红透明过渡仅用新 RGB 和新透明度去串色、清理悬空细边，没有放大套用旧 Alpha。\n'
        '这是既有 LoRA 结果的确定性后处理，没有重新推理或更换 LoRA。仍需复核纹理／明暗层面的独立生成接缝。\n', encoding='utf-8-sig')
    print(json.dumps(completion, ensure_ascii=False), flush=True)
    return completion


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path(__file__).resolve().parents[2])
    parser.add_argument('--source', type=Path)
    parser.add_argument('--out', type=Path)
    args = parser.parse_args()
    repo = args.repo.resolve()
    source = (args.source or repo / 'assets/mission-map-lora-v17b').resolve()
    out = (args.out or repo / 'assets/mission-map-lora-v17b-edgefix').resolve()
    export(repo, source, out)


if __name__ == '__main__':
    main()
