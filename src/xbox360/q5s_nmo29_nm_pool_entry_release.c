/*
 * 0x881DA880: release one reference to a pooled (hashed) entry. The pool singleton is fn_881DA660
 * ({live buckets, free buckets, count, live size, free size}); entries are {prev a, next b, hash, {hi, refs}}.
 * On the last reference the entry is unlinked from its live bucket ((nlive - 1) & hash) and pushed on the
 * head of its free bucket ((nfree - 1) & hash). fn_ names kept: t1_000.c calls fn_881DA880 and fn_881DA660.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_pool_entry_release.c
 *          fn_881DA880=0x881DA880 --flags /Oc   -> MATCH (ltcg)
 * Shape: the 16-bit count is decremented on the whole word (`lwz 0xc; addis 1; subi 1; sth 0xe`): write
 * `t = word + 0xffff; refs = (u16)t; if ((t & 0xffff) == 0)`. `--refs16` gives lhz, a bitfield gives rlwimi/stw.
 */
typedef unsigned int u32;
typedef struct Q5sNmo29PeEnt Q5sNmo29PeEnt;
struct Q5sNmo29PeEnt { Q5sNmo29PeEnt *a; Q5sNmo29PeEnt *b; u32 hash; union { u32 w; struct { unsigned short hi, refs; } h; } c; };
typedef struct Q5sNmo29PePool { Q5sNmo29PeEnt **live; Q5sNmo29PeEnt **free; u32 count; u32 nlive; u32 nfree; } Q5sNmo29PePool;
extern Q5sNmo29PePool *fn_881DA660(void);
void fn_881DA880(Q5sNmo29PeEnt *e)
{
    u32 t = e->c.w + 0xffff;
    e->c.h.refs = (unsigned short)t;
    if ((t & 0xffff) == 0) {
        fn_881DA660()->count--;
        if (e->b != 0) e->b->a = e->a;
        else {
            u32 i = (fn_881DA660()->nlive - 1) & e->hash;
            fn_881DA660()->live[i] = e->a;
        }
        if (e->a != 0) e->a->b = e->b;
        {
            u32 i = (fn_881DA660()->nfree - 1) & e->hash;
            e->a = fn_881DA660()->free[i];
            if (e->a != 0) e->a->b = e;
            e->b = 0;
            fn_881DA660()->free[i] = e;
        }
    }
}
