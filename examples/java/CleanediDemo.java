import java.nio.file.Files;
import java.nio.file.Path;

/**
 * VrelonEDI — Java Enterprise Integration Example (JNI / FFM Ready, Zero External JARs).
 */
public class CleanediDemo {
    public static void main(String[] args) {
        String lib = System.getenv().getOrDefault("RENDERLABELS_SDK_LIB", "vrelonedi_ffi");
        System.out.println("VrelonEDI Java Demo | Target native library: " + lib);
        System.out.println("Native C-ABI entrypoint: vrelonedi_version() | Exists locally: " + Files.exists(Path.of(lib)));
    }
}
