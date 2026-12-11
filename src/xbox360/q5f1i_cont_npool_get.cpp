/* Swing_DLL.xex 0x881519D0: lazily created narrow-string pool singleton (lbl_88D3E418). On first use allocates
 * 0x740 bytes from the lbl_88D45B38 heap, builds it in place as Q5sNmo5Pool<32,16> (matched ctor 0x8819A0B0),
 * publishes it, then initialises the empty string at +4 from the pool's nil data (vtable slot 0x10, data + 0x10)
 * and makes the string returned by slot 0x14 unique (0x8819B390). Returns the singleton.
 * Sister of the wide pool getter q5s_nmo22_nm_wpool_get.cpp (0x8819A9D8). The name stays fn_881519D0: many
 * generated sources call it by that name. Route: LTCG, /Oc. */
typedef unsigned int u32;
struct Q5f1iNpData { void *mgr; int len; int alloc; int refs; };
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 z, u32 flags);
extern "C" void ts4_string_make_unique_8819B390(char **s);
extern "C" void *lbl_88D45B38;
struct Q5f1iNpPool;
struct Q5f1iNpPoolVt {
    void *m0[4];
    Q5f1iNpData *(*nil)(Q5f1iNpPool *);
    char **(*str)(Q5f1iNpPool *);
};
struct Q5f1iNpPool { Q5f1iNpPoolVt *vt; void *f4; };
template <int N, int G> struct Q5sNmo5Pool { Q5sNmo5Pool(); };
extern "C" Q5f1iNpPool *lbl_88D3E418;
extern "C" Q5f1iNpPool *fn_881519D0(void);
#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#endif
extern "C" Q5f1iNpPool *fn_881519D0(void)
{
    if (lbl_88D3E418 == 0) {
        void *mem = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x740, 4, 0, 2);
        Q5f1iNpPool *p = mem ? (Q5f1iNpPool *)new (mem) Q5sNmo5Pool<32, 16> : 0;
        lbl_88D3E418 = p;
        {
            void **pf = &p->f4;
            if (pf != 0) {
                Q5f1iNpPool *g = fn_881519D0();
                *pf = (char *)g->vt->nil(g) + 0x10;
            }
        }
        ts4_string_make_unique_8819B390(p->vt->str(p));
    }
    return lbl_88D3E418;
}
