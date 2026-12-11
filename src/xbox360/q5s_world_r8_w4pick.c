/* World subsystem, round 8 (solver w4): keyed variant pick from two sorted self-relative tables (LTCG, /Oc). */
#include "include/ts4/ts4.h"
#include "include/ts4/classes.h"
typedef unsigned int u32;
typedef struct W4Pool {           /* 16-byte entry of the table at +0x94 */
    Ts4RelArray items;            /* +0x0 self-relative int offsets */
    int f8;
    u32 key;                      /* +0xC */
} W4Pool;
typedef struct W4Single {         /* 32-byte entry of the table at +0x90 */
    char p0[0x18];
    u32 key;                      /* +0x18 */
    int f1c;
} W4Single;
typedef struct W4Lib {
    char p0[0x90];
    Ts4RelArray *singles;         /* +0x90 */
    Ts4RelArray *pools;           /* +0x94 */
} W4Lib;
typedef struct W4Glob { char p0[0x228]; char rng[4]; } W4Glob;
extern W4Glob *lbl_88D45B1C;
extern u32 ts4_rng_next_mod_88607FB0(void *rng, u32 n);
extern void ts4_if_call_seq_u32_off4_8817E430(void *p);

static W4Pool *w4_pool_at(Ts4RelArray *a, int i) { return (W4Pool *)((char *)a + (i * 16 + a->offset)); }
static W4Single *w4_single_at(Ts4RelArray *a, int i) { return (W4Single *)((char *)a + (i * 32 + a->offset)); }
static TS4_CLS_FORCEINLINE W4Pool *w4_find_pool(Ts4RelArray *a, u32 key)
{
    W4Pool *r = 0;
    int lo = 0, hi = a->count - 1;
    while (lo <= hi) {
        int mid = (hi + lo) / 2;
        if (w4_pool_at(a, mid)->key == key) { r = w4_pool_at(a, mid); break; }
        if (w4_pool_at(a, mid)->key < key) lo = mid + 1; else hi = mid - 1;
    }
    return r;
}

static TS4_CLS_FORCEINLINE W4Single *w4_find_single(Ts4RelArray *a, u32 key)
{
    W4Single *r = 0;
    int lo = 0, hi = a->count - 1;
    while (lo <= hi) {
        int mid = (hi + lo) / 2;
        if (w4_single_at(a, mid)->key == key) { r = w4_single_at(a, mid); break; }
        if (w4_single_at(a, mid)->key < key) lo = mid + 1; else hi = mid - 1;
    }
    return r;
}

/* 0x888D8368: binary-search the pool table (+0x94, 16-byte entries keyed at +0xC) for key; a non-empty pool gives a
   random entry (rng at lbl_88D45B1C+0x228) of its self-relative offset list, resolved as slot - *slot. Otherwise the
   single table (+0x90, 32-byte entries keyed at +0x18) is searched. The lock argument goes to 0x8817E430 on every
   path; returns the entry or 0. Re-deriving the element through the at() helper at each use keeps the target's
   null test on the found entry (a cached element pointer lets MSVC drop it). */
void *ts4_world_pick_variant_888D8368(W4Lib *self, u32 key, void *lock)
{
    W4Pool *pool = w4_find_pool(self->pools, key);
    W4Single *one;
    if (pool && pool->items.count != 0) {
        u32 i = ts4_rng_next_mod_88607FB0(lbl_88D45B1C->rng, pool->items.count);
        int *slot = (int *)((char *)&pool->items + (i * 4 + pool->items.offset));
        int d = *slot;
        ts4_if_call_seq_u32_off4_8817E430(lock);
        return (char *)slot - d;
    }
    one = w4_find_single(self->singles, key);
    if (one) {
        ts4_if_call_seq_u32_off4_8817E430(lock);
        return one;
    }
    ts4_if_call_seq_u32_off4_8817E430(lock);
    return 0;
}
