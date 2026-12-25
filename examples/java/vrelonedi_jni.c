#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>

extern const char* vrelonedi_version(void);
extern uint64_t vrelonedi_session_new(void);
extern int vrelonedi_session_close(uint64_t);
extern int vrelonedi_session_set_property(uint64_t, const char*, const char*);
extern int vrelonedi_session_set_event_callback(uint64_t, int (*cb)(uint64_t, uint32_t, const char*, void*), void*);
extern int vrelonedi_session_add_segment(uint64_t, const char*);

static int g_events = 0;
static int on_ev(uint64_t h, uint32_t ev, const char* p, void* u) { (void)h;(void)ev;(void)p;(void)u; g_events++; return 0; }

JNIEXPORT jstring JNICALL Java_VrelonEdiSdk_nativeSelfTest(JNIEnv* env, jclass cls) {
    (void)cls;
    g_events = 0;
    const char* ver = vrelonedi_version();
    uint64_t h = vrelonedi_session_new();
    vrelonedi_session_set_event_callback(h, on_ev, NULL);
    vrelonedi_session_set_property(h, "sender_id", "SENDER01");
    vrelonedi_session_add_segment(h, "BGM+380+INV-2026+9");
    vrelonedi_session_close(h);
    char buf[256];
    snprintf(buf, sizeof(buf), "JAVA_OK ver=%s events=%d", ver ? ver : "?", g_events);
    return (*env)->NewStringUTF(env, buf);
}
