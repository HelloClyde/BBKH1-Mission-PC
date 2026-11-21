"""Keep portrait RGB sharp with one SeedVR foreground and a fresh semantic matte."""

import hashlib
import json
from pathlib import Path

from PIL import Image

from .comfy_batch import atomic_json
from .omission_mattes import placement_with_external_context,rectangular_guard,matte_quality
from .omission_stills import opaque_frame
from .seedvr import neutral_rgb
from .temporal import inferred_cutout,place_cutout


def restore_portrait(source,target,cache,client):
    """Avoid averaging independent face details from black/white model restorations."""
    logical,physical=placement_with_external_context([source],target,16)
    size=physical[2]-physical[0],physical[3]-physical[1]
    model_input=neutral_rgb(source.crop(logical)).convert('RGBA')
    restored,seed=opaque_frame(model_input,size,Path(cache)/'portrait-rgb',client)
    rgb=restored.convert('RGB')
    folder=Path(cache)/'portrait-mask'/seed['cache_key'];folder.mkdir(parents=True,exist_ok=True)
    raw,job_path=folder/'mask.png',folder/'birefnet-job.json'
    if not raw.exists():
        outputs,mask=client.run('birefnet',[rgb],size,job_path)
        raw.write_bytes(outputs[0])
    else:
        mask=json.loads(job_path.read_text())
        if hashlib.sha256(raw.read_bytes()).hexdigest()!=mask['output_sha256'][0]:
            raise ValueError('Portrait matte cache changed')
    with Image.open(raw) as image:alpha=image.getchannel('A')
    candidate=rectangular_guard(place_cutout(inferred_cutout(rgb,alpha),target,physical),source)
    return candidate,dict(method='Single SeedVR neutral RGB + new BiRefNet portrait alpha',model=True,
        seed_rgb=seed,mask=dict(job=str(job_path),prompt_id=mask['prompt_id']),
        geometry=dict(logical=logical,physical=physical,target=target),quality=matte_quality(source,candidate),
        source_mask_reapplied=False,external_padding_logical=16,foreground_rgb_averaged=False)
