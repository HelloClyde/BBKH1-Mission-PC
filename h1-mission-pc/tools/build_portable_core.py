"""Lower the recovered four-byte data ABI to C for native 64-bit SDL hosts at build time."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess

PROGRAM = Path(__file__).resolve().parents[1]
NATIVE = PROGRAM / 'native'
HOST_HEADERS = ['runtime', 'bitmap', 'map_view', 'map_view_skin', 'textures',
                'terrain', 'gpu_scene', 'minimap', 'actor_animation', 'settings_skin', 'weather']
MATH_EXPORTS = ['soft_f32_' + name for name in ['add', 'subtract', 'multiply', 'divide']] + [
    'soft_f64_' + name for name in ['add', 'subtract', 'multiply', 'divide']]
MATH_SIGNATURES = {name: ('ulonglong', 4) if name.startswith('soft_f64_') else ('uint', 2)
                   for name in MATH_EXPORTS}
MATH_SIGNATURES.update({'soft_f64_to_f32': ('uint', 2), 'soft_f32_to_f64': ('ulonglong', 1),
                        'soft_i32_to_f64': ('ulonglong', 1), 'soft_i32_to_f32': ('uint', 1)})
MATH_EXPORTS = list(MATH_SIGNATURES)


def bindings(calls):
    """Generate typed C boundaries; pointers are explicit bounded data offsets, never casts to host pointers."""
    includes = '\n'.join(f'#include "platform/{name}.h"' for name in HOST_HEADERS)
    guest = [includes]
    host = [includes, '#include "portable/core.h"',
            'uint64_t portable_host_dispatch(uint32_t operation, const uint64_t a[16], MissionBridgeState *state)\n{',
            '    portable_host_push_state(state);', '    uint64_t result = 0;', '    switch (operation) {']
    for opcode, call in enumerate(calls):
        name, result, args = call['name'], call['result'], call['args']
        declaration = ', '.join(arg['type'] + ' ' + arg['name'] for arg in args) or 'void'
        guest += [f'/** Marshal {name} across the fixed-width game data boundary. */',
                  f'{result} {name}({declaration})\n{{']
        values = [f'(uint64_t)(uintptr_t){a["name"]}' if a['kind'] in ('runtime', 'host', 'memory')
                  else f'(uint64_t){a["name"]}' for a in args]
        guest.append('    const uint64_t wire_arguments[16] = {' + ', '.join(values) + '};')
        expression = f'mission_bridge_call({opcode}, wire_arguments)'
        guest.append('    ' + (f'return ({result}){expression};' if result != 'void' else f'(void){expression};'))
        guest.append('}')
        native_args = []
        for index, arg in enumerate(args):
            if arg['kind'] == 'runtime': native_args.append('&g_sdl_runtime')
            elif arg['kind'] == 'host': native_args.append('g_sdl_runtime.host')
            elif arg['kind'] == 'memory':
                native_args.append(f'({arg["type"]})portable_core_pointer((uint32_t)a[{index}], {arg["bytes"]})')
            else: native_args.append(f'({arg["type"]})a[{index}]')
        invocation = f'{name}(' + ', '.join(native_args) + ')'
        host += [f'    case {opcode}: /* {name} */',
                 '        ' + (f'result = (uint64_t){invocation};' if result != 'void' else invocation + ';'),
                 '        break;']
    host += ['    default: runtime_fail(&g_sdl_runtime, operation, "unknown portable host operation");',
             '    }', '    portable_host_pull_state(state);', '    return result;', '}']
    return '\n'.join(guest) + '\n', '\n'.join(host) + '\n'


def run(command, log):
    """Keep complete compiler output on disk and surface only errors relevant to the next step."""
    result = subprocess.run([str(arg) for arg in command], capture_output=True, text=True, encoding='utf-8', errors='replace')
    log.write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        errors = [line for line in (result.stdout + result.stderr).splitlines() if re.search(r'error:|fatal|undefined', line)]
        print('\n'.join(errors[-30:]) or (result.stdout + result.stderr)[-5000:])
        raise SystemExit(f'Portable core build failed; see {log}')


def lower_data_addresses(text):
    """Relocate only the fixed data window at checked memory operations, retaining four-byte values."""
    text = text.replace('#include "mission_core.h"', '#include "mission_core.h"\n#include "portable/address.h"')
    for macro, count in [('MEMCHECK_DEFAULT32', 3), ('MEMCHECK_GENERAL', 1)]:
        pattern = r'(#define ' + macro + r'\([^\n]*\\\n)'
        text, actual = re.subn(pattern, lambda match: match.group() + '  a = mission_data_address(a, sizeof(t)); \\\n', text)
        if actual != count:
            raise ValueError(f'Pinned Wasm2C memory checks changed: {macro} ({actual})')
    patches = {
        'memory_fill': '  d = mission_data_address(d, n);\n',
        'memory_copy': '  dest_addr = mission_data_address(dest_addr, n);\n  src_addr = mission_data_address(src_addr, n);\n',
        'memory_init': '  dest_addr = mission_data_address(dest_addr, n);\n',
    }
    for name, mapping in patches.items():
        pattern = r'(static inline void ' + name + r'\([^{}]+\{\n)'
        text, count = re.subn(pattern, lambda match: match.group() + mapping, text)
        if count != 1: raise ValueError('Pinned Wasm2C bulk memory helper changed: ' + name)
    return text


def build(sdk, wabt, output):
    """Compile the maintained C once to a four-byte data ABI, then emit native-compilable C."""
    output = output.resolve()
    if output.is_relative_to(NATIVE):
        raise ValueError('Generated output must not replace maintained source')
    source = output / 'source'
    shutil.copytree(NATIVE, source, dirs_exist_ok=True)
    calls = json.loads((NATIVE / 'portable/host_calls.json').read_text(encoding='utf-8'))
    guest, host = bindings(calls)
    (source / 'portable/guest_bindings.c').write_text(guest, encoding='utf-8')
    (output / 'host_imports.c').write_text(host, encoding='utf-8')
    include = output / 'host-include/compat'
    include.mkdir(parents=True, exist_ok=True)
    layout = (NATIVE / 'compat/data_layout.h').read_text(encoding='utf-8')
    layout = re.sub(r'0x83c[0-9a-fA-F]{5}u?',
                    lambda match: '((uintptr_t)portable_core_pointer(' + match.group() + ', 1))', layout)
    (include / 'data_layout.h').write_text('#include "portable/core.h"\n' + layout, encoding='utf-8')
    math = ['#include "portable/core_internal.h"', '#include "runtime/float32.h"', '#include "runtime/float64.h"']
    for name in MATH_EXPORTS:
        result, argument_count = MATH_SIGNATURES[name]
        arguments = ['a', 'b', 'c', 'd'][:argument_count]
        math += [f'/** Native scalar adapter for the original {name} arithmetic contract. */',
                 result + ' ' + name + '(' + ', '.join('uint ' + arg for arg in arguments) + ') {',
                 '    PORTABLE_CALL_GUARD();',
                 '    ' + result + ' result = w2c_mission__core_' + name + '(portable_core_instance(), ' + ', '.join(arguments) + ');',
                 '    PORTABLE_CALL_LEAVE();', '    return result;', '}']
    (output / 'math_exports.c').write_text('\n'.join(math) + '\n', encoding='utf-8')
    (source / 'platform/runtime.h').write_text('#include "portable/guest_runtime.h"\n', encoding='utf-8')
    (source / 'platform/gpu_scene.h').write_text('''#include <stdint.h>
struct SdlGameRuntime;
int sdl_gpu_scene_begin(struct SdlGameRuntime *, unsigned, unsigned);
void sdl_gpu_scene_finish(struct SdlGameRuntime *, unsigned);
''', encoding='utf-8')
    # FILE pointers belong exclusively to SDL's host. Diagnostic output remains host-side.
    for folder in ['game', 'runtime']:
        for path in (source / folder).rglob('*.c'):
            text = path.read_text(encoding='utf-8')
            text = text.replace('g_sdl_runtime.trace_log', 'NULL').replace('g_sdl_runtime.profile.output', 'NULL')
            path.write_text(text, encoding='utf-8')
    inventory = (NATIVE / 'modules.cmake').read_text(encoding='utf-8')
    sources = re.findall(r'\$\{CMAKE_CURRENT_SOURCE_DIR\}/([\w/]+\.c)', inventory)
    sources += ['platform/api_tables.c', 'portable/guest_entry.c', 'portable/guest_bindings.c']
    exports = ['game_entry', 'mission_guest_initialize', 'mission_guest_apply_state',
               'mission_guest_data_address', 'mission_guest_storage_address', 'mission_guest_state_address',
               'mission_guest_allocate', 'mission_guest_release'] + MATH_EXPORTS
    suffix = '.exe' if (sdk / 'bin/clang.exe').exists() else ''
    clang = sdk / ('bin/clang' + suffix)
    command = [clang, '--target=wasm32-wasip1', '--sysroot=' + str(sdk / 'share/wasi-sysroot'),
               '-mexec-model=reactor', '-std=gnu11', '-O1', '-fwrapv', '-fno-strict-aliasing',
               '-fsigned-char', '-mno-simd128', '-Wno-int-conversion', '-Wno-incompatible-pointer-types',
               '-Wno-pointer-sign', '-I' + str(source), '-I' + str(PROGRAM.parent / 'h1-sdl-runtime/include'),
               '-Wl,--initial-memory=33554432', '-Wl,--max-memory=1073741824',
               '-Wl,-z,stack-size=2097152', '-Wl,--export-memory']
    command += ['-Wl,--export=' + name for name in exports]
    command += [source / name for name in sources]
    command += ['-o', output / 'mission_core.wasm']
    run(command, output / 'compile.log')
    converter = wabt / ('bin/wasm2c' + suffix)
    run([converter, output / 'mission_core.wasm', '--module-name=mission_core', '-o', output / 'mission_core.c'], output / 'lower.log')
    lowered = output / 'mission_core.c'
    lowered.write_text(lower_data_addresses(lowered.read_text(encoding='utf-8')), encoding='utf-8')
    identity = dict(format='h1-portable-native-core-v1', sources=len(sources), host_services=len(calls),
                    initial_memory_bytes=33554432, recovered_data_window=[0x83c00000, 0x83ce0000],
                    wasm_sha256=hashlib.file_digest((output / 'mission_core.wasm').open('rb'), 'sha256').hexdigest(),
                    maintained_sources={name: hashlib.sha256((NATIVE / name).read_bytes()).hexdigest()
                                        for name in sources if (NATIVE / name).exists()},
                    runtime='Generated C is compiled and linked as native machine code; no bytecode engine is shipped.')
    (output / 'core-build.json').write_text(json.dumps(identity, indent=2) + '\n', encoding='utf-8')
    print(f'Generated native C core: {output}; {len(calls)} typed host services')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--wasi-sdk', type=Path, required=True)
    parser.add_argument('--wabt', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    build(args.wasi_sdk.resolve(), args.wabt.resolve(), args.out)
