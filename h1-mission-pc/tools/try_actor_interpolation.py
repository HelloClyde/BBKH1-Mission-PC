"""Trial official RIFE Lite on accepted RGBA poses without replacing original or accepted assets."""
import argparse
import asyncio
import hashlib
import io
import json
from pathlib import Path
import shutil
import time
import uuid

import aiohttp
from PIL import Image
import requests

from mission_assets.actor_sequences import actor_layouts
from mission_assets.comfy_batch import atomic_json


def digest(path):
    """Hash only selected source poses and small workflow inputs."""
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def action_poses(layout, action):
    """Use actual C phase boundaries, never interpolate across walk/attack/death or directions."""
    if layout['columns'] == 21:
        return list(range(3, 11)) if action == 'walk' else list(range(11, 17))
    if layout['columns'] == 8:
        return list(range(4)) if action == 'walk' else [4, 5, 6]
    raise ValueError('Only confirmed hero21 and enemy8 action families are supported by this trial')


async def execute_graph(server, graph, record):
    """Record submitted prompt immediately and resume its handle instead of blindly resubmitting."""
    state = json.loads(record.read_text()) if record.exists() else {}
    graph_hash = hashlib.sha256(json.dumps(graph, sort_keys=True).encode()).hexdigest()
    if state and state['graph_sha256'] != graph_hash:
        raise ValueError('Existing job graph differs: use a new candidate directory')
    client = state.get('client_id', 'h1-rife-' + uuid.uuid4().hex)
    prompt_id = state.get('prompt_id')
    timeout = aiohttp.ClientTimeout(total=1200)
    async with aiohttp.ClientSession(timeout=timeout) as session:
        if prompt_id:
            async with session.get(server + '/history/' + prompt_id) as response:
                history = (await response.json()).get(prompt_id)
            if history:
                if history.get('status', {}).get('status_str') == 'error':
                    raise RuntimeError('Stored Comfy prompt failed: ' + prompt_id)
                return prompt_id, history
            async with session.get(server + '/queue') as response:
                queue = await response.json()
            if prompt_id not in {entry[1] for values in queue.values() for entry in values}:
                raise RuntimeError('Prompt outcome unknown; inspect recorded handle: ' + prompt_id)
        websocket = server.replace('http://', 'ws://').replace('https://', 'wss://')
        async with session.ws_connect(websocket + '/ws?clientId=' + client, heartbeat=30) as socket:
            if not prompt_id:
                async with session.post(server + '/prompt', json={'prompt': graph, 'client_id': client}) as response:
                    submitted = await response.json()
                    if response.status != 200:
                        raise RuntimeError('Comfy rejected graph: ' + json.dumps(submitted))
                prompt_id = submitted['prompt_id']
                atomic_json(record, dict(prompt_id=prompt_id, client_id=client, graph_sha256=graph_hash, status='submitted'))
                print('Submitted ' + str(record.parent.name) + ': ' + prompt_id, flush=True)
            async for message in socket:
                if message.type != aiohttp.WSMsgType.TEXT:
                    continue
                event = json.loads(message.data);data = event.get('data', {})
                if data.get('prompt_id') != prompt_id:
                    continue
                if event['type'] in ('execution_error', 'execution_interrupted'):
                    atomic_json(record, dict(prompt_id=prompt_id, client_id=client, graph_sha256=graph_hash, status='failed', error=data))
                    raise RuntimeError('Comfy execution failed: ' + json.dumps(data))
                if event['type'] == 'execution_success' or (event['type'] == 'executing' and data.get('node') is None):
                    break
            else:
                raise RuntimeError('Socket closed; inspect existing prompt ' + prompt_id)
        for attempt in range(10):
            async with session.get(server + '/history/' + prompt_id) as response:
                history = (await response.json()).get(prompt_id)
            if history:
                atomic_json(record, dict(prompt_id=prompt_id, client_id=client, graph_sha256=graph_hash, status='complete'))
                return prompt_id, history
            await asyncio.sleep(0.2)
    raise RuntimeError('Prompt completed but history not committed: ' + prompt_id)


def run_trial(args, layout, resource, direction, action, multiplier):
    """Prepare lossless APNG, run the exact official native node plus same-flow alpha adapter."""
    name = f'{layout["image_id"]:05d}-d{direction}-{action}-x{multiplier}'
    output = args.out / name;output.mkdir(parents=True, exist_ok=True)
    poses = action_poses(layout, action)
    root = args.profile.parent
    sources = [root / resource['tiles'][direction * layout['columns'] + pose] for pose in poses]
    input_hashes = [digest(path) for path in sources]
    result_path = output / 'result.json'
    if result_path.exists():
        result = json.loads(result_path.read_text())
        if result['model'] != args.model or result['multiplier'] != multiplier or result['source_poses'] != poses:
            raise ValueError('Existing candidate uses a different model or phase mapping: use a fresh output directory')
        if result['source_sha256'] != input_hashes:
            raise ValueError('Accepted input changed: use a fresh candidate directory')
        if not all(digest(output / frame['file']) == frame['sha256'] for frame in result['frames']):
            raise ValueError('Existing candidate frame changed')
        print('REUSE ' + name, flush=True)
        return result
    images = [Image.open(path).convert('RGBA') for path in sources]
    if len({image.size for image in images}) != 1:
        raise ValueError('Sequence poses must share the original anchor canvas')
    buffer = io.BytesIO()
    images[0].save(buffer, format='PNG', save_all=True, append_images=images[1:],
                   duration=80, loop=0, disposal=0, blend=0, compress_level=2)
    with Image.open(io.BytesIO(buffer.getvalue())) as encoded:
        if encoded.n_frames != len(images):
            raise ValueError('APNG merged an original pose; do not lose phase identity')
    uploaded = requests.post(args.server + '/upload/image', files={'image': (name + '.png', buffer.getvalue(), 'image/png')},
        data={'subfolder': 'mission_interpolation', 'type': 'input', 'overwrite': 'true'}, timeout=60)
    uploaded.raise_for_status();file = uploaded.json()
    graph = {
        '1': {'class_type': 'FrameInterpolationModelLoader', 'inputs': {'model_name': args.model}},
        '2': {'class_type': 'LoadImage', 'inputs': {'image': file['subfolder'] + '/' + file['name']},
              '_meta': {'title': 'RGBA batch SHA256 ' + hashlib.sha256(buffer.getvalue()).hexdigest()}},
        '3': {'class_type': 'MissionRIFEAlpha', 'inputs': {'interp_model': ['1', 0], 'images': ['2', 0],
              'masks': ['2', 1], 'multiplier': multiplier, 'loop': action == 'walk'}},
        '4': {'class_type': 'SaveImage', 'inputs': {'images': ['3', 0], 'filename_prefix': 'mission_interpolation/' + name}},
        '5': {'class_type': 'SaveImage', 'inputs': {'images': ['3', 1], 'filename_prefix': 'mission_interpolation/' + name + '-official-rgb'}},
    }
    atomic_json(output / 'workflow.api.json', graph)
    started = time.monotonic()
    prompt_id, history = asyncio.run(execute_graph(args.server, graph, output / 'job.json'))
    saved = history['outputs']['4']['images']
    expected = len(images) * multiplier if action == 'walk' else (len(images) - 1) * multiplier + 1
    if len(saved) != expected:
        raise ValueError(f'{name}: expected {expected} frames,got {len(saved)}')
    (output / 'rgba').mkdir(exist_ok=True)
    frames = []
    for index, info in enumerate(saved):
        response = requests.get(args.server + '/view', params=info, timeout=60);response.raise_for_status()
        path = output / 'rgba' / f'{index:04d}.png';path.write_bytes(response.content)
        if index % multiplier == 0:
            shutil.copy2(sources[index // multiplier], path)
        with Image.open(path) as image:
            if image.size != images[0].size or image.mode != 'RGBA':
                raise ValueError('Candidate lost original canvas geometry or alpha')
        frames.append(dict(file=path.relative_to(output).as_posix(), sha256=digest(path),
                           original_pose=poses[index // multiplier] if index % multiplier == 0 else None))
    result = dict(resource=layout['image_id'], direction=direction, action=action, multiplier=multiplier,
        source_poses=poses, source_sha256=input_hashes, source_files=[p.relative_to(root).as_posix() for p in sources],
        size=list(images[0].size), original_anchor=layout['anchor'], loop=action == 'walk',
        frames=frames, prompt_id=prompt_id, seconds=time.monotonic() - started,
        model=args.model, keyframes_byte_exact=True, alpha_method='Same official RIFE flow+occlusion mix on premultiplied RGBA',
        original_assets_changed=False, preview_source_frame_ms=80, preview_cycle_duration_preserved=True,
        status='review-candidate-not-installed')
    atomic_json(result_path, result)
    print(f'PASS {name}: {len(images)} -> {expected} frames,RGBA,keyframes byte-exact,{result["seconds"]:.2f}s', flush=True)
    return result


def main():
    """Trial confirmed action families only; keep every candidate separate from accepted masters."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', type=Path, default=repo / 'assets/mission')
    parser.add_argument('--profile', type=Path, default=repo / 'assets/mission-hd-scene/profile.json')
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--server', default='http://127.0.0.1:8196')
    parser.add_argument('--model', default='rife_v4.25_lite.safetensors')
    parser.add_argument('--resources', type=int, nargs='+', default=[3001,3100,3311,3316])
    parser.add_argument('--directions', type=int, nargs='+', default=[6])
    parser.add_argument('--actions', nargs='+', choices=['walk','attack'], default=['walk','attack'])
    parser.add_argument('--multipliers', type=int, nargs='+', choices=[2,4], default=[2,4])
    args = parser.parse_args();args.server = args.server.rstrip('/')
    if args.out.resolve().is_relative_to(args.assets.resolve()) or args.out.resolve().is_relative_to(args.profile.parent.resolve()):
        parser.error('Keep review candidates outside original and accepted assets')
    args.out.mkdir(parents=True, exist_ok=True)
    layouts = {v['image_id']: v for v in actor_layouts(args.assets)}
    profile = json.loads(args.profile.read_text());resources = {v['id']: v for v in profile['resources']}
    results = []
    for resource in args.resources:
        layout = layouts[resource]
        for direction in args.directions:
            if not 0 <= direction < layout['rows']:parser.error('Direction outside original atlas')
            for action in args.actions:
                for multiplier in args.multipliers:
                    results.append(run_trial(args,layout,resources[resource],direction,action,multiplier))
                    atomic_json(args.out / 'trials.json', dict(format='h1-rife-animation-trials', results=results))


if __name__ == '__main__':
    main()
