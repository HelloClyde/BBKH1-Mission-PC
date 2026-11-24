"""Unpack, edit, repack and verify H1 Mission's complete resource archive."""
import argparse
import json
from pathlib import Path
import sys
import wave
import zlib


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    extract = commands.add_parser("unpack", help="Export PNG/WAV, raw records, fonts and manifest")
    extract.add_argument("--data", type=Path, required=True)
    extract.add_argument("--out", type=Path, required=True)
    build = commands.add_parser("pack", help="Build runtime DataLib files from editable assets")
    build.add_argument("--assets", type=Path, required=True)
    build.add_argument("--out", type=Path, required=True)
    build.add_argument("--profile", type=Path, help="Completed ComfyUI/native-resolution per-frame profile")
    build.add_argument("--compressed", action="store_true", help="Store HD atlases in seekable lossless runtime blocks")
    build.add_argument("--resize-images", action="store_true",
                       help="Explicitly downsample edited HD masters to original logical sizes")
    check = commands.add_parser("verify", help="Verify an unmodified byte-identical rebuild")
    check.add_argument("--assets", type=Path, required=True)
    check.add_argument("--data", type=Path, required=True)
    edit = commands.add_parser("edit-frame", help="Create an independent editable PNG for one generated resource/frame")
    edit.add_argument("--profile", type=Path, required=True)
    edit.add_argument("--assets", type=Path,
                      default=Path(__file__).resolve().parents[2] / "assets/mission")
    edit.add_argument("--id", type=int, required=True, dest="resource_id")
    edit.add_argument("--frame", type=int, required=True)
    args = parser.parse_args()
    try:
        from mission_assets import archive
        if args.command == "unpack":
            report = archive.unpack(args.data, args.out)
        elif args.command == "pack":
            report = archive.pack(args.assets, args.out, args.resize_images, args.profile, compressed=args.compressed)
        elif args.command == "verify":
            report = archive.verify(args.assets, args.data)
        else:
            from mission_assets.textures import edit_profile_frame
            report = {"editable_png": str(edit_profile_frame(args.profile, args.resource_id, args.frame,
                                                            assets=args.assets))}
        print(json.dumps(report, ensure_ascii=False, indent=2))
    except (ValueError, OSError, ImportError, wave.Error, zlib.error) as error:
        parser.exit(1, f"Asset error: {error}\n")


if __name__ == "__main__":
    main()
