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
    build.add_argument("--resize-images", action="store_true",
                       help="Explicitly downsample edited HD masters to original logical sizes")
    check = commands.add_parser("verify", help="Verify an unmodified byte-identical rebuild")
    check.add_argument("--assets", type=Path, required=True)
    check.add_argument("--data", type=Path, required=True)
    args = parser.parse_args()
    try:
        from mission_assets import archive
        if args.command == "unpack":
            report = archive.unpack(args.data, args.out)
        elif args.command == "pack":
            report = archive.pack(args.assets, args.out, args.resize_images)
        else:
            report = archive.verify(args.assets, args.data)
        print(json.dumps(report, ensure_ascii=False, indent=2))
    except (ValueError, OSError, ImportError, wave.Error, zlib.error) as error:
        parser.exit(1, f"Asset error: {error}\n")


if __name__ == "__main__":
    main()
