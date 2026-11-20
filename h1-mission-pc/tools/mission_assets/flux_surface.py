"""Recorded FLUX.2 Klein spatial refinement for layout-preserving game surfaces."""
import hashlib
import io
import json
from pathlib import Path
import time

from PIL import Image
import requests

from .comfy_batch import atomic_json


def surface_workflow(reference, size, prompt, prefix, denoise=0.5, initialize=False):
    """Refine real overlapping spatial tiles from source latents, with a fixed seed."""
    if not 0 < denoise <= 1:
        raise ValueError('Denoise must be in (0,1]')
    graph = {
        '1': {'class_type': 'UNETLoader', 'inputs': {'unet_name': 'flux-2-klein-9b-fp8.safetensors', 'weight_dtype': 'default'}},
        '2': {'class_type': 'LoadImage', 'inputs': {'image': reference}},
        '3': {'class_type': 'CLIPLoader', 'inputs': {'clip_name': 'qwen_3_8b_fp8mixed.safetensors', 'type': 'flux2', 'device': 'default'}},
        '4': {'class_type': 'VAELoader', 'inputs': {'vae_name': 'flux2-vae.safetensors'}},
        '6': {'class_type': 'CLIPTextEncode', 'inputs': {'clip': ['3', 0], 'text': prompt}},
        '7': {'class_type': 'ImageScale', 'inputs': {'image': ['2', 0], 'upscale_method': 'lanczos', 'width': size[0], 'height': size[1], 'crop': 'disabled'}},
        '8': {'class_type': 'SplitImageToTileList', 'inputs': {'image': ['7', 0], 'tile_width': 1024, 'tile_height': 1024, 'overlap': 128}},
        '9': {'class_type': 'VAEEncode', 'inputs': {'pixels': ['8', 0], 'vae': ['4', 0]}},
        '10': {'class_type': 'ReferenceLatent', 'inputs': {'conditioning': ['6', 0], 'latent': ['9', 0]}},
        '11': {'class_type': 'BasicGuider', 'inputs': {'model': ['1', 0], 'conditioning': ['10', 0]}},
        '12': {'class_type': 'RandomNoise', 'inputs': {'noise_seed': 42}},
        '13': {'class_type': 'KSamplerSelect', 'inputs': {'sampler_name': 'euler'}},
        '14': {'class_type': 'Flux2Scheduler', 'inputs': {'steps': 8, 'width': 1024, 'height': 1024}},
        '15': {'class_type': 'SplitSigmasDenoise', 'inputs': {'sigmas': ['14', 0], 'denoise': denoise}},
        '16': {'class_type': 'SamplerCustomAdvanced', 'inputs': {'noise': ['12', 0], 'guider': ['11', 0], 'sampler': ['13', 0], 'sigmas': ['15', 1], 'latent_image': ['9', 0]}},
        '17': {'class_type': 'VAEDecode', 'inputs': {'samples': ['16', 0], 'vae': ['4', 0]}},
        '18': {'class_type': 'ImageMergeTileList', 'inputs': {'image_list': ['17', 0], 'final_width': size[0], 'final_height': size[1], 'overlap': 128}},
        '5': {'class_type': 'SaveImage', 'inputs': {'images': ['18', 0], 'filename_prefix': prefix}},
    }
    if initialize:
        graph['30'] = {'class_type': 'UpscaleModelLoader', 'inputs': {'model_name': 'RealESRGAN_x4plus.safetensors'}}
        graph['31'] = {'class_type': 'ImageUpscaleWithModel', 'inputs': {'upscale_model': ['30', 0], 'image': ['2', 0]}}
        graph['7']['inputs']['image'] = ['31', 0]
    if denoise == 1:
        graph['14']['inputs']['steps'] = 4
    return graph


def run_surface(image, prompt, folder, comfy_input, denoise=0.5, url='http://127.0.0.1:8188', size=None, initialize=False,
                initializer_only=False, allow_owned_queue=False):
    """Persist a job before polling; resume the same ID and verify cached PNG bytes."""
    folder, comfy_input = Path(folder), Path(comfy_input)
    folder.mkdir(parents=True, exist_ok=True)
    image = image.convert('RGB')
    encoded = io.BytesIO()
    image.save(encoded, format='PNG')
    payload = encoded.getvalue()
    digest = hashlib.sha256(payload).hexdigest()
    reference = f'h1_mission_surface/{digest}.png'
    path = comfy_input / reference
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists():
        path.write_bytes(payload)
    (folder / 'input.png').write_bytes(payload)
    graph = surface_workflow(reference, size or image.size, prompt, 'h1_mission_surface/' + folder.name, denoise, initialize)
    if initializer_only:
        if not initialize:
            raise ValueError('Initializer export requires the CNN initializer')
        graph = {key: graph[key] for key in ('2','30','31','7','5')}
        graph['5']['inputs']['images'] = ['7',0]
    record_path, output_path = folder / 'job.json', folder / 'rgb.png'
    session = requests.Session()
    if record_path.exists():
        record = json.loads(record_path.read_text(encoding='utf-8'))
        if record['workflow'] != graph:
            raise ValueError('Workflow changed: use a different review directory')
        if record.get('status') == 'complete' and output_path.exists():
            payload = output_path.read_bytes()
            if hashlib.sha256(payload).hexdigest() != record['output_sha256']:
                raise ValueError('Recorded output changed')
            return Image.open(io.BytesIO(payload)).convert('RGB'), record
    else:
        while True:
            response = session.get(url + '/queue', timeout=30)
            response.raise_for_status()
            queue = response.json()
            busy=queue.get('queue_running',[])+queue.get('queue_pending',[])
            own=busy and all(item[3].get('client_id','').startswith('h1-surface-') for item in busy)
            if not busy or (allow_owned_queue and own):
                break
            time.sleep(30)
        response = session.post(url + '/prompt', json={'prompt': graph, 'client_id': 'h1-surface-' + folder.name}, timeout=45)
        if response.status_code != 200:
            raise RuntimeError(response.text)
        record = dict(prompt_id=response.json()['prompt_id'], workflow=graph, submitted=time.time(), status='submitted', input_sha256=digest)
        atomic_json(record_path, record)
        print('Submitted ' + record['prompt_id'], flush=True)
    while True:
        response = session.get(url + '/history/' + record['prompt_id'], timeout=45)
        response.raise_for_status()
        history = response.json().get(record['prompt_id'])
        if history:
            if not history.get('status', {}).get('completed'):
                atomic_json(record_path, dict(record, status='failed', server_status=history.get('status')))
                raise RuntimeError('Surface job failed: ' + record['prompt_id'])
            break
        if time.time() - record['submitted'] > 3600:
            raise TimeoutError('Resume this recorded job; do not resubmit')
        time.sleep(2)
    files = history['outputs']['5']['images']
    if len(files) != 1:
        raise ValueError('A spatial merge must return exactly one PNG')
    response = session.get(url + '/view', params=files[0], timeout=120)
    response.raise_for_status()
    payload = response.content
    output_path.write_bytes(payload)
    record.update(status='complete', seconds=round(time.time() - record['submitted'], 3), output_sha256=hashlib.sha256(payload).hexdigest())
    atomic_json(record_path, record)
    print('Complete ' + record['prompt_id'], flush=True)
    return Image.open(io.BytesIO(payload)).convert('RGB'), record
