// Exports the C pseudo-code of named functions (mangled symbols, one per line in the given file).
//   analyzeHeadless … -process libgame.so -noanalysis -postScript Exporter.java <list> <directory>
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;

import java.io.File;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.List;

public class Exporter extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        List<String> names = Files.readAllLines(new File(args[0]).toPath(), StandardCharsets.UTF_8);
        File folder = new File(args[1]);
        folder.mkdirs();
        // hints (optional): "F address name noreturn" and "S address" (tools/ghidra_hints.py)
        if (args.length > 2) {
            for (String line : Files.readAllLines(new File(args[2]).toPath(), StandardCharsets.UTF_8)) {
                String[] c = line.trim().split(" ");
                try {
                    Address adr = toAddr(Long.parseLong(c[1], 16));
                    if (c[0].equals("F")) {
                        Function g = getFunctionAt(adr);
                        if (g == null) {
                            g = createFunction(adr, c[2]);
                        } else {
                            g.setName(c[2], SourceType.USER_DEFINED);
                        }
                        if (g != null && c[3].equals("1")) {
                            g.setNoReturn(true);
                        }
                    } else if (c[0].equals("S")) {
                        createAsciiString(adr);
                    }
                } catch (Exception e) {
                    println("hint ignored: " + line + " (" + e.getMessage() + ")");
                }
            }
        }
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        for (String name : names) {
            name = name.trim();
            if (name.isEmpty()) {
                continue;
            }
            Function f = null;
            SymbolIterator it = currentProgram.getSymbolTable().getSymbols(name);
            while (it.hasNext() && f == null) {
                Symbol s = it.next();
                f = getFunctionAt(s.getAddress());
                if (f == null) {
                    f = createFunction(s.getAddress(), null);
                }
            }
            String output;
            if (f == null) {
                output = "// " + name + ": not found\n";
            } else {
                DecompileResults r = dec.decompileFunction(f, 120, monitor);
                output = r.decompileCompleted() ? r.getDecompiledFunction().getC()
                        : "// " + name + ": failed (" + r.getErrorMessage() + ")\n";
            }
            String file = name.length() > 200 ? name.substring(0, 200) + "_" + Integer.toHexString(name.hashCode()) : name;
            try (PrintWriter w = new PrintWriter(new File(folder, file + ".c"), StandardCharsets.UTF_8)) {
                w.print(output);
            }
        }
        dec.dispose();
    }
}
