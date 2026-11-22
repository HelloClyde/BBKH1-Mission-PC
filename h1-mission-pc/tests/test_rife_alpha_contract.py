"""Failure-path contracts for the optional ComfyUI RGBA adapter; no GPU inference is mocked as success."""
import importlib.util
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

try:
    import comfy.cli_args
    comfy.cli_args.args.cpu = True
    import torch
    from comfy_api.latest import io
    from comfy_extras.frame_interpolation_models.ifnet import IFNet
    from comfy_extras.nodes_frame_interpolation import FrameInterpolate
except ImportError:
    HAS_COMFY = False
else:
    HAS_COMFY = True
    plugin = Path(__file__).resolve().parents[1] / 'tools/comfy_nodes/mission_rife_rgba/__init__.py'
    spec = importlib.util.spec_from_file_location('mission_rife_alpha_test', plugin)
    adapter = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(adapter)


@unittest.skipUnless(HAS_COMFY, 'Optional adapter contracts require the ComfyUI environment and native RIFE nodes')
class AlphaContracts(unittest.TestCase):
    """A failed or incompatible native invocation must not leave modified cached model methods."""

    def setUp(self):
        self.model = IFNet(head_ch=4, channels=(8,8,8,8,8))
        self.patcher = type('Patcher', (), {'model': self.model})()
        self.images = torch.zeros(2,16,16,3)
        self.masks = torch.zeros(2,16,16)

    def assert_restored(self, before):
        self.assertEqual(self.model.warp.__func__, before.__func__)
        self.assertIs(self.model.warp.__self__, before.__self__)
        self.assertEqual(len(self.model.blocks[-1]._forward_hooks), 0)

    def test_native_failure_restores_shared_model(self):
        before = self.model.warp
        with patch.object(FrameInterpolate, 'execute', side_effect=RuntimeError('native failure')):
            with self.assertRaisesRegex(RuntimeError, 'native failure'):
                adapter.MissionRIFEAlpha.execute(self.patcher,self.images,self.masks,2,False)
        self.assert_restored(before)

    def test_missing_flow_is_rejected_and_restored(self):
        before = self.model.warp
        with patch.object(FrameInterpolate, 'execute', return_value=io.NodeOutput(torch.zeros(3,16,16,3))):
            with self.assertRaisesRegex(RuntimeError, 'flow count differs'):
                adapter.MissionRIFEAlpha.execute(self.patcher,self.images,self.masks,2,False)
        self.assert_restored(before)


if __name__ == '__main__':
    unittest.main()
