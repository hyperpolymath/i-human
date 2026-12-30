/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) Jonathan D.A. Jewell <j.d.a.jewell@open.ac.uk> */
/*
 * i_human.h — C ABI for the i-human Zig FFI (ffi/zig/src/main.zig).
 *
 * Hand-maintained to match that file's `export fn` surface; keep the
 * two in step. This is scaffold: the operations are placeholders, not
 * a working CAPTCHA-risk audit.
 */
#ifndef I_HUMAN_H
#define I_HUMAN_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opaque library handle. */
typedef struct i_human_handle i_human_handle;

/* Result codes (match the Zig `Result` enum and the Idris2 ABI). */
typedef enum {
    I_HUMAN_OK = 0,
    I_HUMAN_ERROR = 1,
    I_HUMAN_INVALID_PARAM = 2,
    I_HUMAN_OUT_OF_MEMORY = 3,
    I_HUMAN_NULL_POINTER = 4
} i_human_result;

/* Callback type: (user_data, event) -> status. */
typedef uint32_t (*i_human_callback)(uint64_t user_data, uint32_t event);

/* Lifecycle. i_human_init returns NULL on failure. */
i_human_handle *i_human_init(void);
void i_human_free(i_human_handle *handle);
uint32_t i_human_is_initialized(const i_human_handle *handle);

/* Placeholder operations. */
i_human_result i_human_process(i_human_handle *handle, uint32_t input);
i_human_result i_human_process_array(i_human_handle *handle,
                                     const unsigned char *buffer,
                                     uint32_t len);
i_human_result i_human_register_callback(i_human_handle *handle,
                                         i_human_callback callback);

/* Strings: i_human_get_string / i_human_last_error results are
 * caller-owned and freed with i_human_free_string. Version and
 * build-info strings are static; do not free them. */
const char *i_human_get_string(i_human_handle *handle);
void i_human_free_string(const char *str);
const char *i_human_last_error(void);
const char *i_human_version(void);
const char *i_human_build_info(void);

#ifdef __cplusplus
}
#endif

#endif /* I_HUMAN_H */
