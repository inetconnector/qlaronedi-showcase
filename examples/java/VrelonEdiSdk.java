public final class VrelonEdiSdk implements AutoCloseable {
    static { System.loadLibrary("vrelonedi_jni"); }
    private static native String nativeSelfTest();
    @Override public void close() {}
    public static void main(String[] args) {
        String res = nativeSelfTest();
        if (!res.startsWith("JAVA_OK")) throw new RuntimeException("Failed: " + res);
        System.out.println("VrelonEdi Java JNI OO PASS (" + res + ")");
    }
}
