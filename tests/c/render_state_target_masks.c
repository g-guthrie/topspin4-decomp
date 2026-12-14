#include <assert.h>
#include <stddef.h>
#include <string.h>

#include "../../src/xbox360/render_state_target_masks.c"

typedef struct Targets {
    unsigned char prefix[0x10];
    u64 dirty;
    unsigned char pad18[0x28b4 - 0x18];
    u32 companion;
    unsigned char pad28b8[0x28dc - 0x28b8];
    u32 colors;
    unsigned char pad28e0[0x2934 - 0x28e0];
    u32 depth;
    unsigned char pad2938[0x2944 - 0x2938];
    u32 field_2944;
    unsigned char pad2948[0x2f04 - 0x2948];
    u32 requested[6];
    unsigned char pad2f1c[0x3148 - 0x2f1c];
    u32 bound[5];
} Targets;

_Static_assert(offsetof(Targets, colors) == 0x28dc && offsetof(Targets, depth) == 0x2934, "control words");
_Static_assert(offsetof(Targets, requested) == 0x2f04 && offsetof(Targets, bound) == 0x3148, "target slots");

int main(void) {
    void (*const setters[])(char *, u32) = {
        ts4_cfg_color_mask0_8828C820, ts4_cfg_color_mask1_8828C860,
        ts4_cfg_color_mask2_8828C8A0, ts4_cfg_color_mask3_8828C8E0,
        ts4_cfg_depth_enable_8828C270, ts4_cfg_stencil_enable_8828C318
    };
    for (unsigned slot = 0; slot < 6; ++slot) {
        for (unsigned k = 0; k < 512; ++k) {
            Targets actual, expected;
            u32 value = 0x80000000u | (k >> 1);
            u32 effective = (k & 1) ? value : 0;
            memset(&actual, k * 13, sizeof actual);
            actual.bound[slot < 4 ? slot : 4] = (k & 1) ? 0x80000000u : 0;
            memcpy(&expected, &actual, sizeof actual);
            expected.requested[slot] = value;
            if (slot < 4) {
                unsigned shift = slot * 4;
                expected.colors &= ~(15u << shift);
                expected.colors |= (effective & 15u) << shift;
                expected.dirty |= 0x2000000000ULL;
            } else {
                unsigned bit = slot == 4 ? 2 : 1;
                expected.depth &= ~bit;
                if (effective & 1) expected.depth |= bit;
                expected.dirty |= 0x20800;
            }
            setters[slot]((char *)&actual, value);
            assert(memcmp(&actual, &expected, sizeof actual) == 0);
        }
    }
    for (unsigned k = 0; k < 512; ++k) {
        Targets actual, expected;
        u32 value = k < 256 ? k : (k | 0x80000000u);
        memset(&actual, 255 - (k & 255), sizeof actual);
        memcpy(&expected, &actual, sizeof actual);
        expected.companion = value ? 4096 : 0;
        expected.field_2944 = (expected.field_2944 & 0xffffffc0u) | value;
        expected.dirty |= 0x100000000080ULL;
        ts4_cfg_set_field_2944_8828C5F0((char *)&actual, value);
        assert(memcmp(&actual, &expected, sizeof actual) == 0);
    }
    return 0;
}
