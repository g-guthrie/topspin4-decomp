/*
 * Engine core (q5s eng): self-relative XData array find by 32-bit key.
 *
 * Each function walks a Ts4RelArray (offset relative to the header, count) of fixed-size records,
 * calls the record's key getter (an out-of-line accessor returning a pointer to the key word, ICF-folded
 * in the original: `return this` (folded into the empty ts4_noop_881B3360), `this + 0x50`, ...) and returns the first record whose key equals *key,
 * or 0.
 *
 * Codegen: the original hoists count, offset and *key out of the loop although the getter is an opaque
 * call; reading the header through a restrict-qualified alias and taking the key as restrict gives the
 * same late loop-invariant hoist (the self + (i * size + offset) add stays in the loop).
 */
#include "include/ts4/ts4.h"

#define Q5S_RELARR_KEY_FIND(name, size, getter)                                        \
    char *getter(char *record);                                                        \
    void *name(Ts4RelArray *self, const unsigned int *__restrict key)                  \
    {                                                                                  \
        const Ts4RelArray *__restrict h = self;                                        \
        void *found = 0;                                                               \
        int i;                                                                         \
        for (i = 0; i < h->count; i++) {                                               \
            char *rec = (char *)self + (i * (size) + h->offset);                       \
            if (*(unsigned int *)getter(rec) == *key) {                                \
                found = rec;                                                           \
                break;                                                                 \
            }                                                                          \
        }                                                                              \
        return found;                                                                  \
    }

/* Swing_DLL.xex 0x8826C400: 8-byte records, key at +0 */
Q5S_RELARR_KEY_FIND(ts4_relarr8_find_key_8826C400, 0x8, ts4_noop_881B3360)
/* Swing_DLL.xex 0x8826C478: 0x54-byte records, key at +0x50 */
Q5S_RELARR_KEY_FIND(ts4_relarr54_find_key_8826C478, 0x54, ts4_this_plus_80_88273618)
/* Swing_DLL.xex 0x8826C4F0: 0x30-byte records, key at +0x28 */
Q5S_RELARR_KEY_FIND(ts4_relarr30_find_key_8826C4F0, 0x30, ts4_this_plus_28_88273610)
/* Swing_DLL.xex 0x8826CC60: 0xA0-byte records */
Q5S_RELARR_KEY_FIND(ts4_relarrA0_find_key_8826CC60, 0xA0, ts4_fn_88273608)
/* Swing_DLL.xex 0x8826CCD8: 0x3C-byte records, key at +0x38 */
Q5S_RELARR_KEY_FIND(ts4_relarr3C_find_key_8826CCD8, 0x3C, ts4_this_plus_56_882724A0)
/* Swing_DLL.xex 0x8826D010: 0x14-byte records, key at +0 */
Q5S_RELARR_KEY_FIND(ts4_relarr14_find_key_8826D010, 0x14, ts4_noop_881B3360)
/* Swing_DLL.xex 0x8826D7F0: 0x40-byte records */
Q5S_RELARR_KEY_FIND(ts4_relarr40_find_key_8826D7F0, 0x40, ts4_fn_88272098)
/* Swing_DLL.xex 0x8826D868: 0x20-byte records */
Q5S_RELARR_KEY_FIND(ts4_relarr20_find_key_8826D868, 0x20, ts4_fn_88272090)
/* Swing_DLL.xex 0x8826D8E0: 0x8C-byte records */
Q5S_RELARR_KEY_FIND(ts4_relarr8C_find_key_8826D8E0, 0x8C, ts4_fn_88272088)
/* Swing_DLL.xex 0x8826D958: 0x18-byte records */
Q5S_RELARR_KEY_FIND(ts4_relarr18_find_key_8826D958, 0x18, ts4_fn_88272080)
