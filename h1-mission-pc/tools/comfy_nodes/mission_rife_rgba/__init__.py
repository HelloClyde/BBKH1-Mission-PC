"""Carry RGBA through the same official ComfyUI RIFE flow; no segmentation or resized masks."""
import json

import torch
from typing_extensions import override

from comfy_api.latest import ComfyExtension, io
from comfy.ldm.common_dit import pad_to_patch_size
from comfy_extras.nodes_frame_interpolation import FrameInterpolate, FrameInterpolationModel
from comfy_extras.frame_interpolation_models.ifnet import IFNet


class MissionRIFEAlpha(io.ComfyNode):
    """Use the official RGB inference unchanged and transport premultiplied RGBA with its flow."""

    @classmethod
    def define_schema(cls):
        return io.Schema(
            node_id="MissionRIFEAlpha",
            display_name="Mission RIFE · same-flow RGBA",
            category="video/frame interpolation",
            inputs=[FrameInterpolationModel.Input("interp_model"), io.Image.Input("images"),
                    io.Mask.Input("masks"), io.Int.Input("multiplier", default=2, min=2, max=4),
                    io.Boolean.Input("loop", default=False)],
            outputs=[io.Image.Output(display_name="RGBA"), io.Image.Output(display_name="official RGB")],
        )

    @classmethod
    def execute(cls, interp_model, images, masks, multiplier, loop):
        """Hook only final flow/mask; restore the model before returning or propagating errors."""
        model = interp_model.model
        if not isinstance(model, IFNet):
            raise ValueError("Same-flow RGBA requires the official RIFE model (FILM is RGB-only here)")
        if len(images) < 2 or images.shape[1:3] != masks.shape[1:3] or len(images) != len(masks):
            raise ValueError("Supply at least two RGB images and their full-size Comfy transparency masks")
        images = images[..., :3].float()
        alpha = (1.0 - masks.float()).clamp(0, 1).unsqueeze(-1)
        if loop:
            images = torch.cat((images, images[:1]))
            alpha = torch.cat((alpha, alpha[:1]))
        composite = images * alpha + 0.5 * (1.0 - alpha)
        captured = []
        pending = {}
        original_warp = model.warp

        def final_block(module, arguments, output):
            pending.clear()
            pending.update(mask=output[1].detach(), remaining=2)

        def capture_warp(image, flow):
            result = original_warp(image, flow)
            if pending.get("remaining") == 2:
                pending["flow0"] = flow.detach().clone()
                pending["remaining"] = 1
            elif pending.get("remaining") == 1:
                captured.append((pending["flow0"], flow.detach().clone(), pending["mask"].sigmoid()))
                pending.clear()
            return result

        handle = model.blocks[-1].register_forward_hook(final_block)
        model.warp = capture_warp
        try:
            with torch.inference_mode():
                official = FrameInterpolate.execute(interp_model, composite, multiplier)[0]
        finally:
            model.warp = original_warp
            handle.remove()
        count, height, width = images.shape[:3]
        expected = (count - 1) * (multiplier - 1)
        if sum(flow0.shape[0] for flow0, _, _ in captured) != expected:
            raise RuntimeError("RIFE flow count differs from official output; refuse mismatched alpha")
        rgba = torch.empty((official.shape[0], height, width, 4), dtype=torch.float32, device="cpu")
        source_rgba = torch.cat((images, alpha), -1).cpu()
        rgba[::multiplier] = source_rgba
        pair = offset = inserted = 0
        maximum_error = total_error = 0.0
        comparisons = 0
        with torch.inference_mode():
            for flow0, flow1, mix in captured:
                batch = flow0.shape[0]
                if offset + batch > multiplier - 1:
                    raise RuntimeError("Interpolation batch crosses an original frame boundary")
                device, dtype = flow0.device, flow0.dtype
                payloads = []
                for index in (pair, pair + 1):
                    payload = torch.cat((images[index] * alpha[index], alpha[index]), -1)
                    payload = payload.unsqueeze(0).movedim(-1, 1).to(device=device, dtype=dtype)
                    payloads.append(pad_to_patch_size(payload, (model.pad_align, model.pad_align), "reflect"))
                warped0 = original_warp(payloads[0].expand(batch, -1, -1, -1), flow0)
                warped1 = original_warp(payloads[1].expand(batch, -1, -1, -1), flow1)
                transported = torch.lerp(warped1, warped0, mix).float()[:, :, :height, :width]
                matte = transported[:, 3:4].clamp(0, 1)
                foreground = torch.where(matte > 1e-6, transported[:, :3] / matte.clamp_min(1e-6), 0).clamp(0, 1)
                output = torch.cat((foreground, matte), 1).movedim(1, -1).cpu()
                start = pair * multiplier + 1 + offset
                rgba[start:start + batch] = output
                reconstructed = (foreground * matte + 0.5 * (1 - matte)).movedim(1, -1).cpu()
                difference = (reconstructed - official[start:start + batch].float().cpu()).abs()
                maximum_error = max(maximum_error, difference.max().item())
                total_error += difference.mean().item()
                comparisons += 1
                inserted += batch
                offset += batch
                if offset == multiplier - 1:
                    pair += 1
                    offset = 0
        if pair != count - 1 or offset:
            raise RuntimeError("RGBA transport did not consume each original frame interval")
        if maximum_error > 0.02 or total_error / max(comparisons, 1) > 0.003:
            raise RuntimeError(f"RGBA transport is inconsistent with official RGB: max={maximum_error}")
        if loop:
            rgba, official = rgba[:-1], official[:-1]
        print("MISSION_RIFE_RGBA " + json.dumps(dict(source_frames=count - int(loop),
            output_frames=len(rgba), multiplier=multiplier, loop=loop, inserted=inserted,
            official_rgb_recomposition_max_error=maximum_error,
            official_rgb_recomposition_mean_error=total_error / max(comparisons, 1),
            alpha_method="Same final bidirectional RIFE flow and occlusion mix;premultiplied RGBA")))
        return io.NodeOutput(rgba, official)


class MissionRIFEExtension(ComfyExtension):
    """Register an optional adapter; the official ComfyUI model and node are unchanged."""
    @override
    async def get_node_list(self):
        return [MissionRIFEAlpha]


async def comfy_entrypoint():
    """ComfyUI extension entry point."""
    return MissionRIFEExtension()
