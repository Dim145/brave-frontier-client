// Pre-script of the analysis: disables the slowest analyzers, useless for reading a named function.
import ghidra.app.script.GhidraScript;

public class AnalysisSettings extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] disabled = {
            "Decompiler Parameter ID", "Aggressive Instruction Finder", "Condense Filler Bytes",
            "Embedded Media", "Non-Returning Functions - Discovered", "Create Address Tables",
            "Variadic Function Signature Override", "GCC Exception Handlers",
        };
        for (String name : disabled) {
            try {
                setAnalysisOption(currentProgram, name, "false");
            } catch (Exception absent) {
                println("analyzer missing: " + name);
            }
        }
    }
}
