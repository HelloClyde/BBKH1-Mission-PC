"""Match a restored RGBA green tree to its original palette without changing its alpha."""

import argparse
from pathlib import Path
from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.tree_palette import match_tree_colors


def main():
    """Keep both input masters intact and write a separate editable PNG plus colour report."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--input", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--report", type=Path, required=True)
    args = parser.parse_args()
    inputs = {args.reference.resolve(), args.input.resolve()}
    if args.out.resolve() in inputs or args.report.resolve() in inputs or args.out.resolve() == args.report.resolve():
        parser.error("Write separate PNG/report outputs so the input masters remain intact")
    with Image.open(args.reference) as reference, Image.open(args.input) as target:
        image, report = match_tree_colors(reference, target)
    atomic_png(image, args.out)
    atomic_json(args.report, report)
    print(f"Matched {image.width}x{image.height} RGBA; alpha unchanged")


if __name__ == "__main__":
    main()
