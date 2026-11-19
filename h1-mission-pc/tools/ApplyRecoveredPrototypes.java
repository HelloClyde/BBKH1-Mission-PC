import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;
public class ApplyRecoveredPrototypes extends GhidraScript {
    private DataType type(String s) {
        int pointers=s.length()-s.replace("*","").length();s=s.replace("*","").trim();DataType t;
        switch(s) {
        case "void":t=VoidDataType.dataType;break;
        case "char":t=CharDataType.dataType;break;
        case "byte":case "undefined":case "undefined1":t=UnsignedCharDataType.dataType;break;
        case "short":t=ShortDataType.dataType;break;
        case "ushort":case "undefined2":t=UnsignedShortDataType.dataType;break;
        case "int":t=IntegerDataType.dataType;break;
        case "longlong":t=LongLongDataType.dataType;break;
        case "ulonglong":case "undefined8":t=UnsignedLongLongDataType.dataType;break;
        case "float":t=FloatDataType.dataType;break;
        case "double":t=DoubleDataType.dataType;break;
        default:t=UnsignedIntegerDataType.dataType;
        }
        while(pointers-->0)t=new PointerDataType(t,4);return t;
    }
    public void run() throws Exception {
        String model=currentProgram.getCompilerSpec().getDefaultCallingConvention().getName();
        Pattern p=Pattern.compile("(.*?)\\s+(FUN_([0-9a-f]+))\\((.*?)\\);+");int count=0;
        for(String line:Files.readAllLines(Path.of(getScriptArgs()[0]))) {
            Matcher m=p.matcher(line.trim());if(!m.matches())continue;
            Function f=getFunctionAt(toAddr(Long.parseLong(m.group(3),16)));if(f==null)continue;
            List<Parameter> args=new ArrayList<>();
            if(!m.group(4).equals("void"))for(String part:m.group(4).split(",")) {
                Matcher parameter=Pattern.compile("(.*?)\\s*(param_[0-9]+)$").matcher(part.trim());
                if(!parameter.matches())throw new Exception("Cannot parse parameter: "+part);
                args.add(new ParameterImpl(parameter.group(2),type(parameter.group(1)),currentProgram));
            }
            DataType result=type(m.group(1));if(result instanceof VoidDataType)result=UnsignedIntegerDataType.dataType;
            f.updateFunction(model,new ReturnParameterImpl(result,currentProgram),args,Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS,true,SourceType.USER_DEFINED);count++;
        }
        println("Applied "+count+" complete recovered signatures with ABI "+model);
    }
}
