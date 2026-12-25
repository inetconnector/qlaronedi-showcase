#include <stdio.h>
#include <string.h>
#include "vrelonedi.h"

int main(void) {
    const char* edi = "UNA:+.? 'UNB+UNOC:3+4012345000009:14+4098765000001:14+261215:1030+00000001'UNH+1+DESADV:D:96A:UN:EAN005'BGM+351+DESADV-2026-001+9'UNT+3+1'UNZ+1+00000001'";
    printf("VrelonEDI v%s\n", vrelonedi_version());
    char* parsed = vrelonedi_parse_edifact((const uint8_t*)edi, strlen(edi));
    char* contrl = vrelonedi_generate_contrl((const uint8_t*)edi, strlen(edi));
    if (parsed) { printf("Parsed JSON: %s\n", parsed); vrelonedi_free_string(parsed); }
    if (contrl) { printf("CONTRL Ack: %s\n", contrl); vrelonedi_free_string(contrl); }
    return 0;
}
