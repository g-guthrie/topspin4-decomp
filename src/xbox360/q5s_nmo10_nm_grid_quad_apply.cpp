/* Swing_DLL.xex 0x88957148-0x889572AC: if the owner's enable byte (+0x34) is set and its source
 * (+0x20) is non-null, copy the source's 2x2 block of float grids (+0x10, 0x14 stride: w, h, float
 * vector) into a local array of four grids (operator= resizes with ts4_fvec_resize_88158B28 and
 * memcpys w*h floats), pass them to fn_8898F4D0(src, t, grids), then
 * ts4_act_on_named_all_88953C78(this, lbl_88D4587C->f40); the local grids free their buffers.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. Levers: no C++ array ctor (MSVC emits the
 * ??_H vector ctor iterator, absent in the game) - explicit `for (i = 3; i >= 0; i--, p++) p->init()`;
 * volatile first/last stores keep the clear() reloads (cmplw r4,r4); cap stored through a pointer
 * (lever N) to keep it ahead of the reloads; operator= reads both source fields into locals first.
 * The source test is signed (cmpwi): compare the pointer as (long), MSVC's 32-bit signed long.
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
extern "C" void ts4_destroy_owned_object(void *p);
struct Q5sNmo10MgVec;
extern "C" void ts4_fvec_resize_88158B28(Q5sNmo10MgVec *v, u32 n);
template <class T> static __forceinline T *q5s_nmo10_mg_copy(T *first, T *last, T *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (T *)fn_88562DC0(dest, first, n);
        return (T *)((char *)dest + n);
    }
}
struct Q5sNmo10MgVec {
    float *first; float *last; float *cap;
    __forceinline void init() { volatile Q5sNmo10MgVec *vv = this; vv->first = 0; vv->last = 0; { float **pc = &cap; *pc = 0; } clear(); }
    __forceinline ~Q5sNmo10MgVec() { if (first != 0) ts4_destroy_owned_object(first); }
    __forceinline void clear() { last = q5s_nmo10_mg_copy(last, last, first); }
};
struct Q5sNmo10MgMat {
    u32 w; u32 h; Q5sNmo10MgVec v;
    __forceinline void init() { w = 0; h = 0; v.init(); }
    __forceinline Q5sNmo10MgMat &operator=(const Q5sNmo10MgMat &o)
    {
        if (this != &o) {
            u32 n;
            u32 ow = o.w, oh = o.h;
            w = ow;
            h = oh;
            n = ow * oh;
            ts4_fvec_resize_88158B28(&v, n);
            if (n != 0) memcpy(v.first, o.v.first, w * h * 4);
        }
        return *this;
    }
};
struct Q5sNmo10MgSrc { u32 pad[4]; Q5sNmo10MgMat m[4]; };
struct Q5sNmo10MgCfg { u32 pad[0x10]; void *f40; };
extern "C" Q5sNmo10MgCfg *lbl_88D4587C;
extern "C" void fn_8898F4D0(Q5sNmo10MgSrc *s, float t, Q5sNmo10MgMat *m);
struct Q5sNmo10MgObj;
extern "C" void ts4_act_on_named_all_88953C78(Q5sNmo10MgObj *o, void *name);
struct Q5sNmo10MgObj {
    u32 pad0[8];
    Q5sNmo10MgSrc *f20;   /* +0x20 */
    u32 pad24[4];
    unsigned char b34;    /* +0x34 */
    void apply(float t);
};
void Q5sNmo10MgObj::apply(float t)
{
    if (b34 != 0 && (long)f20 != 0) {
        Q5sNmo10MgMat m[4];
        int r, c;
        {
            Q5sNmo10MgMat *p = m;
            int i;
            for (i = 3; i >= 0; i--, p++) p->init();
        }
        for (r = 0; r < 2; r++) {
            for (c = 0; c < 2; c++) {
                m[r * 2 + c] = f20->m[r * 2 + c];
            }
        }
        fn_8898F4D0(f20, t, m);
        ts4_act_on_named_all_88953C78(this, lbl_88D4587C->f40);
    }
}
