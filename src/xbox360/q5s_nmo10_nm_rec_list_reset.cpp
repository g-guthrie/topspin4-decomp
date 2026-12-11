/* Swing_DLL.xex 0x886262D8-0x886263E8 (vtable lbl_880F8B6C slot 5): reset a record list owner:
 * for every 0x24-byte record in the vector at +0x1c, clear() its two inner vectors (12-byte and
 * 8-byte elements with field-wise inline operator=), then erase the whole record vector with
 * ts4_vector_erase_range_88280BA0, clear the u32 vector at +0x28 (fn_88562DC0 copy idiom), zero
 * the byte at +8 and call ts4_vec204_move_tail_881B9148(&o->f10).
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c, as a C++ member with inline clear()
 * members. The record loop test is written `e != it` (the entry compare operand order);
 * the element assigns must be explicit field-wise operator= (a plain struct copy moves words).
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo10RrA { u32 a; u32 b; u8 c; u8 d;
    __forceinline Q5sNmo10RrA &operator=(const Q5sNmo10RrA &o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; } };
struct Q5sNmo10RrB { u32 a; u8 b; u8 c;
    __forceinline Q5sNmo10RrB &operator=(const Q5sNmo10RrB &o) { a = o.a; b = o.b; c = o.c; return *this; } };
template <class T> struct Q5sNmo10RrVec;
struct Q5sNmo10RrRec;
extern "C" Q5sNmo10RrRec *ts4_vector_erase_range_88280BA0(void *v, Q5sNmo10RrRec *first, Q5sNmo10RrRec *last);
extern "C" void ts4_vec204_move_tail_881B9148(void *p);
extern "C" void *fn_88562DC0(void *d, const void *s, u32 n);
template <class T> static __forceinline T *q5s_nmo10_rr_copy(T *first, T *last, T *dest)
{
    int n;
    for (n = last - first; 0 < n; n--, first++, dest++)
        *dest = *first;
    return dest;
}
static __forceinline u32 *q5s_nmo10_rr_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
template <class T> struct Q5sNmo10RrVec {
    T *first; T *last; T *cap;
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline T *erase(T *f, T *l) { T *p = q5s_nmo10_rr_copy(l, last, f); last = p; return f; }
    __forceinline void clear() { erase(begin(), end()); }
};
struct Q5sNmo10RrRec { u32 x0; u32 x4; Q5sNmo10RrVec<Q5sNmo10RrA> a; Q5sNmo10RrVec<Q5sNmo10RrB> b; u32 x20; };
struct Q5sNmo10RrRecVec : Q5sNmo10RrVec<Q5sNmo10RrRec> {
    __forceinline void clear() { ts4_vector_erase_range_88280BA0(this, begin(), end()); }
};
struct Q5sNmo10RrObj {
    u32 vt;
    u32 f4;
    u8 f8;
    char pad9[7];
    char f10[0xc];     /* 0x10 */
    Q5sNmo10RrRecVec recs;     /* 0x1c */
    Q5sNmo10RrVec<u32> ids;    /* 0x28 */
    void reset();
};
void Q5sNmo10RrObj::reset()
{
    {
        Q5sNmo10RrRec *it;
        Q5sNmo10RrRec *e = recs.end();
        for (it = recs.begin(); e != it; it++) {
            it->a.clear();
            it->b.clear();
        }
    }
    recs.clear();
    ids.clear();
    f8 = 0;
    ts4_vec204_move_tail_881B9148(f10);
}
