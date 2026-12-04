/* nearmiss: 1 off; blocker: terminator store operand order, target sthx r8,r5(len*2),r7(data), ours sthx r8,r7,r5
 * nmo19 2026-12-03: wide-string ctor from (src, len) via allocator vtable slot 1 (a, len, 2); data = block + 0x10.
 * Tried, all still 1 off: s->data[len], *(u16*)((char*)d + len*2), len[d], named base local d (block scoped),
 * u16 *e = d + len, unsigned len, sizeof(u16) stride, inline memcpy/term helpers, .cpp with at() accessor,
 * dead-local pads 0-9 at function start (unreferenced and referenced), pads with c7/c9 variants.
 * check: run.sh <this> fn_8819C128=0x8819C128 --flags /Oc */
typedef unsigned short u16;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sNmo19WcAlloc Q5sNmo19WcAlloc;
typedef struct Q5sNmo19WcAllocVt {
    void (*f0)(Q5sNmo19WcAlloc *a);
    char *(*alloc)(Q5sNmo19WcAlloc *a, int n, int elem);
} Q5sNmo19WcAllocVt;
struct Q5sNmo19WcAlloc { const Q5sNmo19WcAllocVt *vt; };
typedef struct Q5sNmo19WcStr { u16 *data; } Q5sNmo19WcStr;
#define Q5S_NMO19_WC_LEN(d) (*(int *)((char *)(d) - 0xC))
Q5sNmo19WcStr *fn_8819C128(Q5sNmo19WcStr *s, const u16 *src, int len, Q5sNmo19WcAlloc *a)
{
    s->data = (u16 *)(a->vt->alloc(a, len, 2) + 0x10);
    Q5S_NMO19_WC_LEN(s->data) = len;
    s->data[len] = 0;
    memcpy(s->data, src, len * 2);
    return s;
}
