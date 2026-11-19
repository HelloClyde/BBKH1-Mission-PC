import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class TypeMissionApis extends GhidraScript {
    private StructureDataType table(String name,int size,int[][] entries) throws Exception {
        StructureDataType t=new StructureDataType(name,size);
        for(int[] entry:entries) {
            int off=entry[0],n=entry[1];
            FunctionDefinitionDataType f=new FunctionDefinitionDataType(name+"_"+Integer.toHexString(off));
            f.setReturnType(UnsignedIntegerDataType.dataType);
            ParameterDefinition[] p=new ParameterDefinition[n];
            for(int i=0;i<n;i++)p[i]=new ParameterDefinitionImpl("argument"+i,UnsignedIntegerDataType.dataType,null);
            f.setArguments(p);t.replaceAtOffset(off,new PointerDataType(f,4),4,"api_"+Integer.toHexString(off),null);
        }
        return t;
    }
    private void global(long address,DataType type,String name) throws Exception {
        clearListing(toAddr(address),toAddr(address+3));createData(toAddr(address),new PointerDataType(type,4));
        createLabel(toAddr(address),name,true,SourceType.USER_DEFINED);
    }
    public void run() throws Exception {
        int[][] gui={{0x2b8,4},{0x6e0,0},{0x6a8,1},{0x84c,0},{0x850,0},{0x854,1},{0x858,3},{0x85c,0},
          {0x860,1},{0x864,1},{0x868,4},{0x86c,2},{0x870,1},{0x874,2},{0x878,3},{0x87c,3},{0x880,3},
          {0x884,1},{0x888,1},{0x88c,0},{0x890,2},{0x894,1},{0x898,0},{0x89c,1},{0x8a0,2},{0x8a8,8},
          {0x8bc,1},{0x8c0,5},{0x8c4,11},{0x8c8,12},{0x8dc,7},{0x8e0,7},{0x8e4,6},{0x8f4,2},{0x8f8,2},
          {0x8fc,2},{0x900,2},{0x904,2},{0x908,2},{0x90c,2},{0x910,4},{0x914,5},{0x91c,1},{0x924,1},
          {0x934,2},{0x938,2},{0x93c,2},{0x940,4},{0x944,3},{0x948,1},{0x94c,4},{0x98c,4},{0x990,1},{0x994,2},
          {0x998,2},{0x99c,1},{0x9a0,1},{0x9a4,1},{0x9bc,4},{0x9c0,3},{0x9c4,0},{0x9d8,1},{0x9dc,3},
          {0x9e8,3},{0x9f4,2},{0xaa4,2},{0xaa8,2},{0xad8,1},{0xadc,0}};
        int[][] sys={{0x40,1},{0x44,0},{0x50,1},{0x54,1},{0x58,1},{0x5c,4},{0x60,0},{0x64,0},{0x68,0},{0x8c,0},{0x90,0}};
        global(0x83c79394L,table("H1GuiApi",0xb00,gui),"h1_gui");
        global(0x83c79398L,table("H1SystemApi",0x100,sys),"h1_system");
        global(0x83c7939cL,table("H1FileApi",0x100,new int[][]{{0x48,2}}),"h1_files");
        global(0x83c79390L,table("H1ResourceApi",0x100,new int[][]{{0x94,2}}),"h1_resources");
        FunctionIterator fs=currentProgram.getFunctionManager().getFunctions(true);
        while(fs.hasNext()) {
            Function f=fs.next();
            if(f.getEntryPoint().getOffset()<0x83c00020L||f.getEntryPoint().getOffset()>=0x83c6a2d0L)continue;
            if(f.getReturnType().getLength()<=4)f.setReturnType(UnsignedIntegerDataType.dataType,SourceType.USER_DEFINED);
            if(f.getEntryPoint().getOffset()==0x83c681dcL)println("Return type before analysis: "+f.getPrototypeString(true,true)+" / "+f.getSignatureSource());
        }
        analyzeAll(currentProgram);
        Function sample=getFunctionAt(toAddr(0x83c681dcL));println("Return type after analysis: "+sample.getPrototypeString(true,true)+" / "+sample.getSignatureSource());
        println("Typed H1 APIs and explicit 32-bit ABI results");
    }
}
