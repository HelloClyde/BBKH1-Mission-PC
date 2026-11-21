"""Compare selected UI crops before/after in isolated Windows SDL processes."""
import argparse,ctypes,json,os,re,shutil,subprocess,time
from ctypes import wintypes
from pathlib import Path
from PIL import Image
from merge_surface_profile import copy_immutable
from mission_assets.comfy_batch import atomic_json
from verify_surface_runtime import file_hash


def window_for_process(process_id):
    """Find only this test child's SDL window; never send input to a user's existing game."""
    user=ctypes.windll.user32;found=[]
    callback_type=ctypes.WINFUNCTYPE(wintypes.BOOL,wintypes.HWND,wintypes.LPARAM)
    @callback_type
    def visit(window,_):
        owner=wintypes.DWORD();user.GetWindowThreadProcessId(window,ctypes.byref(owner))
        if owner.value==process_id and user.IsWindowVisible(window):found.append(window)
        return True
    user.EnumWindows(visit,0)
    return found[0] if found else None


def pointer_message(window,kind,logical_x,logical_y):
    """Post mouse messages to the owned test window, without moving the desktop cursor."""
    user=ctypes.windll.user32
    user.GetWindowDpiAwarenessContext.argtypes=[wintypes.HWND];user.GetWindowDpiAwarenessContext.restype=ctypes.c_void_p
    user.SetThreadDpiAwarenessContext.argtypes=[ctypes.c_void_p];user.SetThreadDpiAwarenessContext.restype=ctypes.c_void_p
    previous=user.SetThreadDpiAwarenessContext(user.GetWindowDpiAwarenessContext(window))
    try:
        rectangle=wintypes.RECT();user.GetClientRect(window,ctypes.byref(rectangle))
        width=rectangle.right-rectangle.left;height=rectangle.bottom-rectangle.top
        x=round(logical_x*width/480);y=round(logical_y*height/272)
        message={'move':0x200,'down':0x201,'up':0x202}[kind]
        # SDL's Windows backend takes button coordinates from its last mouse motion,
        # rather than the button message's lParam. Position this owned window first.
        if kind!='move':user.PostMessageW(window,0x200,1 if kind=='up' else 0,(y<<16)|(x&0xffff))
        if not user.PostMessageW(window,message,1 if kind=='down' else 0,(y<<16)|(x&0xffff)):
            raise RuntimeError('Cannot post to owned SDL window')
        return dict(client=[width,height],logical=[logical_x,logical_y],client_point=[x,y],matched_target_dpi=True)
    finally:user.SetThreadDpiAwarenessContext(previous)


def capture_case(out,name,script,duration,actions,expected,scripted_pointer=False):
    """Run real game logic, replay only legal inputs, and retain framebuffer/trace evidence."""
    if scripted_pointer:
        entries=[tuple(map(int,line.split())) for line in script.splitlines() if line.strip()]
        for milliseconds,kind,x,y in actions:
            if kind not in ('down','up'):raise ValueError('SDL replay accepts button edges')
            entries.append((milliseconds,0,0x80000000|(0x40000000 if kind=='down' else 0)|(y<<16)|x))
        script=''.join(f'{ms} {code} {value}\n' for ms,code,value in sorted(entries,key=lambda item:item[0]))
    (out/(name+'.txt')).write_text(script,encoding='utf-8');environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    if scripted_pointer:environment['H1_TRACE_POINTER']='1'
    trace_path=out/'native-trace.log';trace_path.unlink(missing_ok=True)
    process=subprocess.Popen([str(out/'h1_mission.exe'),str(duration),name+'.bmp',name+'.txt'],cwd=out,
        env=environment,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
    started=time.monotonic();pending=[] if scripted_pointer else list(actions);posted=list(actions) if scripted_pointer else [];window=None;pointer_space=None
    native_anchor=None;anchor_wall=started;last_input=None
    posted_clock=[]
    while process.poll() is None:
        elapsed=(time.monotonic()-started)*1000
        if elapsed>duration+45000:process.kill();raise TimeoutError('UI test child exceeded deadline')
        if window is None and not scripted_pointer:window=window_for_process(process.pid)
        # Native time starts after SDL creates its renderer. A new binary can
        # take longer to start, so align mouse replay to the flushed game trace.
        if pending and trace_path.exists():
            ticks=re.findall(r'^INPUT (\d+) \d+ \d+',trace_path.read_text(encoding='utf-8'),re.M)
            if ticks and ticks[-1]!=last_input:
                last_input=ticks[-1];native_anchor=int(last_input);anchor_wall=time.monotonic()
        native_elapsed=native_anchor+(time.monotonic()-anchor_wall)*1000 if native_anchor is not None else -1
        if window:
            while pending and native_elapsed>=pending[0][0]:
                action=pending.pop(0);pointer_space=pointer_message(window,*action[1:]);posted.append(action)
                posted_clock.append(dict(planned=action[0],native_estimate=round(native_elapsed)))
        time.sleep(.05)
    stdout,stderr=process.communicate();log=stdout+stderr
    (out/(name+'.log')).write_text(log,encoding='utf-8');trace=(out/'native-trace.log').read_text(encoding='utf-8')
    (out/(name+'.trace')).write_text(trace,encoding='utf-8');atomic_json(out/(name+'.pointer.json'),posted)
    atomic_json(out/(name+'.pointer-space.json'),pointer_space)
    atomic_json(out/(name+'.pointer-timing.json'),posted_clock)
    loaded=set(map(int,re.findall(r'^TEXTURE (\d+) ',trace,re.M)))
    if scripted_pointer:
        handled=[(kind,int(x),int(y)) for kind,x,y in re.findall(r'^POINTER \d+ (down|up) (\d+),(\d+)',trace,re.M)]
        position=0
        for milliseconds,kind,x,y in actions:
            while position<len(handled) and not (handled[position][0]==kind and abs(handled[position][1]-x)<=1 and abs(handled[position][2]-y)<=1):position+=1
            if position==len(handled):raise RuntimeError('SDL pointer edge not handled: '+name)
            position+=1
        pointer_space={'source':'native timed SDL replay','logical':[480,272],'handled_edges':handled}
        atomic_json(out/(name+'.pointer-space.json'),pointer_space)
    if process.returncode or 'failed=0' not in log or 'RENDER_PENDING' in log or 'BITMAP_OUTSIDE' in trace:
        raise RuntimeError('Game failed: '+name)
    if not set(expected)<=loaded or pending:raise RuntimeError('UI/input state not reached: '+name)
    with Image.open(out/(name+'.bmp')) as image:
        assert image.size==(2560,1440);image.save(out/(name+'.png'))
        image.resize((1280,720),Image.Resampling.LANCZOS).convert('RGB').save(out/(name+'.jpg'),quality=95)
    result=dict(case=name,exit_code=process.returncode,loaded_textures=sorted(loaded),render_pending=0,
        bitmap_outside=0,owned_process_input_only=True,pointer_clock='native SDL timed input' if scripted_pointer else 'native-input-trace anchored',pointer_actions=posted,pointer_space=pointer_space,
        screenshot_sha256=file_hash(out/(name+'.png')),summary=log.strip().splitlines()[-1])
    print(json.dumps(result),flush=True);return result


def main():
    """Compare old/new code and optional immutable texture overrides in a private runtime."""
    parser=argparse.ArgumentParser(description=__doc__)
    for key in ['game','executable','save','out']:parser.add_argument('--'+key,type=Path,required=True)
    parser.add_argument('--phase',choices=['before','after','all'],default='all')
    parser.add_argument('--case',action='append',help='Run only named cases; retain other completed case evidence')
    parser.add_argument('--texture-overrides',type=Path,help='Independent repaired H1TX candidates, used only for after')
    args=parser.parse_args();game=args.game.resolve();out=args.out.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a separate test runtime')
    if not args.executable.is_file() or not args.save.is_file():parser.error('Executable/save must exist')
    if not out.exists():
        out.mkdir(parents=True);(out/'data/textures').mkdir(parents=True)
        for name in ['h1_mission.exe','SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,out/name)
        for path in (game/'data').iterdir():
            if path.is_file():
                if path.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(path,out/'data'/path.name)
                else:os.link(path,out/'data'/path.name)
        for path in (game/'data/textures').glob('*.h1tx'):os.link(path,out/'data/textures'/path.name)
        for name in ['fonts','terrain']:shutil.copytree(game/'data'/name,out/'data'/name)
    select='700 81 1\n900 81 0\n1200 81 1\n1400 81 0\n';settings=select+'1800 40 1\n2000 40 0\n'
    cases=[('title-settings',select,2600,[],[1,2]),
      ('character-confirm','700 40 1\n900 40 0\n',5300,[(4000,'down',370,247)],[3,4]),
      ('sound-switch',settings,5600,[(3300,'down',278,101),(3450,'up',278,101)],[49,51]),
      ('volume-slider',settings,5600,[(3300,'down',305,145),(3450,'up',305,145)],[49,51]),
      ('shadow-switch',settings,6300,[(3000,'down',75,90),(3150,'up',75,90),(4000,'down',278,101),(4150,'up',278,101)],[50,51]),
      ('settings-confirm',settings,5600,[(4300,'down',370,247)],[49,51]),
      ('pause-menu','700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n4000 41 1\n4200 41 0\n',5700,[],[28,29])]
    results=out/'results.json';report=json.loads(results.read_text(encoding='utf-8')) if results.exists() else {'render':[2560,1440],'phases':{}}
    for phase in (['before','after'] if args.phase=='all' else [args.phase]):
        executable=game/'h1_mission.exe' if phase=='before' else args.executable
        copy_immutable(executable,out/'h1_mission.exe')
        if phase=='before':
            names=set(report['phases'].get('after',{}).get('texture_overrides',{}))
            if args.texture_overrides:names.update(p.name for p in args.texture_overrides.glob('*.h1tx'))
            for name in names:copy_immutable(game/'data/textures'/name,out/'data/textures'/name)
        if phase=='after' and args.texture_overrides:
            for texture in args.texture_overrides.glob('*.h1tx'):
                destination=out/'data/textures'/texture.name
                if not destination.exists():raise ValueError('Override must replace an existing atlas')
                copy_immutable(texture,destination)
        records={r['case']:r for r in report['phases'].get(phase,{}).get('cases',[])}
        for name,script,duration,actions,expected in cases:
            if args.case and name not in args.case:continue
            shutil.copy2(args.save,out/'data/lyxz1.lysav');shutil.copy2(game/'data/LyxzConfigInf.txt',out/'data/LyxzConfigInf.txt')
            result=capture_case(out,phase+'-'+name,script,duration,actions,expected);records[result['case']]=result
            if file_hash(args.save)!=file_hash(out/'data/lyxz1.lysav'):raise RuntimeError('Private save unexpectedly changed')
            report['phases'][phase]=dict(executable_sha256=file_hash(executable),cases=list(records.values()),
                texture_overrides={p.name:file_hash(p) for p in args.texture_overrides.glob('*.h1tx')}
                    if phase=='after' and args.texture_overrides else {})
            atomic_json(results,report)


if __name__=='__main__':main()
