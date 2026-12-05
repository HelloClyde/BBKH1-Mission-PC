package org.bbkh1.mission;

import java.util.HashMap;
import java.util.Map;

/** Each pointer owns its state; lifting one finger cannot release another finger's action. */
final class TouchInputState {
    static final int UP=1,DOWN=2,LEFT=4,RIGHT=8,ATTACK=16,SKILL=32,CONFIRM=64,BACK=128,MAP=256;
    private final Map<Integer,Integer> pointers=new HashMap<>();
    private int stickPointer=-1;
    float stickDx,stickDy;

    boolean begin(int id,float x,float y,TouchLayout layout) {
        if(pointers.containsKey(id))return false;
        if(stickPointer==-1 && layout.onStick(x,y)) {
            stickPointer=id;pointers.put(id,0);move(id,x,y,layout);return true;
        }
        int button=layout.buttonAt(x,y);
        if(button==0)return false;
        pointers.put(id,button);return true;
    }
    void move(int id,float x,float y,TouchLayout layout) {
        if(!pointers.containsKey(id))return;
        if(id==stickPointer) {
            stickDx=x-layout.stickX;stickDy=y-layout.stickY;
            pointers.put(id,direction(stickDx,stickDy,layout.stickRadius));
        } else pointers.put(id,layout.buttonAt(x,y));
    }
    void end(int id) {
        pointers.remove(id);
        if(id==stickPointer){stickPointer=-1;stickDx=stickDy=0;}
    }
    void clear(){pointers.clear();stickPointer=-1;stickDx=stickDy=0;}
    boolean active(){return !pointers.isEmpty();}
    int mask(){int result=0;for(int value:pointers.values())result|=value;return result;}
    /** A radial dead zone and eight sectors allow deliberate diagonal movement. */
    static int direction(float dx,float dy,float radius) {
        if(radius<=0 || dx*dx+dy*dy<radius*radius*.22f*.22f)return 0;
        int result=0;
        if(Math.abs(dx)>Math.abs(dy)*.41421356f)result|=dx<0?LEFT:RIGHT;
        if(Math.abs(dy)>Math.abs(dx)*.41421356f)result|=dy<0?UP:DOWN;
        return result;
    }
}
