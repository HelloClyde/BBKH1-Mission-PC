"""Verify installed 2K data, real render defaults and the initial HD game scene on Android."""
import argparse
import configparser
import json
import re
import io
from pathlib import Path
import time
from PIL import Image
from verify_android_emulator import adb,TRACE_LOCATIONS,trace_command,wait_for_character,PACKAGE

def read_trace():
    for path,as_app in TRACE_LOCATIONS:
        try:return path.rsplit('/',1)[0],adb(*trace_command(('cat',),path,as_app)),as_app
        except Exception:continue
    raise AssertionError('No native game trace')

def world_cameras(trace):
    """API calls have a log cap; actual terrain frames remain observable after the HUD loads."""
    trace=trace.replace('\r\n','\n')
    if not re.search(r'^IMAGE_RESOURCE (6|37)$',trace,re.MULTILINE):return []
    return [(int(x),int(y)) for size,x,y in re.findall(r'TERRAIN_BUILD [^\n]*?bytes=(\d+) camera=(-?\d+),(-?\d+)',trace) if int(size)>0]

def verify(output):
    output.mkdir(parents=True,exist_ok=True)
    root,trace,as_app=read_trace()
    def game_command(*arguments):
        return adb('shell',*(('run-as',PACKAGE) if as_app else ()),*arguments)
    ini=game_command('cat',root+'/mission-pc.ini')
    settings=configparser.ConfigParser();settings.read_string(ini)
    assert settings.getint('display','render_width')==2560 and settings.getint('display','render_height')==1440
    assert settings.getint('assets','cache_mb')==256
    textures=game_command('ls',root+'/data/textures').splitlines()
    animations=game_command('ls',root+'/data/textures/animations').splitlines()
    assert sum(name.endswith('.h1tx') for name in textures)==1232
    assert sum(name.endswith('.h1an') for name in animations)==105
    identity=json.loads(game_command('cat',root+'/data-build.json'));assert identity['quality']=='2k'
    # Close the touch-settings dialog, then use the same legal Enter sequence as the native save check.
    adb('shell','input','keyevent','4');time.sleep(.5)
    (output/'title-hd.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
    adb('shell','input','keyevent','66');wait_for_character(output,'character-hd')
    adb('shell','input','keyevent','66');time.sleep(1)
    adb('shell','input','keyevent','66')
    deadline=time.monotonic()+120
    while time.monotonic()<deadline:
        root,trace,_=read_trace()
        if world_cameras(trace):break
        time.sleep(1)
    else:
        (output/'world-failure.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
        (output/'world-failure.trace').write_text(trace)
        raise AssertionError('HD game world did not render its HUD and terrain')
    time.sleep(2)
    capture=adb('exec-out','screencap','-p',binary=True)
    with Image.open(io.BytesIO(capture)) as image:width,height=image.size
    _,trace,_=read_trace();before=world_cameras(trace)[-1]
    # The CI Pixel 2 has no cutout. Start well inside the joystick and hold toward open ground.
    unit=min(width/720,height/405);x=round(82*unit);y=round(height-120*unit)
    adb('shell','input','swipe',str(x),str(y),str(round(x+32*unit)),str(y),'1500')
    deadline=time.monotonic()+15
    while time.monotonic()<deadline:
        _,trace,_=read_trace();positions=world_cameras(trace)
        if positions and positions[-1]!=before:break
        time.sleep(.5)
    else:raise AssertionError('Real virtual-joystick movement did not change the world camera')
    (output/'world-hd.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
    (output/'world-hd.trace').write_text(trace,encoding='utf-8')
    report={'complete':True,'quality':'2k','render':[2560,1440],'textures':1232,'animation_packs':105,
        'profile_sha256':identity['profile_sha256'],'world_hud_and_input_ready':True,
        'camera_before':before,'camera_after':positions[-1],
        'checks':['embedded complete compressed HD data','factory render resolution upgraded','HD character creation','real initial game world','virtual joystick moves the player in the HD world'],
        'abi':adb('shell','getprop','ro.product.cpu.abi').strip()}
    (output/'acceptance.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report))

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--out',type=Path,required=True);a=parser.parse_args();verify(a.out)
