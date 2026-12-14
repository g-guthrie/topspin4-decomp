/* Swing: keep the requested setting even when the corresponding target is
 * absent. Only the effective field is zeroed, and both paths mark dirty. */
#include "render_state_dirty_pairs.h"

void ts4_cfg_depth_enable_8828C270(char *s, u32 value)
{
    u32 effective = FIELD(s, 0x3158) ? value : 0;
    FIELD(s, 0x2f14) = value;
    FIELD(s, 0x2934) = (FIELD(s, 0x2934) & ~2u) | ((effective & 1u) << 1);
    MARK_PAIR(s, 0x800u, 0x20000u);
}

void ts4_cfg_stencil_enable_8828C318(char *s, u32 value)
{
    u32 effective = FIELD(s, 0x3158) ? value : 0;
    FIELD(s, 0x2f18) = value;
    FIELD(s, 0x2934) = (FIELD(s, 0x2934) & ~1u) | (effective & 1u);
    MARK_PAIR(s, 0x800u, 0x20000u);
}

/* The first channel is the low nibble. Storing the effective word first
 * gives the compiler the original merge direction for that special case. */
void ts4_cfg_color_mask0_8828C820(char *s, u32 value)
{
    u32 effective = FIELD(s, 0x3148) ? value : 0;
    FIELD(s, 0x28dc) = (FIELD(s, 0x28dc) & ~15u) | (effective & 15u);
    FIELD(s, 0x2f04) = value;
    {
        u64 *dirty = (u64 *)(s + 0x10);
        *dirty |= 1ULL << 37;
    }
}

#define COLOR_MASK(name, slot) \
void name(char *s, u32 value) \
{ \
    u32 effective = FIELD(s, 0x3148 + 4 * (slot)) ? value : 0; \
    FIELD(s, 0x2f04 + 4 * (slot)) = value; \
    FIELD(s, 0x28dc) = (FIELD(s, 0x28dc) & ~(15u << (4 * (slot)))) | \
                       ((effective & 15u) << (4 * (slot))); \
    { \
        u64 *dirty = (u64 *)(s + 0x10); \
        *dirty |= 1ULL << 37; \
    } \
}

COLOR_MASK(ts4_cfg_color_mask1_8828C860, 1)
COLOR_MASK(ts4_cfg_color_mask2_8828C8A0, 2)
COLOR_MASK(ts4_cfg_color_mask3_8828C8E0, 3)

/* Replace the low six bits and toggle the companion word. The caller's
 * value is ORed in whole, including any high bits. Taking the address of
 * the merged word keeps the two stores in the original order under /O1. */
void ts4_cfg_set_field_2944_8828C5F0(char *s, u32 value)
{
    u32 merged = (FIELD(s, 0x2944) & ~63u) | value;
    const u32 *field = &merged;
    FIELD(s, 0x28b4) = value ? 0x1000u : 0;
    FIELD(s, 0x2944) = *field;
    MARK_PAIR(s, 0x80u, 1ULL << 44);
}
