/* World subsystem, round 5: self-relative list helpers (LTCG, /Oc). */
#include "include/ts4/ts4.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif

extern float g_ts4_event_value; /* 0.0f at 0x8814B440 */

/* 0x888D3850: list of 0x30-byte entries at owner->pool(+0x28)+0x20 */
typedef struct Q5R5PoolSrc { unsigned int key; char p4[0xc]; float x, y, z; char p1c[4]; unsigned int extra; } Q5R5PoolSrc;
typedef struct Q5R5PoolEnt { unsigned int key; char p4[0xc]; Ts4Vec4 pos; unsigned int extra; unsigned char used; char p25[0xb]; } Q5R5PoolEnt;
typedef struct Q5R5PoolHdr { int off; unsigned int count; char p8[4]; unsigned char dirty; } Q5R5PoolHdr;
typedef struct Q5R5Pool { char p0[0x20]; Q5R5PoolHdr list; } Q5R5Pool;
typedef struct Q5R5PoolOwner { char p0[0x28]; Q5R5Pool *pool; } Q5R5PoolOwner;

static __forceinline Q5R5PoolEnt *q5r5_pool_end(Q5R5PoolHdr *a)
{
    Q5R5PoolEnt *e = 0;
    if (a->off != -1) e = (Q5R5PoolEnt *)((char *)a + (a->count * 0x30 + a->off));
    return e;
}
static __forceinline Q5R5PoolEnt *q5r5_pool_begin(Q5R5PoolHdr *a)
{
    Q5R5PoolEnt *b = 0;
    if (a->off != -1) b = (Q5R5PoolEnt *)((char *)a + a->off);
    return b;
}

/* 0x888D3850: take the first unused entry, copy key, position (x, y, z, 0) and the extra word from src,
 * mark it used and set the list's dirty byte. Does nothing when every entry is used. */
void ts4_world_pool_add_entry(Q5R5PoolOwner *o, const Q5R5PoolSrc *s)
{
    Q5R5PoolHdr *h = &o->pool->list;
    Q5R5PoolEnt *e, *it;
    it = q5r5_pool_begin(h);
    e = q5r5_pool_end(h);
    for (; it != e; it++) {
        if (!it->used) {
            Ts4Vec4 t;
            it->key = s->key;
            t.f[0] = s->x; t.f[1] = s->y; t.f[2] = s->z; t.f[3] = g_ts4_event_value;
            it->pos.v = t.v;
            it->extra = s->extra;
            it->used = 1;
            h->dirty = 1;
            return;
        }
    }
}
