"""Check the maintained C module boundary, symbol names and function documentation."""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
NATIVE = ROOT / "native"


def main():
    manifest = (NATIVE / "modules.cmake").read_text(encoding="utf-8")
    listed = set(re.findall(r"\$\{CMAKE_CURRENT_SOURCE_DIR\}/([^\s)]+\.c)", manifest))
    modules = sorted([*NATIVE.joinpath("game").rglob("*.c"),
                      *NATIVE.joinpath("runtime").rglob("*.c")])
    expected = {path.relative_to(NATIVE).as_posix() for path in modules}
    expected.add("compat/initial_data.c")
    assert listed == expected, f"Module inventory mismatch: {listed ^ expected}"
    assert not (NATIVE / "recovered").exists(), "Flat recovery output must stay outside native/"
    assert not list(NATIVE.glob("*.c")), "Place implementation in app/, platform/, game/ or runtime/"

    definitions = re.compile(
        r"(?m)^(?:static )?(?:inline )?(?:[A-Za-z_]\w*\s+|\*\s*)+"
        r"([A-Za-z_]\w*)\([^;{}]*\)\s*\{")
    old_names = re.compile(r"\b(?:game_83c[0-9a-f]+|FUN_[0-9a-f]+|param_\d+|"
                           r"[a-zA-Z]+Var\d+|DAT_[0-9a-f]+)\b")
    functions = 0
    sources = [*modules, *NATIVE.joinpath("app").glob("*.c"),
               *NATIVE.joinpath("platform").glob("*.c")]
    for path in sources:
        source = path.read_text(encoding="utf-8-sig")
        assert not old_names.search(source), f"Unreviewed recovery name in {path}"
        if path in modules:
            assert path.with_suffix(".h").exists(), f"Missing module header: {path}"
        for definition in definitions.finditer(source):
            functions += 1
            assert source[:definition.start()].rstrip().endswith("*/"), \
                f"Missing function comment: {path}: {definition[1]}"

    result = {"modules": len(modules), "documented_function_definitions": functions,
              "flat_sources": 0, "unreviewed_identifier_patterns": 0}
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
