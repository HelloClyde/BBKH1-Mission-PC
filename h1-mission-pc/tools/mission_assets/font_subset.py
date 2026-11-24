"""Keep all characters the GBK runtime can address, without altering their outlines or metrics."""
from pathlib import Path
import struct
import tempfile
from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.pens.recordingPen import DecomposingRecordingPen


def subset_runtime_font(folder):
    """Atomically trim unreachable glyphs from the product font; verify every retained glyph's geometry."""
    folder = Path(folder)
    source = folder/'NotoSansCJKsc-Regular.otf'
    mapping = (folder/'gbk-unicode.bin').read_bytes()
    if mapping[:8] != b'H1GM\x01\0\0\0' or len(mapping) != 8+23940*2:
        raise ValueError('Unknown runtime GBK mapping')
    codepoints = set(struct.unpack('<23940H', mapping[8:])) | set(range(128))
    original = TTFont(source, recalcTimestamp=False)
    product = TTFont(source, recalcTimestamp=False)
    raw_bytes = source.stat().st_size
    with tempfile.NamedTemporaryFile(dir=folder, suffix='.otf.tmp', delete=False) as stream:
        temporary = Path(stream.name)
    try:
        options = subset.Options()
        options.notdef_outline = True
        options.hinting = True
        options.layout_features = ['*']
        selection = subset.Subsetter(options=options)
        selection.populate(unicodes=codepoints)
        selection.subset(product)
        product.save(temporary)
        product.close()
        product = TTFont(temporary, recalcTimestamp=False)
        before, after = original.getBestCmap(), product.getBestCmap()
        glyphs_before, glyphs_after = original.getGlyphSet(), product.getGlyphSet()
        names = {'.notdef'}
        for point in codepoints:
            if before.get(point) != after.get(point):
                raise ValueError('Font subset changed GBK character mapping')
            if point in before:
                names.add(before[point])
        for name in names:
            if original['hmtx'][name] != product['hmtx'][name]:
                raise ValueError('Font subset changed glyph advance')
            a, b = DecomposingRecordingPen(glyphs_before), DecomposingRecordingPen(glyphs_after)
            glyphs_before[name].draw(a)
            glyphs_after[name].draw(b)
            if a.value != b.value:
                raise ValueError('Font subset changed glyph outline: '+name)
        for field in ('ascent', 'descent', 'lineGap'):
            if getattr(original['hhea'],field) != getattr(product['hhea'],field):
                raise ValueError('Font subset changed line metrics')
        product.close()
        original.close()
        if temporary.stat().st_size >= raw_bytes:
            temporary.unlink()
        else:
            temporary.replace(source)
        return dict(codepoints=len(codepoints), verified_outlines=len(names), raw_bytes=raw_bytes,
                    stored_bytes=source.stat().st_size, all_gbk_preserved=True, metrics_exact=True)
    finally:
        original.close()
        product.close()
        temporary.unlink(missing_ok=True)
