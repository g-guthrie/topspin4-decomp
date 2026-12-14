#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "../../src/xbox360/render_state_scaled_half.c"

const float lbl_880C8FA0 = 8.0f;

typedef struct {
    unsigned char prefix[0x18];
    u64 dirty;
    unsigned char pad[0x296e - 0x20];
    unsigned short scaled;
    unsigned char tail[8];
} State;

int main(void)
{
    static const struct { u32 input; unsigned short expected; } cases[] = {
        {0x00000000u, 0}, {0x3dffffffu, 0}, {0x3e000000u, 1},
        {0x3f800000u, 8}, {0x45ffffffu, 65535}, {0x46000000u, 0},
        {0x46000400u, 8}
    };
    _Static_assert(offsetof(State, scaled) == 0x296e, "scaled field offset");
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        State actual, expected;
        FloatWord argument = {cases[i].input};
        memset(&actual, 0xa5, sizeof actual);
        memcpy(&expected, &actual, sizeof actual);
        expected.scaled = cases[i].expected;
        expected.dirty |= 0x0010000000000000ULL;
        ts4_cfg_scaled_half_8828C1C8((char *)&actual, argument);
        assert(memcmp(&actual, &expected, sizeof actual) == 0);
    }
    return 0;
}
