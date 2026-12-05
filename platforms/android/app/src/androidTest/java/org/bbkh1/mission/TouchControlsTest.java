package org.bbkh1.mission;

import android.app.Instrumentation;
import android.content.Context;
import android.content.Intent;
import android.os.SystemClock;
import android.view.InputDevice;
import android.view.MotionEvent;
import android.view.accessibility.AccessibilityNodeInfo;
import androidx.test.platform.app.InstrumentationRegistry;
import org.junit.Test;
import static org.junit.Assert.*;
import java.io.File;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.List;
import org.libsdl.app.SDLActivity;

/** Real Android settings, multi-pointer events and SDL-consumed key states. */
public final class TouchControlsTest {
    private final Instrumentation instrumentation=InstrumentationRegistry.getInstrumentation();
    private MissionActivity activity;
    private TouchControlsView controls;
    private long downTime;

    private void awaitMask(int expected) {
        long deadline=SystemClock.uptimeMillis()+5000;
        while(SystemClock.uptimeMillis()<deadline) {
            if(MissionActivity.nativeGetTouchMask()==expected)return;
            SystemClock.sleep(30);
        }
        assertEquals("native SDL-consumed touch mask",expected,MissionActivity.nativeGetTouchMask());
    }
    private void clickText(String text) {
        long deadline=SystemClock.uptimeMillis()+5000;
        while(SystemClock.uptimeMillis()<deadline) {
            AccessibilityNodeInfo root=instrumentation.getUiAutomation().getRootInActiveWindow();
            if(root!=null) {
                List<AccessibilityNodeInfo> found=root.findAccessibilityNodeInfosByText(text);
                for(AccessibilityNodeInfo node:found) {
                    if(node.getText()==null || !text.contentEquals(node.getText()))continue;
                    while(node!=null && !node.isClickable())node=node.getParent();
                    if(node!=null && node.performAction(AccessibilityNodeInfo.ACTION_CLICK)) {
                        instrumentation.waitForIdleSync();SystemClock.sleep(150);return;
                    }
                }
            }
            SystemClock.sleep(100);
        }
        fail("Missing clickable settings text: "+text);
    }
    private void settings() {
        float[] center=settingsCenter();
        pointer(MotionEvent.ACTION_DOWN,new int[]{3},new float[][]{center});
        pointer(MotionEvent.ACTION_UP,new int[]{3},new float[][]{center});
    }
    private float[] settingsCenter() {
        float[] center=new float[2];
        instrumentation.runOnMainSync(()->{
            android.view.View button=activity.findViewById(R.id.touch_settings_button);
            int[] origin=new int[2];button.getLocationOnScreen(origin);
            center[0]=origin[0]+button.getWidth()/2f;center[1]=origin[1]+button.getHeight()/2f;
        });
        return center;
    }
    private void pointer(int action,int[] ids,float[][] coordinates) {
        MotionEvent.PointerProperties[] properties=new MotionEvent.PointerProperties[ids.length];
        MotionEvent.PointerCoords[] points=new MotionEvent.PointerCoords[ids.length];
        for(int i=0;i<ids.length;++i) {
            properties[i]=new MotionEvent.PointerProperties();properties[i].id=ids[i];properties[i].toolType=MotionEvent.TOOL_TYPE_FINGER;
            points[i]=new MotionEvent.PointerCoords();points[i].x=coordinates[i][0];points[i].y=coordinates[i][1];points[i].pressure=1;points[i].size=.1f;
        }
        if(action==MotionEvent.ACTION_DOWN)downTime=SystemClock.uptimeMillis();
        MotionEvent event=MotionEvent.obtain(downTime,SystemClock.uptimeMillis(),action,ids.length,properties,points,0,0,1,1,0,0,InputDevice.SOURCE_TOUCHSCREEN,0);
        instrumentation.sendPointerSync(event);event.recycle();instrumentation.waitForIdleSync();
    }
    @Test public void settingsAndRealMultitouchPersist() throws Exception {
        Context context=instrumentation.getTargetContext();
        if(BuildConfig.DATA_QUALITY.equals("2k")) {
            // Legitimate previous-version inputs exercise the actual bootstrap upgrade.
            File game=GamePaths.root(context);assertTrue(game.isDirectory() || game.mkdirs());
            String defaults;
            try(java.io.InputStream input=context.getAssets().open("original-defaults.ini")) {
                java.io.ByteArrayOutputStream data=new java.io.ByteArrayOutputStream();byte[] buffer=new byte[4096];int count;
                while((count=input.read(buffer))!=-1)data.write(buffer,0,count);
                defaults=new String(data.toByteArray(),StandardCharsets.UTF_8);
            }
            defaults+="\n[weather]\nmode=off\nintensity=70\n";
            Files.write(new File(game,"mission-pc.ini").toPath(),defaults.getBytes(StandardCharsets.UTF_8));
            Files.write(new File(game,".bootstrap-version").toPath(),"previous-original-build".getBytes(StandardCharsets.UTF_8));
        }
        context.startActivity(new Intent(context,BootstrapActivity.class).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
        long deadline=SystemClock.uptimeMillis()+120000;
        while(SystemClock.uptimeMillis()<deadline) {
            instrumentation.runOnMainSync(()->{
                if(SDLActivity.getContext() instanceof MissionActivity)activity=(MissionActivity)SDLActivity.getContext();
            });
            File trace=new File(GamePaths.root(context),"native-trace.log");
            if(activity!=null && activity.hasWindowFocus() && trace.isFile()) {
                String text=new String(Files.readAllBytes(trace.toPath()),StandardCharsets.UTF_8);
                if(text.contains("IMAGE_RESOURCE 1\n") && text.contains("API 0+854 "))break;
            }
            SystemClock.sleep(150);
        }
        assertNotNull("native SDL Activity",activity);assertTrue(activity.hasWindowFocus());
        instrumentation.runOnMainSync(()->controls=activity.findViewById(R.id.touch_controls_overlay));
        assertNotNull(controls);
        if(BuildConfig.DATA_QUALITY.equals("2k")) {
            String ini=new String(Files.readAllBytes(new File(GamePaths.root(context),"mission-pc.ini").toPath()),StandardCharsets.UTF_8);
            assertTrue(ini.contains("render_width=2560") && ini.contains("render_height=1440") && ini.contains("cache_mb=256"));
            assertTrue("preserve prior player weather option",ini.contains("mode=off"));
        }
        settings();clickText("虚拟摇杆＋按键");clickText("确定");
        assertEquals(TouchOptions.VIRTUAL,TouchOptions.load(context).mode);
        assertEquals(android.view.View.VISIBLE,controls.getVisibility());awaitMask(0);
        final TouchLayout[] layout={null};final int[] origin=new int[2];
        instrumentation.runOnMainSync(()->{layout[0]=controls.controlsLayout();controls.getLocationOnScreen(origin);});
        TouchLayout geometry=layout[0];assertNotNull(geometry);
        float[] stick={origin[0]+geometry.stickX,origin[1]+geometry.stickY-geometry.stickRadius*.8f};
        float[] attack={origin[0]+geometry.buttons[0].x,origin[1]+geometry.buttons[0].y};
        pointer(MotionEvent.ACTION_DOWN,new int[]{7},new float[][]{stick});awaitMask(TouchInputState.UP);
        pointer(MotionEvent.ACTION_POINTER_DOWN|(1<<MotionEvent.ACTION_POINTER_INDEX_SHIFT),new int[]{7,21},new float[][]{stick,attack});
        awaitMask(TouchInputState.UP|TouchInputState.ATTACK);
        pointer(MotionEvent.ACTION_POINTER_UP|(1<<MotionEvent.ACTION_POINTER_INDEX_SHIFT),new int[]{7,21},new float[][]{stick,attack});awaitMask(TouchInputState.UP);
        float[] right={origin[0]+geometry.stickX+geometry.stickRadius*.8f,origin[1]+geometry.stickY};
        pointer(MotionEvent.ACTION_MOVE,new int[]{7},new float[][]{right});awaitMask(TouchInputState.RIGHT);
        pointer(MotionEvent.ACTION_CANCEL,new int[]{7},new float[][]{right});awaitMask(0);
        // Opening settings while a control is held must release it, even if Android cancels the gesture.
        pointer(MotionEvent.ACTION_DOWN,new int[]{7},new float[][]{stick});awaitMask(TouchInputState.UP);
        float[] settings=settingsCenter();
        pointer(MotionEvent.ACTION_POINTER_DOWN|(1<<MotionEvent.ACTION_POINTER_INDEX_SHIFT),new int[]{7,21},new float[][]{stick,settings});
        pointer(MotionEvent.ACTION_POINTER_UP|(1<<MotionEvent.ACTION_POINTER_INDEX_SHIFT),new int[]{7,21},new float[][]{stick,settings});
        pointer(MotionEvent.ACTION_CANCEL,new int[]{7},new float[][]{stick});
        clickText("点击操作");clickText("确定");awaitMask(0);
        assertEquals(TouchOptions.CLICK,TouchOptions.load(context).mode);
        assertEquals(android.view.View.GONE,controls.getVisibility());
        settings();clickText("虚拟摇杆＋按键");clickText("取消");
        assertEquals(TouchOptions.CLICK,TouchOptions.load(context).mode);
        settings();clickText("虚拟摇杆＋按键");clickText("确定");awaitMask(0);
        // Finish in virtual mode so the host check can force-stop/restart and verify persistence.
        assertEquals(TouchOptions.VIRTUAL,TouchOptions.load(context).mode);
    }
}
