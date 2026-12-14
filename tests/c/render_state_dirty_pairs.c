#include <assert.h>
#include <stddef.h>
#include <string.h>

#include "../../src/xbox360/render_state_dirty_pairs.c"

typedef struct State {
    unsigned char reserved[16];
    u64 dirty_bits;
    unsigned char gap[0x2934 - 24];
    u32 depth, other, color;
} State;
_Static_assert(offsetof(State, depth) == 0x2934 && offsetof(State, color) == 0x293c, "field layout");

int main(void) {
    static const struct {
        void (*set)(char *, u32);
        unsigned shift;
        u32 mask;
    } cases[] = {
        {ts4_cfg_set_color_bit3_8828BB88, 3, 0x8},
        {ts4_cfg_set_depth_compare_8828C2E0, 4, 0x70},
        {ts4_cfg_set_backface_enable_8828C358, 7, 0x80},
        {ts4_cfg_set_stencil_fail_8828C3C0, 11, 0x3800},
        {ts4_cfg_set_stencil_zfail_8828C3F8, 17, 0xe0000},
        {ts4_cfg_set_back_stencil_fail_8828C490, 23, 0x3800000},
        {ts4_cfg_set_back_stencil_zfail_8828C4C8, 29, 0xe0000000},
    };
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        for (unsigned k = 0; k < 256; ++k) {
            State actual, expected;
            memset(&actual, k, sizeof actual);
            memcpy(&expected, &actual, sizeof actual);
            u32 v = (k * 13u) ^ 0x80000000u;
            u32 *field = i ? &expected.depth : &expected.color;
            *field = (*field & ~cases[i].mask) | ((v << cases[i].shift) & cases[i].mask);
            expected.dirty_bits |= i ? 0x20800u : 0x40200u;
            cases[i].set((char *)&actual, v);
            assert(memcmp(&actual, &expected, sizeof actual) == 0);
        }
    }
    return 0;
}
