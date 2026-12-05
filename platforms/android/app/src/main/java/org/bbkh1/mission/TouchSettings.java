package org.bbkh1.mission;

import android.app.AlertDialog;
import android.content.Context;
import android.view.ContextThemeWrapper;
import android.view.View;
import android.widget.LinearLayout;
import android.widget.RadioButton;
import android.widget.RadioGroup;
import android.widget.SeekBar;
import android.widget.ScrollView;
import android.widget.TextView;

/** A discoverable in-game setting with explicit apply/cancel and persistent preferences. */
final class TouchSettings {
    interface Listener {void apply(TouchOptions options);}
    static AlertDialog show(Context activity,TouchOptions value,Listener listener) {
        Context context=new ContextThemeWrapper(activity,R.style.MissionTouchDialog);
        int padding=Math.round(20*context.getResources().getDisplayMetrics().density);
        LinearLayout content=new LinearLayout(context);content.setOrientation(LinearLayout.VERTICAL);
        content.setPadding(padding,0,padding,padding/2);
        RadioGroup modes=new RadioGroup(context);modes.setId(R.id.touch_mode_group);
        RadioButton click=new RadioButton(context);click.setId(R.id.touch_mode_click);click.setText("点击操作");
        RadioButton virtual=new RadioButton(context);virtual.setId(R.id.touch_mode_virtual);virtual.setText("虚拟摇杆＋按键");
        modes.addView(click);modes.addView(virtual);modes.check(value.mode==TouchOptions.VIRTUAL?virtual.getId():click.getId());
        content.addView(modes);
        TextView hint=new TextView(context);hint.setText("虚拟按键模式也可点击地图；两种方式均支持外接手柄。");
        hint.setTextSize(13);hint.setPadding(0,padding/2,0,padding/2);content.addView(hint);
        TextView sizeLabel=new TextView(context);content.addView(sizeLabel);
        SeekBar size=new SeekBar(context);size.setId(R.id.touch_size);size.setMax(6);size.setProgress((value.size-80)/10);content.addView(size);
        TextView opacityLabel=new TextView(context);content.addView(opacityLabel);
        SeekBar opacity=new SeekBar(context);opacity.setId(R.id.touch_opacity);opacity.setMax(13);opacity.setProgress((value.opacity-25)/5);content.addView(opacity);
        Runnable labels=()->{sizeLabel.setText("按键大小："+(80+size.getProgress()*10)+"%");opacityLabel.setText("透明度："+(25+opacity.getProgress()*5)+"%");};
        SeekBar.OnSeekBarChangeListener changes=new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar bar,int progress,boolean user){labels.run();}
            public void onStartTrackingTouch(SeekBar bar){}
            public void onStopTrackingTouch(SeekBar bar){}
        };
        size.setOnSeekBarChangeListener(changes);opacity.setOnSeekBarChangeListener(changes);labels.run();
        Runnable enable=()->{
            boolean enabled=modes.getCheckedRadioButtonId()==R.id.touch_mode_virtual;
            size.setEnabled(enabled);opacity.setEnabled(enabled);sizeLabel.setAlpha(enabled?1f:.45f);opacityLabel.setAlpha(enabled?1f:.45f);
        };
        modes.setOnCheckedChangeListener((group,checked)->enable.run());enable.run();
        ScrollView scroll=new ScrollView(context);scroll.addView(content);
        return new AlertDialog.Builder(context).setTitle("触控设置").setView(scroll)
            .setNegativeButton("取消",null).setPositiveButton("确定",(dialog,which)->{
                TouchOptions selected=new TouchOptions(modes.getCheckedRadioButtonId()==R.id.touch_mode_virtual?TouchOptions.VIRTUAL:TouchOptions.CLICK,
                    80+size.getProgress()*10,25+opacity.getProgress()*5);
                selected.save(activity);listener.apply(selected);
            }).show();
    }
}
