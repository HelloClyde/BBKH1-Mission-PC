"""Run real multi-touch instrumentation, then verify preferences and controls after a process restart."""
import argparse
import json
from pathlib import Path
import time
import xml.etree.ElementTree as ET
from verify_android_emulator import adb,clear_old_trace_logs,wait_for_title,window_hierarchy,PACKAGE

def verify(test_apk,output):
    output.mkdir(parents=True,exist_ok=True)
    adb('install','-r',str(test_apk));adb('shell','am','force-stop',PACKAGE);clear_old_trace_logs()
    log=adb('shell','am','instrument','-w','-e','class','org.bbkh1.mission.TouchControlsTest',
            PACKAGE+'.test/androidx.test.runner.AndroidJUnitRunner')
    (output/'instrumentation.log').write_text(log,encoding='utf-8')
    assert 'OK (1 test)' in log and 'FAILURES' not in log and 'INSTRUMENTATION_FAILED' not in log,log
    preferences=adb('shell','run-as',PACKAGE,'cat','shared_prefs/touch-controls.xml')
    (output/'preferences.xml').write_text(preferences,encoding='utf-8')
    values={node.get('name'):node.get('value') for node in ET.fromstring(preferences)}
    assert values['mode']=='1'
    adb('shell','am','force-stop',PACKAGE);clear_old_trace_logs()
    adb('shell','am','start','-W','-n',PACKAGE+'/.BootstrapActivity');wait_for_title(output)
    hierarchy=window_hierarchy(output)
    ids={node.get('resource-id') for node in hierarchy.iter('node')}
    assert PACKAGE+':id/touch_settings_button' in ids
    assert PACKAGE+':id/touch_controls_overlay' in ids,'Virtual mode did not survive a process restart'
    (output/'virtual-controls.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
    # Capture the real styled settings dialog through its visible button bounds.
    button=next(node for node in hierarchy.iter('node') if node.get('resource-id')==PACKAGE+':id/touch_settings_button')
    import re
    x1,y1,x2,y2=map(int,re.findall(r'\d+',button.get('bounds')))
    adb('shell','input','tap',str((x1+x2)//2),str((y1+y2)//2))
    deadline=time.monotonic()+20
    while time.monotonic()<deadline:
        dialog=window_hierarchy(output)
        dialog_ids={node.get('resource-id') for node in dialog.iter('node')}
        if PACKAGE+':id/touch_mode_virtual' in dialog_ids and 'android:id/button1' in dialog_ids:break
        time.sleep(.5)
    else:raise AssertionError('A real tap did not open the touch settings dialog')
    (output/'touch-settings.png').write_bytes(adb('exec-out','screencap','-p',binary=True))
    report={'complete':True,'checks':['settings selection and cancel','real multi-pointer move + attack',
        'independent finger release','direction change','cancel release','dialog release','click-only mode',
        'process restart preserves selection','visible settings and virtual overlay'],
        'abi':adb('shell','getprop','ro.product.cpu.abi').strip()}
    (output/'acceptance.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report))

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('test_apk',type=Path);parser.add_argument('--out',required=True,type=Path)
    args=parser.parse_args();verify(args.test_apk,args.out)
