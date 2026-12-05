package org.bbkh1.mission;

import java.util.HashMap;
import java.util.Map;

/** Upgrade factory graphics defaults without discarding unrelated player settings. */
final class HdDefaults {
    private static Map<String,String> values(String text) {
        Map<String,String> result=new HashMap<>();String section="";
        for(String raw:text.replace("\r","").split("\n")) {
            String line=raw.trim();if(line.startsWith("[") && line.endsWith("]"))section=line.substring(1,line.length()-1);
            else if(!line.startsWith("#") && !line.startsWith(";")) {
                int equals=line.indexOf('=');if(equals>0)result.put(section+"/"+line.substring(0,equals).trim(),line.substring(equals+1).trim());
            }
        }
        return result;
    }
    static String upgrade(String current,String original,String hd) {
        Map<String,String> old=values(original),next=values(hd),actual=values(current),changes=new HashMap<>();
        if(old.get("display/render_width")!=null && old.get("display/render_height")!=null && old.get("display/render_width").equals(actual.get("display/render_width")) &&
           old.get("display/render_height").equals(actual.get("display/render_height"))) {
            for(String key:new String[]{"display/render_width","display/render_height","display/filter"})
                if(next.containsKey(key))changes.put(key,next.get(key));
        }
        if(old.get("assets/cache_mb")!=null && old.get("assets/cache_mb").equals(actual.get("assets/cache_mb")))
            changes.put("assets/cache_mb",next.get("assets/cache_mb"));
        if(changes.isEmpty())return current;
        StringBuilder result=new StringBuilder();String section="";
        String[] lines=current.replace("\r","").split("\n",-1);
        for(int i=0;i<lines.length;++i) {
            String line=lines[i],trimmed=line.trim();
            if(trimmed.startsWith("[") && trimmed.endsWith("]"))section=trimmed.substring(1,trimmed.length()-1);
            int equals=trimmed.indexOf('=');String key=equals>0?section+"/"+trimmed.substring(0,equals).trim():"";
            if(changes.containsKey(key))line=trimmed.substring(0,equals).trim()+"="+changes.get(key);
            result.append(line);if(i+1<lines.length)result.append('\n');
        }
        return result.toString();
    }
}
