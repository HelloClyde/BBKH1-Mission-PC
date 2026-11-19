import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.pcode.JumpTable;
import ghidra.program.model.symbol.*;
import java.util.*;

/* Commit recovered word-pair return types and local switch destinations.
 * This only changes the offline analysis; the generated executable uses C
 * calls and structured branches, never instruction or program-counter loops. */
public class RefineNativeRecovery extends GhidraScript {
    public void run() throws Exception {
        Set<Long> calls=new HashSet<>();calls.add(0x83c00020L);
        for(long a=0x83c00020L;a<0x83c6a2d0L;a+=4){
            int w=getInt(toAddr(a));
            if((w>>>26)==3)calls.add(0x80000000L|((w&0x3ffffffL)<<2));
        }
        List<Function> duplicates=new ArrayList<>();
        FunctionIterator it=currentProgram.getFunctionManager().getFunctions(true);
        while(it.hasNext()){
            Function f=it.next();long a=f.getEntryPoint().getOffset();
            if(a<0x83c00020L||a>=0x83c6a2d0L||calls.contains(a))continue;
            for(long d=4;d<=16;d+=4)if(calls.contains(a-d)){
                duplicates.add(f);break;
            }
            if(f.getName().equals("caseD_10"))duplicates.add(f);
        }
        for(Function f:duplicates)currentProgram.getFunctionManager().removeFunction(f.getEntryPoint());
        for(long a:new long[]{0x83c519d0L,0x83c545a0L,0x83c62514L,0x83c68920L,
            0x83c68ce0L,0x83c68d48L,0x83c68dc0L,0x83c69150L,0x83c696e0L,
            0x83c698b0L,0x83c69900L}){
            Function f=getFunctionAt(toAddr(a));
            f.setReturnType(UnsignedLongLongDataType.dataType,SourceType.USER_DEFINED);
        }
        long[][] tables={
            {0x83c0e1ccL,0x83c0e338L,0x83c6a4b0L,8},
            {0x83c142e8L,0x83c14794L,0x83c6a670L,8},
            {0x83c18844L,0x83c18c50L,0x83c6a778L,8},
            {0x83c1ad88L,0x83c1bf34L,0x83c6a808L,35},
            {0x83c23f10L,0x83c244dcL,0x83c6baacL,8},
            {0x83c42d24L,0x83c4334cL,0x83c6c494L,8}
        };
        for(long[] t:tables){
            Function f=getFunctionAt(toAddr(t[0]));
            ArrayList<Address> targets=new ArrayList<>();
            for(int n=0;n<t[3];n++){
                Address dst=toAddr(Integer.toUnsignedLong(getInt(toAddr(t[2]+n*4))));
                targets.add(dst);disassemble(dst);
                currentProgram.getReferenceManager().addMemoryReference(toAddr(t[1]),dst,RefType.COMPUTED_JUMP,SourceType.USER_DEFINED,0);
            }
            CreateFunctionCmd.fixupFunctionBody(currentProgram,f,monitor);
            new JumpTable(toAddr(t[1]),targets,true,0).writeOverride(f);
        }
        it=currentProgram.getFunctionManager().getFunctions(true);
        while(it.hasNext()){
            Function f=it.next();long a=f.getEntryPoint().getOffset();
            if(a>=0x83c00020L&&a<0x83c6a2d0L)CreateFunctionCmd.fixupFunctionBody(currentProgram,f,monitor);
        }
        println("Removed "+duplicates.size()+" overlapping prologue functions; restored word-pair returns and switch targets");
    }
}
