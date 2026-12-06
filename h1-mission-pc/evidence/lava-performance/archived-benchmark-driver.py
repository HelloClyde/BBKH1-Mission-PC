"""Measure native Windows SDL frame timing in a fixed, legal late-lava crowd fixture."""
from pathlib import Path
import collections,configparser,hashlib,json,os,random,re,shutil,struct,subprocess,sys
from PIL import Image
ROOT=Path(__file__).resolve().parent
REPO=ROOT.parents[1]/'github/BBKH1-Mission-PC'
GAME=Path('D:/CodexScratch/H1-Mission-native-recovery/local-deliverables/H1-Mission-PC-2K-Updated')
SCENE=Path('D:/CodexScratch/H1-Mission-native-recovery/lava-performance-20261206/scene')
sys.path.insert(0,str(REPO/'h1-mission-pc/tools'))
from save_editor.model import SaveDocument,DECODE,ENCODE
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()

def setup():
    """Derive actual enemy attributes from source records and freeze a private save."""
    SCENE.mkdir(parents=True,exist_ok=False)
    def copy_asset(src,dst):return shutil.copy2(src,dst) if Path(src).suffix.lower()=='.txt' else os.link(src,dst)
    shutil.copytree(GAME/'data',SCENE/'data',copy_function=copy_asset,
        ignore=shutil.ignore_patterns('*.lysav','*.bak','*.log','*.tmp','*.bmp'))
    for name in ('SDL2.dll','mission-pc.ini'):shutil.copy2(GAME/name,SCENE/name)
    shutil.copy2(GAME/'h1_mission.exe',ROOT/'baseline.exe')
    raw=bytearray((GAME/'data/lyxz1.lysav').read_bytes());doc=SaveDocument(raw)
    state=bytearray(raw[10056:10206].translate(DECODE));mapdata=(REPO/'assets/mission/maps/00833.map').read_bytes()
    cols,rows=struct.unpack_from('<HH',mapdata,6);walk=[]
    for row in range(rows):
        for col in range(cols):
            cell=struct.unpack_from('<I',mapdata,36+(row*cols+col)*4)[0]
            if cell&0xb8008000 or cell&0x7fff in (0,12):continue
            x=col*32+((row+1)%2)*16+16;y=row*8+8
            if 450<x<cols*32-450 and 250<y<rows*8-250:walk.append((col,row,x,y))
    hero=min(walk,key=lambda p:abs(p[2]-1000)+abs(p[3]-1000));hc,hr,hx,hy=hero
    near=[p for p in walk if 50<abs(p[2]-hx)+abs(p[3]-hy) and abs(p[2]-hx)<340 and abs(p[3]-hy)<180]
    random.Random(2026).shuffle(near);assert len(near)>=50
    struct.pack_into('<hh',doc.actors,0xae,hx,hy);struct.pack_into('<HH',doc.actors,0x5a,30000,30000)
    struct.pack_into('<HHH',doc.actors,0x6c,30000,30000,30000)
    doc.actors[0xa2:0xa5]=bytes(3);raw[16:10056]=bytes(doc.actors).translate(ENCODE)
    struct.pack_into('<HH',state,3,4027,833);state[0x35]=0
    struct.pack_into('<hhhh',state,0x36,hx-240,hy-136,hx-240,hy-136)
    raw[10056:10206]=bytes(state).translate(ENCODE)
    raw[13686:15526]=bytes(1840).translate(ENCODE)
    extra=sum(b.bit_count() for b in raw[16696:16796].translate(DECODE));end=16796+76*extra
    assert len(raw)>=end+2
    manifest=json.loads((REPO/'assets/mission/manifest.json').read_text(encoding='utf-8'));entries={e['id']:e for e in manifest['entries']}
    enemies=[]
    for index,(col,row,x,y) in enumerate(near[:50]):
        rid=3607+index%6;definition=(REPO/'assets/mission'/entries[rid]['editable']).read_bytes()
        record=bytearray(424);struct.pack_into('<H',record,0,rid);record[2]=2;record[8:32]=definition[16:40]
        struct.pack_into('<H',record,0x20,struct.unpack_from('<H',record,0x18)[0]);struct.pack_into('<H',record,0x3c,struct.unpack_from('<H',definition,0x28)[0])
        record[0x2c]=index%8;record[0x2f]=record[0x30]=record[0x35]=1;record[0x37]=definition[16]
        record[0x31]=6;record[0x32]=8+index%8
        descriptor=struct.unpack_from('<H',record,0x1e)[0];shape=(REPO/'assets/mission'/entries[descriptor]['editable']).read_bytes()
        struct.pack_into('<HHHHHBBHH',record,0x40,x,y,descriptor,col,row,15,30,*struct.unpack_from('<HH',shape,4))
        enemies.append(record)
    raw=raw[:end]+struct.pack('<H',len(enemies)).translate(ENCODE)+b''.join(enemies).translate(ENCODE)
    (ROOT/'crowd.lysav').write_bytes(raw)
    metadata=dict(map=833,scenario=4027,hero=list(hero),enemy_count=50,enemy_types=[3607,3608,3609,3610,3611,3612],
        fixture_sha256=sha(ROOT/'crowd.lysav'),baseline_sha256=sha(ROOT/'baseline.exe'),stress_fixture=True,
        description='Original late-lava monster definitions on legal original walkable tiles; 50-slot stress crowd, no player save modified')
    (ROOT/'fixture.json').write_text(json.dumps(metadata,indent=2)+'\n',encoding='utf-8');print(json.dumps(metadata))

def run(label,exe):
    """Use the real accelerated Windows renderer; source data and input stay fixed."""
    shutil.copy2(exe,SCENE/'h1_mission.exe');payload=(ROOT/'crowd.lysav').read_bytes()
    count=int(os.environ.get('H1_BENCH_MONSTERS','50'))
    if count!=50:
        end=len(payload)-50*424-2
        payload=payload[:end]+struct.pack('<H',count).translate(ENCODE)+payload[end+2:end+2+count*424]
    (SCENE/'data/lyxz1.lysav').write_bytes(payload)
    params=dict(monsters=count,fixture_sha256=hashlib.sha256(payload).hexdigest())
    config_path=SCENE/'mission-pc.ini';before=config_path.read_bytes()
    if os.environ.get('H1_BENCH_GPU_MB'):
        config=configparser.ConfigParser();config.read_string(before.decode('utf-8-sig'))
        config['assets']['gpu_cache_mb']=os.environ['H1_BENCH_GPU_MB']
        with config_path.open('w',encoding='utf-8') as stream:config.write(stream)
    (ROOT/(label+'-input.json')).write_text(json.dumps(params,indent=2)+'\n')
    script=SCENE/'load.txt';point=0x80000000|(143<<16)|410
    script.write_text(f'1000 0 {point|0x40000000}\n1200 0 {point}\n2200 40 1\n2400 40 0\n')
    env=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy',SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT='0xffff/0xffff',
        H1_PROFILE_FRAMES=str(ROOT/(label+'.csv')))
    try:
        result=subprocess.run([str(SCENE/'h1_mission.exe'),'22000',str(ROOT/(label+'.bmp')),str(script)],cwd=SCENE,
            env=env,capture_output=True,text=True,encoding='utf-8',errors='replace',timeout=90)
    finally:config_path.write_bytes(before)
    (ROOT/(label+'.log')).write_text(result.stdout+result.stderr,encoding='utf-8');trace=(SCENE/'native-trace.log').read_text(encoding='utf-8',errors='replace')
    (ROOT/(label+'-trace.log')).write_text(trace,encoding='utf-8')
    assert result.returncode==0 and 'failed=0' in result.stdout+result.stderr,(result.returncode,result.stderr[-700:])
    assert 'MINIMAP_MAP id=833' in trace and 'GPU_SCENE renderer=direct3d' in trace
    im=Image.open(ROOT/(label+'.bmp'));im.thumbnail((1280,720));im.convert('RGB').save(ROOT/(label+'.jpg'),quality=94)
    return summarize(label)

def summarize(label):
    """Report steady actual presents separately from original 30ms logic dispatch."""
    frames=[];display=[];api=[]
    for line in (ROOT/(label+'.csv')).read_text().splitlines():
        fields=line.split(',')
        if fields[0]=='DISPLAY' and fields[-1]=='1' and 8000<float(fields[2])<21000:display.append([float(x) for x in fields[1:4]])
        if fields[0]=='FRAME' and 8000<float(fields[2])<21000:frames.append([float(x) for x in fields[1:]])
        if fields[0]=='API':api.append(fields[1:])
    def stat(values):
        values=sorted(values);assert values
        return dict(count=len(values),mean_ms=sum(values)/len(values),p95_ms=values[int((len(values)-1)*.95)],max_ms=max(values))
    result=dict(case=label,display=stat([v[2] for v in display]),logic=stat([v[2] for v in frames]),
        bitmap=stat([v[3] for v in frames]),texture=stat([v[4] for v in frames]),present=stat([v[5] for v in frames]),terrain=stat([v[6] for v in frames]),
        texture_counters=frames[-1][-4:] if frames else [],top_host_calls=sorted(api,key=lambda a:float(a[-1]),reverse=True)[:8],
        fixture_sha256=sha(ROOT/'crowd.lysav'),executable_sha256=sha(SCENE/'h1_mission.exe'))
    params=ROOT/(label+'-input.json')
    if params.exists():result.update(json.loads(params.read_text()))
    trace=(ROOT/(label+'-trace.log')).read_text(encoding='utf-8')
    result['gpu_cache']=re.findall(r'^GPU_CACHE,(.+)$',trace,re.M)
    result['timing']=re.findall(r'^(?:GPU_TIMING|CPU_GPU_PREP_MS),(.+)$',trace,re.M)
    (ROOT/(label+'.json')).write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(json.dumps(result));return result

if __name__=='__main__':
    if sys.argv[1]=='setup':setup()
    elif sys.argv[1]=='summary':summarize(sys.argv[2])
    else:run(sys.argv[1],Path(sys.argv[2]) if len(sys.argv)>2 else ROOT/'baseline.exe')
