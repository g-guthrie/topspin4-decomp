/* Swing blend control. The requested alpha fields always change. Only
 * with both high mode bits set is the control word mirrored to all four
 * targets. Alternating the accessor and direct writes preserves the
 * original sequence of four dirty-mask updates with MSVC /O1. */
#include "render_state_dirty_pairs.h"

#ifdef _MSC_VER
static __forceinline
#else
static inline
#endif
u64 *dirty_mask(char *s)
{
    return (u64 *)(s + 0x10);
}

#define BLEND_SETTER(name, mask, shift)                                    \
    void name(char *s, u32 value)                                          \
    {                                                                      \
        u32 *requested = &FIELD(s, 0x2ef8);                                \
        u32 mode = FIELD(s, 0x2efc);                                       \
        FIELD(s, 0x2ef8) = (FIELD(s, 0x2ef8) & ~((mask) << (shift))) |     \
                           ((value & (mask)) << (shift));                  \
        if ((mode & 0x80000000u) && (mode & 0x40000000u)) {                \
            u32 ctrl = *requested;                                         \
            FIELD(s, 0x2938) = ctrl;                                       \
            FIELD(s, 0x2958) = ctrl;                                       \
            FIELD(s, 0x295c) = ctrl;                                       \
            FIELD(s, 0x2960) = ctrl;                                       \
            *dirty_mask(s) |= 0x400;                                       \
            *(u64 *)(s + 0x10) |= 4;                                       \
            *dirty_mask(s) |= 2;                                           \
            *(u64 *)(s + 0x10) |= 1;                                       \
        }                                                                  \
    }

BLEND_SETTER(ts4_cfg_alpha_op_8828BE00, 7u, 21)
BLEND_SETTER(ts4_cfg_alpha_src_8828BE70, 31u, 16)
BLEND_SETTER(ts4_cfg_alpha_dst_8828BEE0, 31u, 24)
