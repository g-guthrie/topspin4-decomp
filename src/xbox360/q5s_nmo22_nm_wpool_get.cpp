/* 0x8819A9D8: lazily created wide-string pool singleton (lbl_88D3E414). Allocates 0x3C0 bytes from the
 * lbl_88D45B38 heap, builds it in place as Q5sNmo5Pool<16,32> (matched ctor 0x8819A508), publishes it, then
 * initialises the empty string at +4 from the pool's nil data (vtable slot 0x10, data + 0x10) and locks the
 * buffer of the string returned by slot 0x14 (ATL CSimpleStringT::LockBuffer: fork via
 * ts4_wstr_fork_8819C460 when shared, then refs-- with 0 -> -1). Sibling of the narrow pool getter
 * 0x8819A938. The name stays fn_8819A9D8: many generated sources call it by that name.
 * Route: LTCG, /Oc. The getter used for the +4 string is `g ? g : create()` (if/else layout with the
 * call last); `if (!g) g = create()` puts `mr r3` before the test. */
typedef unsigned int u32;
struct Q5sNmo22SgData { void *mgr; int len; int alloc; int refs; };
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 z, u32 flags);
extern "C" void ts4_wstr_fork_8819C460(unsigned short **s, int len);
extern "C" void *lbl_88D45B38;
struct Q5sNmo22SgPool;
struct Q5sNmo22SgPoolVt {
    void *m0[4];
    Q5sNmo22SgData *(*nil)(Q5sNmo22SgPool *);
    unsigned short **(*str)(Q5sNmo22SgPool *);
};
struct Q5sNmo22SgPool { Q5sNmo22SgPoolVt *vt; void *f4; };
template <int N, int G> struct Q5sNmo5Pool { Q5sNmo5Pool(); };
extern "C" Q5sNmo22SgPool *lbl_88D3E414;
extern "C" Q5sNmo22SgPool *fn_8819A9D8(void);
#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#define __forceinline inline
#endif
static __forceinline Q5sNmo22SgPool *q5s_nmo22_sg_get(void)
{
    Q5sNmo22SgPool *g = lbl_88D3E414;
    return g ? g : fn_8819A9D8();
}
static __forceinline void q5s_nmo22_sg_lock(unsigned short **s)
{
    Q5sNmo22SgData *d = (Q5sNmo22SgData *)*s - 1;
    if (d->refs > 1) {
        ts4_wstr_fork_8819C460(s, d->len);
        d = (Q5sNmo22SgData *)*s - 1;
    }
    if (--d->refs == 0) d->refs = -1;
}
extern "C" Q5sNmo22SgPool *fn_8819A9D8(void)
{
    void *mem = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x3c0, 4, 0, 2);
    Q5sNmo22SgPool *p = mem ? (Q5sNmo22SgPool *)new (mem) Q5sNmo5Pool<16, 32> : 0;
    lbl_88D3E414 = p;
    {
        void **pf = &p->f4;
        if (pf != 0) {
            Q5sNmo22SgPool *g = q5s_nmo22_sg_get();
            *pf = (char *)g->vt->nil(g) + 0x10;
        }
    }
    q5s_nmo22_sg_lock(p->vt->str(p));
    return lbl_88D3E414;
}
