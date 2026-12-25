/* SPDX-License-Identifier: LicenseRef-RenderLabels-Proprietary
 * Copyright (c) 2026 Daniel Frede (inetconnector.com). All rights reserved.
 * VrelonEDI 1.0 C-ABI Header (Windows x64 / Linux x64, x86, ARM64, ARMhf).
 */
#ifndef VRELONEDI_H
#define VRELONEDI_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

const char *vrelonedi_version(void);
const char *vrelonedi_last_error(void);
void vrelonedi_free_string(char *ptr);

int32_t vrelonedi_set_license_key(const char *key);
char *vrelonedi_license_status(void);

char *vrelonedi_validate(const uint8_t *data, size_t len);
char *vrelonedi_parse_edifact(const uint8_t *data, size_t len);
char *vrelonedi_validate_bdew(const uint8_t *data, size_t len, const char *effective_date);
char *vrelonedi_generate_contrl(const uint8_t *data, size_t len);
char *vrelonedi_generate_aperak(const uint8_t *data, size_t len);
char *vrelonedi_to_vreloninvoice_json(const uint8_t *data, size_t len);

/* --- Stateful EDI Session, Properties & 5 Native Events --- */
#define CEDI_EVT_SEGMENT_ADDING       1u
#define CEDI_EVT_SEGMENT_ADDED        2u
#define CEDI_EVT_PROPERTY_CHANGED     3u
#define CEDI_EVT_VALIDATION_COMPLETED 4u
#define CEDI_EVT_BEFORE_SERIALIZE     5u

typedef int32_t (*VrelonEdiEventCallback)(uint64_t handle, uint32_t event_type, const char *payload_json, void *user_data);

uint64_t vrelonedi_session_new(void);
int32_t  vrelonedi_session_close(uint64_t handle);
int32_t  vrelonedi_session_set_event_callback(uint64_t handle, VrelonEdiEventCallback cb, void *user_data);
int32_t  vrelonedi_session_set_property(uint64_t handle, const char *key, const char *value);
int32_t  vrelonedi_session_add_segment(uint64_t handle, const char *segment);
char    *vrelonedi_session_to_edifact(uint64_t handle);

#ifdef __cplusplus
}
#endif

#endif /* VRELONEDI_H */
