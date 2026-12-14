/*
 * Swing render state setters. As in sm1_cfg.c, each field update sets a
 * group dirty bit. These seven also mark a second group in the same mask.
 * The original stores the intermediate value before adding the second bit.
 * Keep that store with a compiler barrier, without a second load or CPU fence.
 */
typedef unsigned int u32;
typedef unsigned long long u64;
#define FIELD(p, offset) (*(u32 *)((p) + (offset)))

#ifdef _MSC_VER
void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
#else
#define _WriteBarrier() ((void)0)
#endif

#define MARK_PAIR(s, first, second) do { \
    u64 *dirty = (u64 *)((s) + 0x10); \
    u64 pending = *dirty | (first); \
    *dirty = pending; \
    _WriteBarrier(); \
    *dirty = pending | (second); \
} while (0)

void ts4_cfg_set_color_bit3_8828BB88(char *s, u32 v)
{
    FIELD(s, 0x293c) = (FIELD(s, 0x293c) & ~8u) | ((v & 1u) << 3);
    MARK_PAIR(s, 0x200u, 0x40000u);
}

#define DEPTH_FIELD(name, shift, mask) \
void name(char *s, u32 v) \
{ \
    FIELD(s, 0x2934) = (FIELD(s, 0x2934) & ~((mask) << (shift))) | ((v & (mask)) << (shift)); \
    MARK_PAIR(s, 0x800u, 0x20000u); \
}

DEPTH_FIELD(ts4_cfg_set_depth_compare_8828C2E0, 4, 7u)
DEPTH_FIELD(ts4_cfg_set_backface_enable_8828C358, 7, 1u)
DEPTH_FIELD(ts4_cfg_set_stencil_fail_8828C3C0, 11, 7u)
DEPTH_FIELD(ts4_cfg_set_stencil_zfail_8828C3F8, 17, 7u)
DEPTH_FIELD(ts4_cfg_set_back_stencil_fail_8828C490, 23, 7u)
DEPTH_FIELD(ts4_cfg_set_back_stencil_zfail_8828C4C8, 29, 7u)
