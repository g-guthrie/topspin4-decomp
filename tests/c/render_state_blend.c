#include <assert.h>
#include <string.h>
#include "../../src/xbox360/render_state_blend.c"

typedef struct {
    unsigned char prefix[0x10];
    u64 dirty;
    unsigned char pad18[0x2938 - 0x18];
    u32 first;
    unsigned char pad293c[0x2958 - 0x293c];
    u32 others[3];
    unsigned char pad2964[0x2ef8 - 0x2964];
    u32 requested, mode;
} Blend;

int main(void)
{
    static const struct {
        void (*set)(char *, u32);
        u32 mask, shift;
    } cases[] = {
        {ts4_cfg_alpha_op_8828BE00, 0x00e00000, 21},
        {ts4_cfg_alpha_src_8828BE70, 0x001f0000, 16},
        {ts4_cfg_alpha_dst_8828BEE0, 0x1f000000, 24}
    };
    for (unsigned i = 0; i < 3; ++i) {
        for (unsigned mode = 0; mode < 4; ++mode) {
            for (u32 n = 0; n < 256; ++n) {
                Blend actual, expected;
                u32 value = n | 0x80000000u;
                memset(&actual, 255 - n, sizeof actual);
                actual.mode = (mode << 30) | n;
                memcpy(&expected, &actual, sizeof actual);
                expected.requested &= ~cases[i].mask;
                expected.requested |= (value << cases[i].shift) & cases[i].mask;
                if (mode == 3) {
                    expected.first = expected.requested;
                    for (unsigned j = 0; j < 3; ++j)
                        expected.others[j] = expected.requested;
                    expected.dirty |= 0x407;
                }
                cases[i].set((char *)&actual, value);
                assert(memcmp(&actual, &expected, sizeof actual) == 0);
            }
        }
    }
    return 0;
}
