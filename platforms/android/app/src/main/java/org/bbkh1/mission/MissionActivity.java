package org.bbkh1.mission;

import android.app.AlertDialog;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.view.Gravity;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.FrameLayout;
import org.libsdl.app.SDLActivity;

/** SDL runs the original native C entry with a writable distribution root. */
public final class MissionActivity extends SDLActivity {
    private TouchControlsView controls;
    private AlertDialog touchDialog;
    static native boolean nativeSetTouchKeys(int mask);
    static native int nativeGetTouchMask();

    @Override protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        if(mLayout==null || mSurface==null)return;
        mLayout.setMotionEventSplittingEnabled(true);
        FrameLayout overlay=new FrameLayout(this);overlay.setMotionEventSplittingEnabled(true);
        controls=new TouchControlsView(this,TouchOptions.load(this),MissionActivity::nativeSetTouchKeys);
        overlay.addView(controls,new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
        float density=getResources().getDisplayMetrics().density;
        Button settings=new Button(this);settings.setId(R.id.touch_settings_button);settings.setText("触控设置");
        settings.setContentDescription("触控设置");settings.setTextSize(13);settings.setTextColor(0xffffdf98);
        settings.setTypeface(Typeface.create("serif",Typeface.BOLD));settings.setFocusable(false);
        settings.setPadding(0,0,0,0);settings.setMinimumHeight(0);settings.setMinHeight(0);
        GradientDrawable frame=new GradientDrawable();frame.setColor(0xd92b1e12);
        frame.setCornerRadius(7*density);frame.setStroke(Math.max(1,Math.round(density)),0xffbd9348);settings.setBackground(frame);
        FrameLayout.LayoutParams placement=new FrameLayout.LayoutParams(Math.round(100*density),Math.round(42*density),Gravity.TOP|Gravity.CENTER_HORIZONTAL);
        placement.topMargin=Math.round(8*density);overlay.addView(settings,placement);
        settings.setOnClickListener(view->showTouchSettings());
        mLayout.addView(overlay,new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
    }
    private void showTouchSettings() {
        if(touchDialog!=null && touchDialog.isShowing())return;
        controls.releaseAll();touchDialog=TouchSettings.show(this,TouchOptions.load(this),controls::apply);
        touchDialog.setOnDismissListener(dialog->{controls.releaseAll();touchDialog=null;});
    }
    @Override public void onWindowFocusChanged(boolean focused) {
        if(!focused && controls!=null)controls.releaseAll();super.onWindowFocusChanged(focused);
    }
    @Override protected void onPause(){if(controls!=null)controls.releaseAll();super.onPause();}
    @Override protected void onDestroy() {
        if(touchDialog!=null)touchDialog.dismiss();
        if(controls!=null)controls.releaseAll();super.onDestroy();
    }
    @Override protected String[] getArguments() {
        return new String[] {"--data-root", GamePaths.root(this).getAbsolutePath()};
    }
}
