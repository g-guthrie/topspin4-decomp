/* 0x881B8B68 (LTCG /Oc): member-wise copy assignment of an engine record holding four
 * growable arrays {data, count, capFlags} (capFlags: bits 0-29 capacity, bit 30 kept flag,
 * bit 31 "not owned"). Each array assign frees the old block (allocator kind 0x17, size
 * cap*sizeof(T)) when it is too small and owned, allocates count*sizeof(T), keeps bit 30,
 * then copies the elements. Element types: 0x30-byte triple of vectors, u32, float.
 * Matching notes: the TLS allocator must be fetched into a local before each call (not as
 * an argument expression); the count, destination and source pointers are cached in locals
 * in the order n, d, (store count), s; the vector triple needs a member-wise operator=
 * (an implicit struct copy becomes an ldu/stdu loop); operator= must be __forceinline. */
#include "vx1_vector.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32; typedef unsigned char u8;
extern "C" u32 lbl_88CACF08;
extern "C" void *KeTlsGetValue(u32 index);
extern "C" void fn_8841A590(void *allocator, void *object, u32 size, int kind);
extern "C" void *fn_8841A510(void *allocator, u32 size, int kind);

template <class T> struct Ts4GrowArr {
    T *data; int count; int capFlags;
    __forceinline Ts4GrowArr &operator=(const Ts4GrowArr &o) {
        int cap = capFlags & 0x3FFFFFFF;
        if (cap < o.count) {
            if ((capFlags & (int)0x80000000) == 0) {
                void *a = KeTlsGetValue(lbl_88CACF08);
                fn_8841A590(a, data, cap * sizeof(T), 0x17);
            }
            void *a2 = KeTlsGetValue(lbl_88CACF08);
            data = (T *)fn_8841A510(a2, o.count * sizeof(T), 0x17);
            capFlags = (capFlags & 0x40000000) | o.count;
        }
        int n = o.count;
        T *d = data;
        count = n;
        const T *s = o.data;
        for (int i = 0; i < n; i++) d[i] = s[i];
        return *this;
    }
};
struct Ts4VecTriple { __vector4 a, b, c; Ts4VecTriple &operator=(const Ts4VecTriple &o) { a = o.a; b = o.b; c = o.c; return *this; } };
struct Ts4EngRecord {
    u32 f0;
    Ts4GrowArr<Ts4VecTriple> a;      /* +0x04 */
    Ts4GrowArr<Ts4VecTriple> b;      /* +0x10 */
    Ts4GrowArr<u32> c;     /* +0x1c */
    u8 d, e;        /* +0x28 */
    Ts4GrowArr<float> f;   /* +0x2c */
};
extern "C" Ts4EngRecord *ts4_eng_record_assign_881B8B68(Ts4EngRecord *d, const Ts4EngRecord *s) {
    d->f0 = s->f0; d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e; d->f = s->f;
    return d;
}
