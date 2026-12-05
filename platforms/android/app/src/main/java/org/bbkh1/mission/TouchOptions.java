package org.bbkh1.mission;

import android.content.Context;
import android.content.SharedPreferences;

/** Touch preferences belong to the app, so asset updates and game saves cannot overwrite them. */
final class TouchOptions {
    static final String PREFERENCES="touch-controls";
    static final int CLICK=0,VIRTUAL=1;
    final int mode,size,opacity;
    TouchOptions(int mode,int size,int opacity) {
        this.mode=mode==VIRTUAL?VIRTUAL:CLICK;
        this.size=Math.max(80,Math.min(140,size));this.opacity=Math.max(25,Math.min(90,opacity));
    }
    static TouchOptions load(Context context) {
        SharedPreferences p=context.getSharedPreferences(PREFERENCES,Context.MODE_PRIVATE);
        return new TouchOptions(integer(p,"mode",CLICK),integer(p,"size",100),integer(p,"opacity",60));
    }
    private static int integer(SharedPreferences p,String key,int fallback) {
        try{return p.getInt(key,fallback);}catch(ClassCastException invalid){return fallback;}
    }
    void save(Context context) {
        context.getSharedPreferences(PREFERENCES,Context.MODE_PRIVATE).edit()
            .putInt("mode",mode).putInt("size",size).putInt("opacity",opacity).apply();
    }
}
