"""Choose Tile for the complete reviewed tree family and SeedVR for other new RGB jobs."""
import json
from pathlib import Path


def load_policy(path=None):
    """Load the explicit reviewed resource inventory rather than guessing trees from size alone."""
    path=Path(path) if path else Path(__file__).resolve().parents[3]/'workflows/mission-restoration-policy.json'
    policy=json.loads(path.read_text(encoding='utf-8'))
    if policy.get('version')!=1 or policy.get('default_rgb_engine')!='seedvr':raise ValueError('Unknown restoration policy')
    return policy


def rgb_engine(resource_id,policy=None):
    """Keep non-tree restoration on SeedVR, including UI with its original baked lettering."""
    policy=policy or load_policy()
    return policy['tree_rgb_engine'] if str(resource_id) in policy['trees'] else policy['default_rgb_engine']
