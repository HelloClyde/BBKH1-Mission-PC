package org.bbkh1.mission;

/** Real pointer aggregation and geometry checks, runnable without the Android framework. */
public final class TouchInputProbe {
    private static int checks;
    private static void check(boolean condition,String description) {
        ++checks;if(!condition)throw new AssertionError(description);
    }
    public static void main(String[] args) {
        TouchLayout layout=new TouchLayout(1280,720,0,0,0,0,100);
        TouchInputState state=new TouchInputState();
        check(!state.begin(99,640,150,layout) && !state.active(),"background passes through");
        check(state.begin(37,layout.stickX,layout.stickY-layout.stickRadius*.8f,layout),"stick captures pointer ID");
        check(state.mask()==TouchInputState.UP,"up direction");
        TouchLayout.Button attack=layout.buttons[0],skill=layout.buttons[1];
        check(state.begin(4,attack.x,attack.y,layout),"second finger attacks");
        check(state.mask()==(TouchInputState.UP|TouchInputState.ATTACK),"move and attack coexist");
        check(state.begin(11,attack.x,attack.y,layout),"two fingers can hold one action");
        state.end(4);check((state.mask()&TouchInputState.ATTACK)!=0,"one finger cannot release another");
        state.move(11,skill.x,skill.y,layout);
        check(state.mask()==(TouchInputState.UP|TouchInputState.SKILL),"sliding switches actions");
        state.move(11,640,150,layout);check(state.mask()==TouchInputState.UP,"leaving a button releases only that finger");
        state.move(37,layout.stickX+layout.stickRadius,layout.stickY+layout.stickRadius,layout);
        check(state.mask()==(TouchInputState.RIGHT|TouchInputState.DOWN),"diagonal movement");
        state.move(37,layout.stickX+1,layout.stickY+1,layout);check(state.mask()==0,"radial dead zone");
        state.clear();check(!state.active() && state.mask()==0 && state.stickDx==0,"cancel releases all");
        int[] expected={8,10,2,6,4,5,1,9};
        for(int i=0;i<8;++i)check(TouchInputState.direction((float)Math.cos(i*Math.PI/4)*50,(float)Math.sin(i*Math.PI/4)*50,46)==expected[i],"eight direction sector "+i);
        for(int[] dimensions:new int[][]{{640,360},{1280,720},{2400,1080},{960,540}})
            for(int size:new int[]{80,100,140}) {
                TouchLayout scaled=new TouchLayout(dimensions[0],dimensions[1],20,0,20,12,size);
                check(scaled.stickX-scaled.stickRadius>=20,"stick clears cutout");
                for(TouchLayout.Button button:scaled.buttons) {
                    check(scaled.buttonAt(button.x,button.y)==button.mask,"drawing and hit test agree");
                    check(button.x+button.radius<=dimensions[0]-20,"button clears right inset");
                    check(button.y+button.radius<dimensions[1]-12,"button clears bottom inset");
                }
            }
        String factory="[display]\nrender_width=1280\nrender_height=720\nfilter=nearest\n[assets]\ncache_mb=64\n";
        String hd="[display]\nrender_width=2560\nrender_height=1440\nfilter=linear\n[assets]\ncache_mb=256\n";
        String player=factory+"[gameplay]\nmap_view_percent=175\n[weather]\nmode=off\n";
        String upgraded=HdDefaults.upgrade(player,factory,hd);
        check(upgraded.contains("render_width=2560") && upgraded.contains("render_height=1440"),"upgrade factory render resolution");
        check(upgraded.contains("cache_mb=256") && upgraded.contains("map_view_percent=175") && upgraded.contains("mode=off"),"preserve player options");
        check(HdDefaults.upgrade(upgraded,factory,hd).equals(upgraded),"upgrade is idempotent");
        String custom=player.replace("render_width=1280","render_width=1920").replace("render_height=720","render_height=1080").replace("cache_mb=64","cache_mb=384");
        check(HdDefaults.upgrade(custom,factory,hd).equals(custom),"preserve custom resolution and cache");
        System.out.println("PASS "+checks+" touch pointer, layout and HD configuration upgrade checks");
    }
}
