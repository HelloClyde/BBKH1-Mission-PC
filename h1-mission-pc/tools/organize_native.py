"""One-time source migration: recovered functions -> reviewed C modules.

Production builds compile the checked-in modules directly. This tool requires
an explicit recovery input and never reconstructs it from the game binary.
"""
from pathlib import Path
from collections import Counter, defaultdict
import argparse
import hashlib
import json
import re

from native_symbols import FUNCTIONS
from native_api_symbols import APIS, identifier_map

ROOT = Path(__file__).resolve().parents[1]
TOKENS = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*', re.S)
TYPES = {'uint': 'uint32_t', 'ushort': 'uint16_t', 'byte': 'uint8_t', 'uchar': 'uint8_t',
         'undefined': 'uint8_t', 'undefined1': 'uint8_t', 'undefined2': 'uint16_t',
         'undefined3': 'uint32_t', 'undefined4': 'uint32_t', 'undefined8': 'uint64_t',
         'ulong': 'uint32_t', 'ulonglong': 'uint64_t', 'longlong': 'int64_t'}
FRAME = re.compile(r'\(\*\(([^()\n]+?)(?:\(\*\)(\[\d+\]))?\)\(native_locals\+(\d+)\)\)')
TEMP = re.compile(r'\b(?:[a-zA-Z]+Var\d+(?:_\d+)?|unaff_\w+|in_\w+|extraout_\w+|argument\d+(?:_\d+)?|local_res\w+)\b')

GLOBAL_NAMES = {
    '83c00004':'loader_gui_api','83c00008':'loader_file_api','83c0000c':'loader_system_api',
    '83c00010':'loader_reserved_api','83c00014':'loader_resource_api','83c793a0':'g_reserved_api',
    '83c793a8':'g_selected_resource','83c7944c':'g_background_resource',
    '83c793ea':'g_script_error','83c793eb':'g_script_mode',
    '83c793bc':'g_common_script_data','83c7945c':'g_common_script_cursor',
    '83c7940c':'g_common_script_running','83c79480':'g_scenario_script_data',
    '83c793b4':'g_scenario_script_cursor','83c79424':'g_scenario_script_running',
    '83c793c0':'g_story_flag_bits','83c793e8':'g_scenario_script_id','83c793da':'g_map_resource_id',
    '83c7943e':'g_active_actor_slot','83c7941c':'g_camera_x','83c7946a':'g_camera_y',
    '83c79408':'g_previous_camera_x','83c79450':'g_previous_camera_y',
    '83c79440':'g_map_redraw_required','83c79448':'g_scene_canvas','83c7949c':'g_map_canvas',
    '83c79454':'g_frame_counter','83c793ac':'g_scene_script_flag',
    '83cc1060':'g_render_object_capacity','83cc1062':'g_render_edge_capacity',
    '83cc1064':'g_render_object_count','83cc1066':'g_render_edge_count',
    '83cc1068':'g_render_objects','83cc106c':'g_render_edges',
    '83c79418':'g_render_sorted_objects','83c79446':'g_render_sorted_count',
    '83c79410':'g_render_pending_objects','83c7944e':'g_render_pending_count',
    '83c793d4':'g_render_dependency_visits','83c793d8':'g_render_ready_count',
    '83c793de':'g_render_free_edge','83c79af4':'g_map_dimensions_word',
    '83c79af8':'g_map_rows','83c79b14':'g_map_tiles',
    '83c6a940':'k_script_signature','83cc5310':'g_shared_item_containers',
    '83c79570':'g_runtime_errno','83c79380':'g_math_error_mode',
    '83c7946c':'g_archive_index_file','83c7947c':'g_archive_data_file',
    '83cafd40':'g_resource_buffers','83cc1070':'g_resource_index_entry',
    '83cc1074':'g_resource_file_offset','83cc1078':'g_resource_byte_count',
    '83c7e860':'g_decoded_images','83c7e864':'g_decoded_image_flags',
    '83c7e868':'g_decoded_image_auxiliary','83cc1080':'g_image_is_decoded',
    '83caa790':'g_loot_quantities','83caa792':'g_loot_item_ids',
    '83caa7dc':'g_loot_last_quantity','83caa7de':'g_loot_last_item_id',
    '83c79458':'g_loot_notification_count','83c793f5':'g_loot_notification_page',
    '83cc5920':'g_item_extra_records','83c79490':'g_quick_health_item',
    '83c79492':'g_quick_skill_item','83c793aa':'g_quick_health_amount',
    '83c79468':'g_quick_skill_amount',
}

ACTOR_FIELDS = {
    0:'id',4:'money',0x1c:'physique',0x1e:'agility',0x22:'spirit_points',0x24:'skill_points',
    0x38:'level',0x3a:'progression_level',0x3c:'experience',0x40:'level_experience',
    0x48:'next_level_experience',0x4c:'attack_rating',0x50:'movement_rate',0x52:'defense',
    0x54:'spirit_defense',0x56:'skill_defense',0x58:'defense_rating',0x5a:'health',
    0x5c:'spirit',0x5e:'skill',0x60:'attack_min',0x62:'attack_max',
    0x64:'spirit_attack_min',0x66:'spirit_attack_max',0x68:'skill_attack_min',0x6a:'skill_attack_max',
    0x6c:'max_health',0x6e:'max_spirit',0x70:'max_skill',0x72:'attribute_points',
    0x74:'reserved_points',0x76:'learn_points',0x80:'selected_skill',0x81:'selected_weapon',
    0x88:'animation_frame',0x8c:'direction',0x8e:'spawn_state',
    0x9a:'health_regen_amount',0x9b:'health_regen_period',0x9c:'spirit_regen_amount',
    0x9d:'spirit_regen_period',0x9e:'skill_regen_amount',0x9f:'skill_regen_period',
    0xa1:'active_skill_slot',0xa8:'action',0xae:'world_x',0xb0:'world_y',
    0xb2:'sprite_id',0xb4:'sprite_frame',0xb8:'inventory',0x184:'secondary_inventory',0x210:'skills',
}

LOCAL_OVERRIDES = {
    'game_entry': {'uVar1':'exit_status'},
    'game_run': {'uVar1':'operation_status'},
    'game_initialize': {'ppHVar1':'state_cursor','uVar2':'log_result'},
    'game_83c16450': {'uVar1':'capacity_query_result'},
    'game_83c170b4': {'uVar1':'config_file'},
    'game_83c32fb0': {'param_1':'save_file'},
    'game_83c37c74': {'param_1':'running','param_2':'script_data','param_3':'cursor','cVar1':'visibility'},
    'game_83c001a0': {'unaff_s1':'weapon_divisor','uVar4':'weapon_attack_bonus','uVar1':'spirit_points',
                       'iVar3':'weapon_or_attack_value','uVar5':'attack_word','uVar2':'scale_word'},
    'game_83c00778': {'uVar1':'level_up_result','uVar2':'attribute_points'},
    'game_83c4b1ac': {'uVar2':'slot_index','uVar3':'next_slot','sVar1':'stored_item_id'},
    'game_83c4b200': {'uVar1':'slot_index','uVar2':'next_slot'},
    'game_83c51088': {'cVar1':'copied_byte','pcVar2':'write_cursor'},
    'game_83c510ac': {'puVar1':'write_cursor'},
    'game_83c510d4': {'puVar2':'write_cursor','uVar1':'copied_byte'},
    'game_83c50d94': {'cVar1':'character','iVar2':'byte_length'},
    'resource_load': {'uVar1':'allocation_or_index_offset','uVar2':'normalized_id'},
    'resource_allocate': {'puVar1':'allocation','puVar2':'cleared_allocation'},
    'resource_read': {'uVar1':'block_index','uVar2':'full_block_count'},
    'resource_release': {'argument0':'resource_buffer'},
    'resources_release_all': {'iVar1':'buffer_table_offset','argument0':'resource_buffer','uVar2':'resource_index'},
    'game_83c1d718': {'bVar1':'file_missing'},
    'game_83c1d850': {'bVar1':'file_missing'},
    'game_83c1d918': {'uVar1':'resource_buffer','uVar2':'normalized_id'},
    'game_83c1e0b0': {'puVar1':'allocation','puVar2':'cleared_record'},
    'game_83c15d9c': {'pcVar1':'path_end'},
    'game_83c1c53c': {'iVar1':'binding_offset','uVar2':'binding_index'},
    'game_83c1a974': {'uVar1':'slot_exists','argument0':'save_file'},
    'game_83c1a9d8': {'argument3':'save_file','uVar1':'header_offset_or_status'},
    'game_83c676b0': {'cVar1':'copied_byte','pcVar2':'end_cursor','pcVar3':'write_cursor'},
    'game_83c676f0': {'uVar1':'right_byte','uVar2':'left_byte'},
    'game_83c67de0': {'param_1':'value'},
}

PARAMETER_DOCS = {
    'actor_address':'角色记录的 32 位原生地址。','item_address':'展开后的物品定义地址。',
    'script_data':'游戏剧情脚本的数据地址。','cursor':'脚本数据内的当前字节偏移，按命令参数推进。',
    'running':'脚本运行标志，停止命令会清零。','canvas':'目标画布编号。',
    'resource_id':'资源索引中的编号。','item_id':'原物品或动态物品编号。',
    'add_bonus':'非零时增加加成，零时移除加成。','precision':'多精度数字段的有效长度。',
    'left_low':'左操作数位模式的低 32 位。','left_high':'左操作数位模式的高 32 位。',
    'right_low':'右操作数位模式的低 32 位。','right_high':'右操作数位模式的高 32 位。',
    'value_word':'IEEE 754 单精度位模式。','file_handle':'宿主文件接口返回的文件句柄。',
    'reserved':'原接口保留的参数；当前函数不读取。',
}


def replace_identifiers(text, names):
    return TOKENS.sub(lambda m:names.get(m[0],m[0]),text)


def write(path, text):
    path.parent.mkdir(parents=True,exist_ok=True)
    data=('\n'.join(line.rstrip() for line in text.splitlines()).rstrip()+'\n').encode('utf-8')
    if not path.exists() or path.read_bytes()!=data:path.write_bytes(data)


def strip_comments(text):
    return re.sub(r'/\*.*?\*/|//[^\n]*','',text,flags=re.S)


def signature(source):
    return ' '.join(source[source.index('\n')+1:source.index('{')].strip().split())


def arguments(source):
    sig=signature(source)
    return re.findall(r'\bparam_\d+\b',sig)


def unique_name(base, used):
    base=re.sub(r'[^a-zA-Z0-9_]','_',base).strip('_') or 'result'
    if base[0].isdigit():base='value_'+base
    if base not in used:used.add(base);return base
    for suffix in ['next','previous','candidate','limit','part','saved','scaled','converted','remaining']:
        name=base+'_'+suffix
        if name not in used:used.add(name);return name
    index=2
    while base+'_'+str(index) in used:index+=1
    used.add(base+'_'+str(index));return base+'_'+str(index)


def split_call_arguments(text,start):
    depth=1;begin=start;out=[];i=start
    while i<len(text) and depth:
        if text[i] in '\"\'':
            quote=text[i];i+=1
            while i<len(text):
                if text[i]=='\\':i+=2;continue
                if text[i]==quote:break
                i+=1
        elif text[i]=='(':depth+=1
        elif text[i]==')':
            depth-=1
            if not depth:out.append(text[begin:i]);break
        elif text[i]==',' and depth==1:out.append(text[begin:i]);begin=i+1
        i+=1
    return out


def callable_roles(source):
    for call in re.finditer(r'\b(game_[a-zA-Z0-9_]+|resource_[a-zA-Z0-9_]+|audio_play_sample|title_menu_run|ui_draw_tooltip)\s*\(',source):
        if call[1] not in FUNCTIONS:continue
        actual=split_call_arguments(source,call.end())
        formal=FUNCTIONS[call[1]]['parameters']
        for value,role in zip(actual,formal):yield value,role
    for call in re.finditer(r'\(\*h1_(gui|system|files|resources)->api_([0-9a-f]+)\)\s*\(',source):
        contract=APIS.get((call[1],int(call[2],16)))
        if contract:
            for value,role in zip(split_call_arguments(source,call.end()),contract['parameters']):yield value,role


def temp_names(source, old_name, parameters):
    """Infer operation roles, with reviewed overrides for important interfaces.

    Register numbering is never used as the semantic name. Pointer, loop,
    arithmetic, API and return roles take priority over a module-local role.
    """
    module=FUNCTIONS[old_name]['module'];noun=module.rsplit('/',1)[-1].rstrip('s')
    declared={}
    for match in re.finditer(r'^  ([\w *]+?)\s+([A-Za-z_]\w*)\s*(?:\[[^;]+\])?;',source,re.M):
        if TEMP.fullmatch(match[2]):declared[match[2]]=match[1]
    hints=defaultdict(Counter)
    for value,role in callable_roles(source):
        if role.startswith(('unused','reserved')) or role in ('left','right','value','result','source','destination','buffer','parts'):continue
        simple=re.sub(r'\((?:\w+[ *]*)\)','',value).strip().lstrip('&').strip()
        if TEMP.fullmatch(simple):hints[simple][role.removesuffix('_out')]+=3
    return_roles={'898':'canvas','860':'allocation','934':'file_handle','88c':'random_value',
                  '854':'event_available','9f4':'pixel_data','994':'pixel_data','940':'records_read'}
    for assignment in re.finditer(r'\b('+TEMP.pattern.replace(r'\b','')+r')\s*=\s*[^;]*?\(\*h1_\w+->api_([0-9a-f]+)\)',source):
        if assignment[2] in return_roles:hints[assignment[1]][return_roles[assignment[2]]]+=8
    used=set(parameters.values());result={}
    overrides=LOCAL_OVERRIDES.get(old_name,{})
    for token in sorted(set(TEMP.findall(source)),key=lambda n:source.index(n)):
        if token in parameters:continue
        typ=declared.get(token,'uint')
        if token in overrides:base=overrides[token]
        elif token.startswith(('in_','extraout_')):base='inherited_high_word' if 'v1' in token else 'inherited_result'
        elif hints[token]:base=hints[token].most_common(1)[0][0]
        elif 'H1GuiApi' in typ:base='gui_api'
        elif 'H1SystemApi' in typ:base='system_api'
        elif '*' in typ:
            base=('text_cursor' if 'char' in typ and 'uchar' not in typ else
                  'byte_cursor' if any(x in typ for x in ['byte','uchar','undefined1']) else noun+'_record')
        elif re.search(r'\b'+token+r'\s*=\s*'+token+r'\s*\+\s*1\b',source):base=noun+'_index'
        elif re.search(r'\b'+token+r'\s*=.*?%[^;]*;',source):base='remainder'
        elif re.search(r'\b'+token+r'\s*=.*?\bgame_83c50d94\(',source):base='text_length'
        elif re.search(r'\b'+token+r'\s*=.*?\bgame_83c67de0\(',source):base='absolute_delta'
        elif re.search(r'\b'+token+r'\s*=.*?\bgame_83c67e00\(',source):base='random_value'
        elif re.search(r'\b'+token+r'\s*=.*?>>\s*(?:0x20|32)',source):base='high_word'
        elif re.search(r'\b'+token+r'\s*=.*?&\s*0x',source):base='masked_value'
        elif re.search(r'\b'+token+r'\s*=.*?<<',source):base='shifted_value'
        elif re.search(r'\b'+token+r'\s*=.*?\*',source):base=noun+'_term'
        elif re.search(r'\breturn\s+'+token+r'\s*;',source):base=noun+'_result'
        elif typ.strip()=='bool':base='condition_met'
        elif 'char' in typ or 'byte' in typ:base=noun+'_flag'
        elif module.startswith('runtime/float'):base='mantissa_word' if 'uint' in typ else 'exponent_value'
        elif module=='runtime/multiprecision':base='digit_word' if 'uint' in typ else 'digit_position'
        elif module.startswith('script/'):base='operand_value' if 'uint' in typ else 'operand_offset'
        elif module.startswith('ui/'):base='draw_value' if 'uint' in typ else 'layout_position'
        elif module.startswith('character/'):base='attribute_word' if 'uint' in typ else 'attribute_value'
        elif module.startswith('world/'):base='tile_value' if 'uint' in typ else 'world_position'
        elif module.startswith('skills/'):base='effect_value' if 'uint' in typ else 'effect_position'
        elif module.startswith('items/'):base='item_value' if 'uint' in typ else 'item_position'
        else:base=noun+'_value'
        result[token]=unique_name(base,used)
    return result


def frame_layout(source, old_name):
    declaration=re.search(r'  _Alignas\(16\) byte native_locals\[(\d+)\];',source)
    if not declaration:return source,{}
    views=list(dict.fromkeys(m[0] for m in FRAME.finditer(source)))
    hints=defaultdict(Counter)
    for value,role in callable_roles(source):
        for match in FRAME.finditer(value):
            if role not in ('destination','source','buffer','text'):
                hints[match[0]][role.removesuffix('_out')]+=3
    fields={};used=set();members=[]
    for view in views:
        m=FRAME.fullmatch(view);typ,array,offset=m.groups();offset=int(offset)
        element=typ.strip() if array else typ.strip()[:-1].strip()
        if old_name=='game_83c16450':role={0:'capacity_header',4:'free_units',8:'sectors_per_unit',12:'bytes_per_sector'}.get(offset,'capacity_value')
        elif hints[view]:role=hints[view].most_common(1)[0][0]
        elif array:role='working_buffer' if old_name.startswith('game_83c6') else 'record_buffer'
        elif 'char' in element or 'byte' in element:role='saved_byte'
        elif '*' in element:role='saved_pointer'
        else:role='saved_value'
        role=unique_name(role,used);fields[view]='locals.'+role
        prefix=f'uint8_t padding_before_{role}[{offset}]; ' if offset else ''
        members.append(f'    struct __attribute__((packed)) {{ {prefix}{element} {role}{array or ""}; }};')
    union=['  /* 共用存储保持原输出记录的重叠字段与字节偏移。 */',
           '  union {',f'    _Alignas(16) byte storage[{declaration[1]}];',*members,'  } locals;']
    for view,field in fields.items():
        offset=FRAME.fullmatch(view)[3]
        union.append(f'  _Static_assert(offsetof(__typeof__(locals), {field.split(".")[1]}) == {offset}, "local record offset");')
    source=source[:declaration.start()]+'\n'.join(union)+source[declaration.end():]
    source=FRAME.sub(lambda m:fields[m[0]],source)
    # Unusual frames must be inspected rather than silently dropping storage.
    if 'native_locals' in source:raise RuntimeError('Unconverted local layout: '+old_name)
    return source,fields


def build_global_names(source, files, used):
    defines={m[1]:m[2] for m in re.finditer(r'^#define[ \t]+(\w+)[ \t]+(.*)$',source,re.M)}
    owners=defaultdict(Counter)
    for name,text in files.items():
        for token in set(re.findall(r'\b\w+\b',text))&defines.keys():owners[token][FUNCTIONS[name]['module']]+=1
    mapping={};occupied=set(defines)-set(owners)
    for token in sorted(owners):
        if token.startswith('h1_'):continue
        address=re.search(r'0x([0-9a-f]{8})u',defines[token])
        if not address:continue
        addr=int(address[1],16);base=GLOBAL_NAMES.get(address[1])
        if token.startswith('_DAT_'):base=(base or mapping.get(token[1:],'')).removeprefix('g_')+'_overlap_word' if base or token[1:] in mapping else None
        if not base:
            for record_start,record_end,prefix,fields in [
                (0x83cc6620,0x83cc8d58,'g_actors',ACTOR_FIELDS),
                (0x83caa9b0,0x83cafc80,'g_enemies',{0:'id',0x18:'health',0x20:'max_health',0x40:'world_x',0x42:'world_y'}),
                (0x83cdc910,0x83cdd040,'g_npcs',{0:'id',0x1a:'world_x',0x1c:'world_y'}),
            ]:
                if record_start<=addr<record_end:
                    field=fields.get(addr-record_start)
                    base=prefix+'_'+(field or 'record_field_'+format(addr-record_start,'x'));break
        if not base:
            owner=owners[token].most_common(1)[0][0].replace('/','_')
            if token.startswith('s_'):
                label=re.sub(r'_[0-9a-f]{8}$','',token[2:]).strip('_')
                base='k_text_'+label.lower()
            elif addr<0x83c79390:base='k_'+owner+'_data'
            else:base='g_'+owner+'_state'
        mapping[token]=unique_name(base,occupied)
    return mapping,defines


def function_comment(meta, sig, globals_written):
    params=re.findall(r'\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?(?:,|\))',sig[sig.index('(')+1:])
    lines=['/**', ' * '+meta['summary']]
    for param in params:
        doc=PARAMETER_DOCS.get(param)
        if doc:lines.append(f' * @param {param} {doc}')
    if globals_written:lines.append(' * 修改状态：'+', '.join(globals_written[:4])+'。')
    lines.append(' */');return '\n'.join(lines)


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--recovery',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True,help='Empty scratch directory for the migration snapshot');args=parser.parse_args()
    args.output=args.output.resolve()
    if args.output.is_relative_to((ROOT/'native').resolve()) or (args.output.exists() and any(args.output.iterdir())):
        raise SystemExit('The maintained modules must be edited directly; migration requires an empty scratch directory')
    source_files={f.stem:f.read_text(encoding='utf-8') for f in args.recovery.glob('*.c')
                  if f.stem not in ['initial_data','native_apis','relocations']}
    live=set();pending=['game_entry']
    while pending:
        name=pending.pop()
        if name in live:continue
        live.add(name);pending.extend((set(re.findall(r'\b\w+\b',source_files[name]))&source_files.keys())-live)
    missing=live-FUNCTIONS.keys()
    if missing:raise RuntimeError('Functions without reviewed names: '+','.join(sorted(missing)))
    source_files={n:source_files[n] for n in sorted(live)}
    globals_map,defines=build_global_names((args.recovery/'recovered_globals.h').read_text(),source_files,set())
    function_names={old:FUNCTIONS[old]['name'] for old in live}
    all_names={**TYPES,**globals_map,**function_names,**identifier_map()}
    modules=defaultdict(list);function_data={};aliases=defaultdict(list)
    for old_name,source in source_files.items():
        source=re.sub(r'^#include[^\n]*\n','',source,flags=re.M)
        # Analysis warnings about aliasing have become explicit union views.
        source=re.sub(r'/\* WARNING: Globals starting.*?\*/\s*','',source,flags=re.S)
        meta=FUNCTIONS[old_name];params=arguments('\n'+source)
        if len(params)!=len(meta['parameters']):
            raise RuntimeError('Unreviewed parameter list: '+old_name+' '+str(params))
        param_names={param:(meta['parameters'][i] if i<len(meta['parameters']) else 'reserved_'+str(i+1)) for i,param in enumerate(params)}
        for param in params:
            if len(re.findall(r'\b'+param+r'\b',source))==1:param_names[param]='reserved' if 'reserved' not in param_names.values() else 'reserved_'+param.rsplit('_',1)[1]
        local_names=temp_names(source,old_name,param_names)
        source,frame_views=frame_layout(source,old_name)
        label_used=set(param_names.values())|set(local_names.values())
        labels={label:unique_name('continue_'+meta['module'].rsplit('/',1)[-1],label_used)
                for label in dict.fromkeys(re.findall(r'^(LAB_[0-9a-f]+|switchD_[A-Za-z0-9_]+):',source,re.M))}
        transformed=replace_identifiers(source,{**all_names,**param_names,**local_names,**labels})
        transformed=re.sub(r'\n(?:[ \t]*\n){2,}','\n\n',transformed).strip()
        sig=' '.join(transformed[:transformed.index('{')].split())
        assigned=set(re.findall(r'\b([A-Za-z_]\w*)\s*(?:=(?!=)|\+=|-=|\+\+|--)',source))
        written=[globals_map[token] for token in sorted(assigned&globals_map.keys())]
        transformed=function_comment(meta,sig,written)+'\n'+transformed
        aliases[meta['name']].append(old_name)
        if meta['name'] in function_data:
            previous=function_data[meta['name']]['source']
            if re.sub(r'\s+','',strip_comments(previous))!=re.sub(r'\s+','',strip_comments(transformed)):
                raise RuntimeError('Same semantic name with different implementations: '+meta['name'])
        else:
            function_data[meta['name']]=dict(source=transformed,signature=sig,old=old_name,meta=meta,
                                            locals=local_names,parameters=param_names,frames=frame_views)
            modules[meta['module']].append(meta['name'])
    callers=defaultdict(set)
    for name,data in function_data.items():
        for target in set(re.findall(r'\b\w+\b',data['source']))&function_data.keys():
            if target!=name:callers[target].add(data['meta']['module'])
    public={n for n,d in function_data.items() if any(m!=d['meta']['module'] for m in callers[n]) or n=='game_entry'}
    # Arithmetic probes exercise the named, documented module interfaces.
    public.update(function_names['game_83c'+a] for a in ['681dc','6823c','682b0','684a0','68ce0','68d48','68dc0','69150'])
    sources=[]
    for module,names in sorted(modules.items()):
        family,unit=module.split('/');folder='runtime' if family=='runtime' else 'game/'+family
        stem=folder+'/'+unit;guard=('MISSION_'+module.replace('/','_')+'_H').upper()
        own={n for n in names};dependencies=set()
        for name in names:
            for target in set(re.findall(r'\b\w+\b',function_data[name]['source']))&function_data.keys():
                dep=function_data[target]['meta']['module']
                if dep!=module:dependencies.add(dep)
        def header_path(dep):
            part,leaf=dep.split('/');return ('runtime' if part=='runtime' else 'game/'+part)+'/'+leaf+'.h'
        header=['#ifndef '+guard,'#define '+guard,'#include "compat/scalar_types.h"','']
        for name in names:
            if name in public:
                data=function_data[name];header+=[function_comment(data['meta'],data['signature'],[]),data['signature']+';','']
        header.append('#endif')
        c=['/** @file '+unit+'.c\n * '+module+'：按职责组织的原生 C 实现。\n */',
           '#include "'+stem+'.h"','#include "compat/data_layout.h"']
        c += ['#include "'+header_path(dep)+'"' for dep in sorted(dependencies)]
        c.append('')
        for name in names:
            if name not in public:c.append('static '+function_data[name]['signature']+';')
        c.append('')
        for name in names:
            body=function_data[name]['source']
            if name not in public:
                at=body.index('*/')+2;body=body[:at]+body[at:].replace('\n','\nstatic ',1)
            c+=[body,'']
        write(args.output/(stem+'.h'),'\n'.join(header));write(args.output/(stem+'.c'),'\n'.join(c));sources.append(stem+'.c')
    global_header=['#ifndef MISSION_DATA_LAYOUT_H','#define MISSION_DATA_LAYOUT_H',
        '#include "compat/scalar_types.h"','#include "platform/api_tables.h"',
        '/* Fixed addresses describe the original data format, never executable code. */']
    for token in defines:
        if token in globals_map or token.startswith('h1_'):
            global_header.append('#define '+globals_map.get(token,token)+' '+replace_identifiers(defines[token],TYPES))
    global_header.append('#endif');write(args.output/'compat/data_layout.h','\n'.join(global_header))
    types=(args.recovery/'recovered_types.h').read_text().replace('#include "native_apis.h"','#include "platform/api_tables.h"')
    # The original aliases stay confined to this compatibility header.
    write(args.output/'compat/scalar_types.h',types)
    write(args.output/'compat/initial_data.c',(args.recovery/'initial_data.c').read_text())
    cmake=['# Explicit source inventory: the legacy/recovery directory is never globbed.', 'set(MISSION_GAME_SOURCES']
    cmake+=['    ${CMAKE_CURRENT_SOURCE_DIR}/'+s for s in sources if not s.startswith('runtime/')]
    cmake+=['    ${CMAKE_CURRENT_SOURCE_DIR}/compat/initial_data.c',')']
    cmake+=['set(MISSION_RUNTIME_SOURCES']+['    ${CMAKE_CURRENT_SOURCE_DIR}/'+s for s in sources if s.startswith('runtime/')]+[')']
    write(args.output/'modules.cmake','\n'.join(cmake))
    report={'input_functions':len(live),'emitted_functions':len(function_data),
        'excluded_unreachable':sorted(set(f.stem for f in args.recovery.glob('*.c'))-live-{'initial_data','native_apis','relocations'}),
        'modules':{m:len(n) for m,n in modules.items()},'renamed_globals':len(globals_map),
        'aliases':{n:old for n,old in aliases.items() if len(old)>1},
        'symbols':{n:dict(original=d['old'],module=d['meta']['module'],locals=d['locals'],parameters=d['parameters'],local_views=d['frames']) for n,d in function_data.items()}}
    write(args.output/'source-layout.json',json.dumps(report,ensure_ascii=False,indent=2))
    write(args.output/'native-name-map.json',json.dumps({'functions':function_names,'globals':globals_map},ensure_ascii=False,indent=2))
    print('Organized',len(function_data),'functions in',len(modules),'modules;',len(globals_map),'data aliases')


if __name__=='__main__':main()
