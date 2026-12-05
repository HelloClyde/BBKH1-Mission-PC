package org.bbkh1.mission;

/** Screen-space controls shared by hit testing and drawing, independent of texture resolution. */
final class TouchLayout {
    static final class Button {
        final int mask; final String label; final float x,y,radius;
        Button(int mask,String label,float x,float y,float radius) {
            this.mask=mask;this.label=label;this.x=x;this.y=y;this.radius=radius;
        }
        boolean contains(float px,float py) {
            return (px-x)*(px-x)+(py-y)*(py-y)<=radius*radius;
        }
    }
    final float unit,stickX,stickY,stickRadius;
    final Button[] buttons;
    TouchLayout(int width,int height,int left,int top,int right,int bottom,int sizePercent) {
        float w=Math.max(1,width-left-right),h=Math.max(1,height-top-bottom);
        unit=Math.min(w/720f,h/405f);
        float scale=Math.max(80,Math.min(140,sizePercent))/100f;
        stickX=left+82*unit;stickY=top+h-102*unit;stickRadius=46*unit*scale;
        buttons=new Button[] {
            new Button(TouchInputState.ATTACK,"攻击",left+w-66*unit,top+h-94*unit,32*unit*scale),
            new Button(TouchInputState.SKILL,"技能",left+w-154*unit,top+h-94*unit,25*unit*scale),
            new Button(TouchInputState.CONFIRM,"确认",left+w-66*unit,top+h-170*unit,24*unit*scale),
            new Button(TouchInputState.BACK,"返回",left+w-154*unit,top+h-163*unit,22*unit*scale),
            new Button(TouchInputState.MAP,"地图",left+w-224*unit,top+h-144*unit,19*unit*scale)
        };
    }
    boolean onStick(float x,float y) {
        return (x-stickX)*(x-stickX)+(y-stickY)*(y-stickY)<=stickRadius*stickRadius;
    }
    int buttonAt(float x,float y) {
        for(Button button:buttons)if(button.contains(x,y))return button.mask;
        return 0;
    }
}
