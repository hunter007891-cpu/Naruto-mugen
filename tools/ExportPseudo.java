//@category Port
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import java.nio.file.Files;
import java.nio.file.Path;

public class ExportPseudo extends GhidraScript {
    public void run() throws Exception {
        var decompiler = new DecompInterface();
        int ok = 0, failed = 0;
        try (var out = Files.newBufferedWriter(Path.of(getScriptArgs()[0]))) {
            if (!decompiler.openProgram(currentProgram))
                throw new IllegalStateException(decompiler.getLastMessage());
            for (var fn : currentProgram.getFunctionManager().getFunctions(true)) {
                monitor.checkCancelled();
                var result = decompiler.decompileFunction(fn, 30, monitor);
                out.write("\n/* " + fn.getEntryPoint() + " */\n");
                if (result.decompileCompleted() && result.getDecompiledFunction() != null) {
                    out.write(result.getDecompiledFunction().getC());
                    ok++;
                } else {
                    out.write("/* unavailable */\n");
                    failed++;
                }
            }
        } finally {
            decompiler.dispose();
        }
        println("Exported=" + ok + " failed=" + failed);
    }
}
