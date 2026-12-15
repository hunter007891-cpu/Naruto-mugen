//@category Port
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import java.nio.file.Files;
import java.nio.file.Path;

public class ExportPseudo extends GhidraScript {
    public void run() throws Exception {
        var decompiler = new DecompInterface();
        var options = new ghidra.app.decompiler.DecompileOptions();
        options.setMaxPayloadMBytes(64);
        options.setMaxInstructions(200000);
        decompiler.setOptions(options);
        int ok = 0, failed = 0;
        try (var out = Files.newBufferedWriter(Path.of(getScriptArgs()[0]))) {
            if (!decompiler.openProgram(currentProgram))
                throw new IllegalStateException(decompiler.getLastMessage());
            for (var fn : currentProgram.getFunctionManager().getFunctions(true)) {
                monitor.checkCancelled();
                if (getScriptArgs().length > 1 && !fn.getEntryPoint().toString().equalsIgnoreCase(getScriptArgs()[1])) continue;
                var result = decompiler.decompileFunction(fn, 180, monitor);
                out.write("\n/* " + fn.getEntryPoint() + " */\n");
                if (result.decompileCompleted() && result.getDecompiledFunction() != null) {
                    out.write(result.getDecompiledFunction().getC());
                    ok++;
                } else {
                    out.write("/* unavailable */\n");
                    println(fn.getEntryPoint() + " " + result.getErrorMessage());
                    failed++;
                }
            }
        } finally {
            decompiler.dispose();
        }
        println("Exported=" + ok + " failed=" + failed);
    }
}
