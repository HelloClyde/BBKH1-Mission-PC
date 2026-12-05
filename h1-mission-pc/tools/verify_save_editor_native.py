"""Compare Python offsets and all 256 codec bytes against the actual maintained C implementation."""
import argparse
import json
from pathlib import Path
import subprocess
from save_editor.model import FIELDS, PROGRESSION_FIELDS, DECODE, ACTOR_SIZE


def verify(compiler, output):
    """Compile the original C decoder and ActorRecord header in an isolated 32-bit probe."""
    root = Path(__file__).resolve().parents[1]
    source = (root / 'native/game/persistence/savegame.c').read_text(encoding='utf-8')
    start = source.index('uint32_t savegame_decode_bytes(int buffer, uint32_t length)\n{')
    end = source.index('/**', start)
    decoder = source[start:end]
    output.mkdir(parents=True, exist_ok=True)
    statements = ['printf("{\\\"actor_size\\\":%u,\\\"offsets\\\":{", (unsigned)sizeof(ActorRecord));']
    fields = FIELDS + PROGRESSION_FIELDS
    for index, field in enumerate(fields):
        member = {'constitution': 'reserved_20', 'experience_span': 'reserved_44'}.get(field.key, field.key)
        statements.append('printf("' + (',' if index else '') + '\\\"' + field.key + '\\\":%u", (unsigned)offsetof(ActorRecord,' + member + '));')
    statements += ['printf("},\\\"decode\\\":[");', 'for(unsigned i=0;i<256;++i)printf("%s%u",i?",":"",data[i]);', 'puts("]}");']
    text = '#include <stdint.h>\n#include <stdio.h>\n#include "game/character/actor_record.h"\n' + decoder
    text += '\nint main(void){ static uint8_t data[256];for(unsigned i=0;i<256;++i)data[i]=i;savegame_decode_bytes((int)(uintptr_t)data,256);' + '\n'.join(statements) + 'return 0;}\n'
    probe = output / 'save-editor-native.c'; executable = output / 'save-editor-native.exe'
    probe.write_text(text, encoding='utf-8')
    subprocess.run([str(compiler), '-m32', '-std=gnu11', '-O1', '-I' + str(root / 'native'), str(probe), '-o', str(executable)], check=True)
    result = json.loads(subprocess.check_output([str(executable)], encoding='utf-8'))
    assert result['actor_size'] == ACTOR_SIZE
    assert result['decode'] == list(DECODE)
    assert result['offsets'] == {field.key: field.offset for field in fields}
    result['complete'] = True
    (output / 'native-layout-codec.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print('PASS: original C decoder agrees for all 256 values; all editable offsets agree with ActorRecord')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cc', type=Path, required=True); parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args(); verify(args.cc, args.out)
