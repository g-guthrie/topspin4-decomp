/* nearmiss (nmo11 2026-12-02): 2 off at +0x8c.
 * Swing_DLL.xex 0x8816DEA0 (0x118): a deque-style member ctor (the callee of 0x889377F8 at +0x14).
 *   - Clears the start/finish iterators (+0x00..+0x1C).
 *   - Calls the pool getter three times: a tmp, then map pool +0x20, then block pool +0x28.
 *   - map_size = 0 (a dead store, so volatile), then 8.
 *   - Allocates the 8-entry map, and one 0x80 block for the middle node.
 *   - Sets the start and finish nodes, then cur = first.
 * Blocker: the target does `lwz r11,0x2c; subi r10,r11,1; stw r3,0x24(r31)`, i.e. the map store comes after the subi.
 * Mine stores the map before the subi.
 * Check: TS4_LTCG_SCRATCH=work/q5/tmp_nm/nmo11 TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this>
 *   ts4_pool_deque_ctor_8816DEA0=0x8816DEA0 --context src/xbox360/pp1_pool_primer.c --flags /Oc
 * What fixed the rest:
 *   - the volatile dead store map_size = 0 (38 -> 8 off);
 *   - the node helper reading *n into a local (finish last/first order);
 *   - the tail as sf/ff locals with stores start then finish (-> 2).
 * Tried for the map store (all 2 off):
 *   - a pointer to the field (N);
 *   - a separate h local, and storing before or after the index;
 *   - &d->map[...] reload, >>1, and a byte offset.
 * memcpy, a volatile m and storing before the index give 3 or more. /O1 and /Os give 9.
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo11DqIt { char *cur; char *first; char *last; char **node; } Q5sNmo11DqIt;
typedef struct Q5sNmo11Dq {
    Q5sNmo11DqIt start;     /* +0x00 */
    Q5sNmo11DqIt finish;    /* +0x10 */
    u32 mpool;              /* +0x20 */
    char **map;             /* +0x24 */
    u32 bpool;              /* +0x28 */
    u32 map_size;           /* +0x2C */
} Q5sNmo11Dq;
extern u32 ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(u32 *slot);
extern void *fn_88613570(u32 pool, u32 size, u32 align, void *owner);

static __forceinline void q5s_nmo11_dq_it_init(Q5sNmo11DqIt *it)
{
    it->cur = 0; it->first = 0; it->last = 0; it->node = 0;
}

static __forceinline void q5s_nmo11_dq_set_node(Q5sNmo11DqIt *it, char **n)
{
    it->node = n;
    it->first = *n;
    it->last = it->first + 0x80;
}

Q5sNmo11Dq *ts4_pool_deque_ctor_8816DEA0(Q5sNmo11Dq *d)
{
    char **nstart;
    char **nfinish;
    char **cur;
    Q5sNmo11DqIt *fin = &d->finish;
    q5s_nmo11_dq_it_init(&d->start);
    q5s_nmo11_dq_it_init(fin);
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    d->mpool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&d->mpool);
    d->map = 0;
    d->bpool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&d->bpool);
    *(volatile u32 *)&d->map_size = 0;
    d->map_size = 8;
    {
        char **m = (char **)fn_88613570(d->mpool, d->map_size * 4, 4, &d->mpool);
        char ***pm = &d->map;
        nstart = m + (d->map_size - 1) / 2;
        *pm = m;
    }
    nfinish = nstart + 1;
    for (cur = nstart; cur < nfinish; cur++)
        *cur = (char *)fn_88613570(d->bpool, 0x80, 4, &d->bpool);
    q5s_nmo11_dq_set_node(&d->start, nstart);
    q5s_nmo11_dq_set_node(fin, nfinish - 1);
    {
        char *sf = d->start.first;
        char *ff = d->finish.first;
        d->start.cur = sf;
        d->finish.cur = ff;
    }
    return d;
}
