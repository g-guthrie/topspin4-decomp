#ifndef TS4_RENDER_STATE_DIRTY_PAIRS_H
#define TS4_RENDER_STATE_DIRTY_PAIRS_H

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

#endif
