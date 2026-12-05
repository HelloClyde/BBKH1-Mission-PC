package org.bbkh1.mission;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.os.Build;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowInsets;

/** Transparent areas pass through to SDL; captured controls support multiple fingers. */
final class TouchControlsView extends View {
    interface Sink {boolean send(int mask);}
    private final TouchInputState state=new TouchInputState();
    private final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Sink sink;
    private TouchOptions options;
    private TouchLayout layout;
    private int lastSent;

    TouchControlsView(Context context,TouchOptions options,Sink sink) {
        super(context);this.options=options;this.sink=sink;
        setId(R.id.touch_controls_overlay);setContentDescription("虚拟摇杆和操作按键");
        setFocusable(false);paint.setTypeface(Typeface.create("serif",Typeface.BOLD));
        setVisibility(options.mode==TouchOptions.VIRTUAL?VISIBLE:GONE);
        setOnApplyWindowInsetsListener((view,insets)->{rebuildLayout();return insets;});
    }
    void apply(TouchOptions value) {
        releaseAll();options=value;setVisibility(value.mode==TouchOptions.VIRTUAL?VISIBLE:GONE);
        rebuildLayout();invalidate();
    }
    TouchLayout controlsLayout(){return layout;}
    /** Send zero even when the UI thought it was already released, including focus transitions. */
    void releaseAll(){state.clear();sink.send(0);lastSent=0;invalidate();}
    @Override protected void onSizeChanged(int width,int height,int oldWidth,int oldHeight) {
        super.onSizeChanged(width,height,oldWidth,oldHeight);releaseAll();rebuildLayout();
    }
    private void rebuildLayout() {
        int left=0,top=0,right=0,bottom=0;
        WindowInsets insets=getRootWindowInsets();
        if(insets!=null) {
            left=insets.getSystemWindowInsetLeft();top=insets.getSystemWindowInsetTop();
            right=insets.getSystemWindowInsetRight();bottom=insets.getSystemWindowInsetBottom();
            if(Build.VERSION.SDK_INT>=28 && insets.getDisplayCutout()!=null) {
                left=Math.max(left,insets.getDisplayCutout().getSafeInsetLeft());
                right=Math.max(right,insets.getDisplayCutout().getSafeInsetRight());
                top=Math.max(top,insets.getDisplayCutout().getSafeInsetTop());
                bottom=Math.max(bottom,insets.getDisplayCutout().getSafeInsetBottom());
            }
        }
        layout=new TouchLayout(getWidth(),getHeight(),left,top,right,bottom,options.size);
    }
    @Override public boolean onTouchEvent(MotionEvent event) {
        if(options.mode!=TouchOptions.VIRTUAL || layout==null)return false;
        boolean owned=state.active();int action=event.getActionMasked(),index=event.getActionIndex();
        if(action==MotionEvent.ACTION_DOWN || action==MotionEvent.ACTION_POINTER_DOWN) {
            owned|=state.begin(event.getPointerId(index),event.getX(index),event.getY(index),layout);
        } else if(action==MotionEvent.ACTION_MOVE) {
            for(int i=0;i<event.getPointerCount();++i)
                state.move(event.getPointerId(i),event.getX(i),event.getY(i),layout);
        } else if(action==MotionEvent.ACTION_UP || action==MotionEvent.ACTION_POINTER_UP) {
            state.end(event.getPointerId(index));
        } else if(action==MotionEvent.ACTION_CANCEL)state.clear();
        if(!owned)return false;
        int mask=state.mask();if(mask!=lastSent && sink.send(mask))lastSent=mask;
        invalidate();return true;
    }
    @Override protected void onDetachedFromWindow(){releaseAll();super.onDetachedFromWindow();}

    /** Match the game's dark brown and antique-gold palette without adding image textures. */
    private void circle(Canvas canvas,float x,float y,float radius,boolean pressed) {
        int alpha=options.opacity*255/100;
        paint.setStyle(Paint.Style.FILL);paint.setColor(pressed?0xff725020:0xff24190f);paint.setAlpha(alpha);
        canvas.drawCircle(x,y,radius,paint);
        paint.setStyle(Paint.Style.STROKE);paint.setStrokeWidth(Math.max(1,layout.unit*1.7f));
        paint.setColor(pressed?0xffffdf88:0xffc49a4e);paint.setAlpha(Math.min(255,alpha+55));
        canvas.drawCircle(x,y,radius,paint);paint.setStrokeWidth(Math.max(1,layout.unit*.6f));
        canvas.drawCircle(x,y,radius-layout.unit*3,paint);paint.setStyle(Paint.Style.FILL);
    }
    @Override protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);if(layout==null || options.mode!=TouchOptions.VIRTUAL)return;
        float x=layout.stickX,y=layout.stickY,r=layout.stickRadius;
        circle(canvas,x,y,r,state.active() && (state.mask()&15)!=0);
        paint.setColor(0xffd8b46b);paint.setAlpha(options.opacity*255/100);paint.setStrokeWidth(layout.unit*1.3f);
        for(int i=0;i<8;++i) {
            double angle=i*Math.PI/4;
            canvas.drawLine(x+(float)Math.cos(angle)*r*.78f,y+(float)Math.sin(angle)*r*.78f,
                x+(float)Math.cos(angle)*r*.9f,y+(float)Math.sin(angle)*r*.9f,paint);
        }
        float length=(float)Math.hypot(state.stickDx,state.stickDy);
        float limit=r*.55f,factor=length>limit?limit/length:1;
        circle(canvas,x+state.stickDx*factor,y+state.stickDy*factor,r*.38f,(state.mask()&15)!=0);
        for(TouchLayout.Button button:layout.buttons) {
            circle(canvas,button.x,button.y,button.radius,(state.mask()&button.mask)!=0);
            paint.setColor(0xffffe3a0);paint.setAlpha(Math.min(255,options.opacity*255/100+65));
            paint.setTextAlign(Paint.Align.CENTER);paint.setTextSize(button.radius*.51f);
            canvas.drawText(button.label,button.x,button.y-(paint.ascent()+paint.descent())/2,paint);
        }
    }
}
