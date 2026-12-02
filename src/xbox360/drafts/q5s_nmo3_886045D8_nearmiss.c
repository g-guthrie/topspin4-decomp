/* nearmiss (nmo3 2026-12-02): 0x886045D8 1 off on LTCG /Oc (and /O2): add r29,r29,r4 (src += n) comes out as add r29,r4,r29.
 * Stream write: lock(s,&p,&n,rem) via vtable slot 5 (-1 on failure), memcpy, unlock(s,n) via slot 6, until rem==0; returns len.
 * Tried: src = &src[n], n + src, cast through unsigned long, void* src, int n/int rem/u32 len, statement swap, block copy k = n,
 * got = n after unlock (12), alias local for src, byte counter src + done (10), /O1 /Os (inline memcpy, 25),
 * regalloc_mutate search depth 3 (691 candidates, no gain).
 * Check: fn_check_ltcg.py <abs> fn_886045D8=0x886045D8 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
extern void *memcpy(void *, const void *, unsigned int);
typedef struct S S;
typedef struct SVt { void *s[5]; u8 (*lock)(S *, void **p, u32 *n, u32 want); void (*unlock)(S *, u32 n); } SVt;
struct S { SVt *vt; };
int fn_886045D8(S *s, const char *src, int len)
{
    u32 rem = len;
    void *p = 0;
    u32 n = 0;
    do {
        if (!s->vt->lock(s, &p, &n, rem))
            return -1;
        memcpy(p, src, n);
        rem -= n;
        src += n;
        s->vt->unlock(s, n);
    } while (rem != 0);
    return len;
}
