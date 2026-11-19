import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;
import ghidra.program.model.pcode.HighSymbol;

/* Recover native C function boundaries and structured control flow. The output
 * is an analysis intermediate, not a replacement engine until validated. */
public class RecoverMission extends GhidraScript {
    public void run() throws Exception {
        long start=0x83c00020L,end=0x83c6a2d0L;
        if(currentProgram.getMemory().getBlock(toAddr(0x83c00000L))==null)
            currentProgram.getMemory().createUninitializedBlock("loader_prefix",toAddr(0x83c00000L),32,false);
        if(currentProgram.getMemory().getBlock(toAddr(0x83c79394L))==null)
            currentProgram.getMemory().createUninitializedBlock("game_bss",toAddr(0x83c79394L),0x83ce0000L-0x83c79394L,false);
        if(getScriptArgs().length<2) {
        TreeSet<Long> seeds=new TreeSet<>();seeds.add(start);
        for(long a=start;a<end;a+=4) {
            int w=getInt(toAddr(a));
            if((w>>>26)==3) {
                long target=((a+4)&0xf0000000L)|((w&0x3ffffffL)<<2);
                if(target>=start&&target<end)seeds.add(target);
            }
            if((w&0xffff0000)==0x27bd0000&&(short)w<0)seeds.add(a);
        }
        for(long a:seeds) {disassemble(toAddr(a));if(getFunctionAt(toAddr(a))==null)createFunction(toAddr(a),null);}
        analyzeAll(currentProgram);
        }
        File out=new File(getScriptArgs()[0]);out.mkdirs();
        DecompInterface di=new DecompInterface();di.openProgram(currentProgram);
        PrintWriter prototypes=new PrintWriter(new File(out,"prototypes.h"));
        PrintWriter catalog=new PrintWriter(new File(out,"functions.tsv"));
        PrintWriter globals=new PrintWriter(new File(out,"globals.tsv"));
        Set<String> knownGlobals=new HashSet<>();
        int count=0,failed=0;
        FunctionIterator it=currentProgram.getFunctionManager().getFunctions(true);
        while(it.hasNext()) {
            Function f=it.next();long a=f.getEntryPoint().getOffset();if(a<start||a>=end)continue;
            DecompileResults r=di.decompileFunction(f,30,monitor);
            if(r.decompileCompleted()) {
                DecompiledFunction d=r.getDecompiledFunction();
                PrintWriter c=new PrintWriter(new File(out,f.getName()+".c"));c.println(d.getC());c.close();
                prototypes.println(d.getSignature()+";");
                catalog.printf("%08x\t%s\t%d\n",a,f.getName(),f.getBody().getNumAddresses());count++;
                Iterator<HighSymbol> gs=r.getHighFunction().getGlobalSymbolMap().getSymbols();
                while(gs.hasNext()) {
                    HighSymbol g=gs.next();
                    if(!knownGlobals.add(g.getName()))continue;
                    globals.printf("%s\t%s\t%d\t%s\n",g.getName(),g.getStorage().getMinAddress(),g.getSize(),g.getDataType().getName());
                }
            } else {failed++;catalog.printf("%08x\tFAILED\t%s\n",a,r.getErrorMessage());}
            if(count%100==0){prototypes.flush();catalog.flush();}
        }
        prototypes.close();catalog.close();globals.close();di.dispose();
        println("Recovered "+count+" functions; failed "+failed);
    }
}
