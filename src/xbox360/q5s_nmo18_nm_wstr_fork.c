/* 0x8819C460: wide string buffer fork (CStringData-style).
 * Allocates a fresh data block through the old block's manager (vtable slot 1, 2-byte chars), copies
 * min(old length, n) + 1 chars (a single char is written as the terminator only), keeps the old length,
 * releases the old block (interlocked decrement, manager slot 2 frees it at zero) and points the string at
 * the new characters. Route: LTCG, /Oc. The copy helper takes both data blocks, so the terminator store is
 * addressed off the new block, not off the cached character pointer. */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, unsigned int n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo18FkMgr Q5sNmo18FkMgr;
typedef struct Q5sNmo18FkData Q5sNmo18FkData;
typedef struct Q5sNmo18FkMgrVt {
    void *m0;
    Q5sNmo18FkData *(*alloc)(Q5sNmo18FkMgr *m, int n, int csize);
    void (*free)(Q5sNmo18FkMgr *m, Q5sNmo18FkData *d);
} Q5sNmo18FkMgrVt;
struct Q5sNmo18FkMgr { Q5sNmo18FkMgrVt *vt; };
struct Q5sNmo18FkData { Q5sNmo18FkMgr *mgr; int len; int alloc; long refs; };
typedef struct Q5sNmo18FkStr { unsigned short *p; } Q5sNmo18FkStr;

static __inline unsigned short *q5s_nmo18_fk_chars(Q5sNmo18FkData *d)
{
    return (unsigned short *)(d + 1);
}
static __inline void q5s_nmo18_fk_copy(Q5sNmo18FkData *nd, Q5sNmo18FkData *old, int n)
{
    if (n == 1)
        q5s_nmo18_fk_chars(nd)[0] = 0;
    else
        memcpy(q5s_nmo18_fk_chars(nd), q5s_nmo18_fk_chars(old), n * 2);
}
static __inline void q5s_nmo18_fk_release(Q5sNmo18FkData *d)
{
    if (_InterlockedDecrement(&d->refs) == 0)
        d->mgr->vt->free(d->mgr, d);
}

void ts4_wstr_fork_8819C460(Q5sNmo18FkStr *s, int n)
{
    Q5sNmo18FkData *old = (Q5sNmo18FkData *)s->p - 1;
    int oldlen = old->len;
    Q5sNmo18FkData *nd = old->mgr->vt->alloc(old->mgr, n, 2);
    q5s_nmo18_fk_copy(nd, old, (oldlen < n ? oldlen : n) + 1);
    nd->len = oldlen;
    q5s_nmo18_fk_release(old);
    s->p = q5s_nmo18_fk_chars(nd);
}
