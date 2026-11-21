"""Exercise actual map-view setting, persistence, rendering and menu return in private SDL runs."""
import argparse
import configparser
import json
import os
from pathlib import Path
import shutil
from verify_ui_crop_runtime import capture_case
from verify_surface_runtime import file_hash
from merge_surface_profile import copy_immutable
from mission_assets.comfy_batch import atomic_json


def set_view(path, original, value):
    """Configure only a disposable test INI; omit the key for the legacy 100% default."""
    config=configparser.ConfigParser();config.read_string(original)
    if value!=100:
        if not config.has_section('gameplay'):config.add_section('gameplay')
        config['gameplay']['map_view_percent']=str(value)
    elif config.has_option('gameplay','map_view_percent'):config.remove_option('gameplay','map_view_percent')
    with path.open('w',encoding='utf-8') as stream:config.write(stream,space_around_delimiters=False)


def saved_view(path):
    """Read persisted settings independently of the native parser."""
    config=configparser.ConfigParser();config.read(path,encoding='utf-8-sig')
    return config.getint('gameplay','map_view_percent',fallback=100)


def main():
    """Keep production assets/saves untouched and retain each real screenshot and event trace."""
    parser=argparse.ArgumentParser(description=__doc__)
    for key in ['game','executable','save','out']:parser.add_argument('--'+key,type=Path,required=True)
    parser.add_argument('--case',action='append')
    parser.add_argument('--ui-skin',type=Path,help='Independent new map-view skin to stage without altering the game')
    args=parser.parse_args();game=args.game.resolve();out=args.out.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a separate test runtime')
    if not out.exists():
        (out/'data/textures').mkdir(parents=True)
        shutil.copy2(game/'SDL2.dll',out/'SDL2.dll')
        for source in (game/'data').iterdir():
            if source.is_file():
                if source.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(source,out/'data'/source.name)
                else:os.link(source,out/'data'/source.name)
        for source in (game/'data/textures').glob('*.h1tx'):os.link(source,out/'data/textures'/source.name)
        for folder in ['fonts','terrain']:shutil.copytree(game/'data'/folder,out/'data'/folder)
        if (game/'data/ui').exists():shutil.copytree(game/'data/ui',out/'data/ui')
    copy_immutable(args.executable,out/'h1_mission.exe')
    if args.ui_skin:
        (out/'data/ui').mkdir(exist_ok=True)
        copy_immutable(args.ui_skin,out/'data/ui/map-view.h1tx')
    config_text=(game/'mission-pc.ini').read_text(encoding='utf-8-sig');load='700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n'
    settings='700 81 1\n900 81 0\n1200 81 1\n1400 81 0\n1800 40 1\n2000 40 0\n'
    tab=[(3000,'down',75,90),(3150,'up',75,90)]
    def rights(start,count):return ''.join(f'{start+i*250} 79 1\n{start+i*250+100} 79 0\n' for i in range(count))
    cases=[
        ('title-100',100,settings.split('1800')[0],2600,[],[1,2],100),
        ('title-300',300,settings.split('1800')[0],2600,[],[1,2],300),
        ('scene-100',100,load,4800,[],[9,11],100),
        ('scene-200',200,load,8500,[],[9,11],200),
        ('scene-300',300,load,10500,[],[9,11],300),
        ('walk-300',300,load+'8000 79 1\n10500 79 0\n',13000,[],[9,11],300),
        ('settings-default',100,settings,5200,tab,[50],100),
        ('settings-max',100,settings+rights(3700,8),6200,tab,[50],100),
        ('settings-save',100,settings+rights(3700,8)+'6200 40 1\n6400 40 0\n',7300,tab,[50],300),
        ('persistent-restart',None,load,10500,[],[9,11],300),
        ('settings-cancel',100,settings+rights(3700,4)+'5200 41 1\n5400 41 0\n',6500,tab,[50],100),
        ('settings-reset',300,settings+'5000 40 1\n5200 40 0\n',6500,tab+[(3700,'down',280,170),(3850,'up',280,170)],[50],100),
        ('menu-return',100,load+'4000 41 1\n4200 41 0\n5000 40 1\n5200 40 0\n'+rights(7000,4)+'8500 40 1\n8700 40 0\n',12500,[(6200,'down',75,90),(6350,'up',75,90)],[28,50,9,11],200),
        ('settings-mouse',100,settings+'9000 40 1\n9200 40 0\n',10200,tab+[
            action for i in range(8) for action in [(3700+i*500,'down',340,122),(3850+i*500,'up',340,122)]],[50],300),
        ('pointer-300',300,load,11500,[(8500,'down',400,130),(8650,'up',400,130)],[9,11],300),
        ('fallback-300',300,load,10000,[],[9,11],300),
        ('controller-page-max',100,settings+'3100 78 1\n3250 78 0\n'+rights(3700,8),6300,[],[50],100),
        ('controller-save',100,settings+'3100 78 1\n3250 78 0\n'+rights(3700,4)+'5200 40 1\n5400 40 0\n',6600,[],[50],200),
        ('controller-menu-return',100,load+'4000 41 1\n4200 41 0\n5000 40 1\n5200 40 0\n6200 78 1\n6350 78 0\n'+rights(7000,4)+'8500 40 1\n8700 40 0\n',12500,[],[28,50,9,11],200),
        ('skin-minus-held',300,settings,5400,tab+[(4100,'down',264,122)],[50],300),
        ('skin-plus-held',100,settings,5400,tab+[(4100,'down',340,122)],[50],100),
        ('skin-custom137',137,settings,5300,tab,[50],137),
        ('layout-reset-held',300,settings,5400,tab+[(4100,'down',280,170)],[50],300),
        ('layout-shadow-toggle',100,settings,5600,tab+[(4000,'down',278,81),(4150,'up',278,81)],[50,51],100),
        ('layout-shadow-save',100,settings+'5000 40 1\n5200 40 0\n',6300,tab+[(4000,'down',278,81),(4150,'up',278,81)],[50,51],100),
        ('layout-bottom-save',100,settings+rights(3700,4),6700,tab+[(5400,'down',370,247),(5550,'up',370,247)],[50],200),
        ('layout-bottom-cancel',100,settings+rights(3700,4),6700,tab+[(5400,'down',110,247),(5550,'up',110,247)],[50],100),
        ('layout-old-position',300,settings+'6000 40 1\n6200 40 0\n',7200,tab+[(3700,'down',340,142),(3850,'up',340,142),(4500,'down',280,190),(4650,'up',280,190)],[50],300),
    ]
    result_file=out/'results.json';report=json.loads(result_file.read_text()) if result_file.exists() else {'cases':[]}
    for previous in report['cases']:
        previous.setdefault('executable_sha256',report.get('executable_sha256'))
    records={r['case']:r for r in report['cases']}
    for name,value,script,duration,actions,expected,stored in cases:
        if args.case and name not in args.case:continue
        if value is not None:set_view(out/'mission-pc.ini',config_text,value)
        shutil.copy2(args.save,out/'data/lyxz1.lysav');shutil.copy2(game/'data/LyxzConfigInf.txt',out/'data/LyxzConfigInf.txt')
        original_shadow=int.from_bytes((out/'data/LyxzConfigInf.txt').read_bytes()[6:10],'little')
        terrain=out/'data/terrain';hidden=out/'data/terrain-test-disabled'
        if name=='fallback-300':terrain.rename(hidden)
        if (out/'data/ui/map-view.h1tx').is_file() and 50 in expected:expected=expected+[15000]
        try:result=capture_case(out,name,script,duration,actions,expected,scripted_pointer=True)
        finally:
            if hidden.exists():hidden.rename(terrain)
        actual=saved_view(out/'mission-pc.ini')
        if actual!=stored:raise RuntimeError(f'{name}: persisted view {actual}, expected {stored}')
        assert file_hash(args.save)==file_hash(out/'data/lyxz1.lysav')
        result.update(persisted_view=actual,private_save_unchanged=True)
        if name.startswith('layout-'):
            shadow=int.from_bytes((out/'data/LyxzConfigInf.txt').read_bytes()[6:10],'little')
            expected_shadow=int(not original_shadow) if name=='layout-shadow-save' else original_shadow
            if shadow!=expected_shadow:raise RuntimeError(f'{name}: shadow setting {shadow}, expected {expected_shadow}')
            result.update(persisted_shadow=shadow,expected_shadow=expected_shadow)
        result['executable_sha256']=file_hash(args.executable)
        records[name]=result;report.update(executable_sha256=file_hash(args.executable),cases=list(records.values()))
        atomic_json(result_file,report)


if __name__=='__main__':main()
