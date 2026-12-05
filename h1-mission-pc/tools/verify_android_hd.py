"""Verify installed 2K data, real render defaults and the initial HD game scene on Android."""
import argparse
import configparser
import json
from pathlib import Path
import time
from verify_android_emulator import adb,TRACE_LOCATIONS,trace_command,wait_for_character,PACKAGE

def read_trace():
    for path,as_app in TRACE_LOCATIONS:
        try:return path.rsplit('/',1)[0],adb(*trace_command(('cat',),path,as_app)),as_app
        except Exception:continue
    raise AssertionError('No native game trace')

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
        root,trace,_=read_trace();marker=trace.rfind('IMAGE_RESOURCE 6\n')
        if marker>=0 and trace.rfind('API 0+854 ')>marker:break
        time.sleep(1)
    else:
        (output/'world-failure.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
        (output/'world-failure.trace').write_text(trace)
        raise AssertionError('HD game world did not reach the real HUD/input loop')
    time.sleep(1)
    (output/'world-hd.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
    (output/'world-hd.trace').write_text(trace,encoding='utf-8')
    report={'complete':True,'quality':'2k','render':[2560,1440],'textures':1232,'animation_packs':105,
        'profile_sha256':identity['profile_sha256'],'world_hud_and_input_ready':True,
        'checks':['embedded complete compressed HD data','factory render resolution upgraded','HD character creation','real initial game world'],
        'abi':adb('shell','getprop','ro.product.cpu.abi').strip()}
    (output/'acceptance.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report))

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--out',type=Path,required=True);a=parser.parse_args();verify(a.out)
