/* Swing_DLL.xex 0x8825FC78-0x8825FD78: reset a record owner: clear() four std::vector-style
 * members (erase(begin(),end()) = copy(end,end,begin), destroy the tail, store the new end):
 * byte strings at +0x00 (element assign ts4_byte_string_assign_8815F510), u32s at +0x10
 * (fn_88562DC0 copy idiom), out-of-line copy fn_8825F910 for +0x40, and 0x24-byte records at
 * +0x20 (inline assign + fn_8825FB30, tail destroyed by ts4_clear_rec3c_vectors_8825FC18);
 * sets +0x78 = -1 and finalizes the object at +0x30.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c, as a C++ member with inline clear()
 * members (lever AC); the C draft lost the dead addi and the store-before-load order.
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo10RcStr { char b[0x4c]; };
struct Q5sNmo10RcSub { char b[0x1c]; };
struct Q5sNmo10RcRec { u32 a; u32 b; Q5sNmo10RcSub c; };
struct Q5sNmo10RcX { char b[4]; };
extern "C" void *ts4_byte_string_assign_8815F510(Q5sNmo10RcStr *d, const Q5sNmo10RcStr *s);
extern "C" Q5sNmo10RcX *fn_8825F910(Q5sNmo10RcX *first, Q5sNmo10RcX *last, Q5sNmo10RcX *dest);
extern "C" void *fn_8825FB30(Q5sNmo10RcSub *d, const Q5sNmo10RcSub *s);
extern "C" void ts4_clear_rec3c_vectors_8825FC18(Q5sNmo10RcRec *first, Q5sNmo10RcRec *last);
extern "C" void ts4_object_finalize(void *o);
extern "C" void *fn_88562DC0(void *d, const void *s, u32 n);
static __forceinline Q5sNmo10RcStr *q5s_nmo10_rc_copy(Q5sNmo10RcStr *first, Q5sNmo10RcStr *last, Q5sNmo10RcStr *dest)
{
    int n;
    for (n = last - first; 0 < n; n--, first++, dest++)
        ts4_byte_string_assign_8815F510(dest, first);
    return dest;
}
static __forceinline u32 *q5s_nmo10_rc_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
static __forceinline Q5sNmo10RcRec *q5s_nmo10_rc_copy(Q5sNmo10RcRec *first, Q5sNmo10RcRec *last, Q5sNmo10RcRec *dest)
{
    int n;
    for (n = last - first; 0 < n; n--, first++, dest++) {
        dest->a = first->a;
        dest->b = first->b;
        fn_8825FB30(&dest->c, &first->c);
    }
    return dest;
}
static __forceinline Q5sNmo10RcX *q5s_nmo10_rc_copy(Q5sNmo10RcX *first, Q5sNmo10RcX *last, Q5sNmo10RcX *dest) { return fn_8825F910(first, last, dest); }
static __forceinline void q5s_nmo10_rc_destroy(Q5sNmo10RcStr *, Q5sNmo10RcStr *) {}
static __forceinline void q5s_nmo10_rc_destroy(u32 *, u32 *) {}
static __forceinline void q5s_nmo10_rc_destroy(Q5sNmo10RcX *, Q5sNmo10RcX *) {}
static __forceinline void q5s_nmo10_rc_destroy(Q5sNmo10RcRec *f, Q5sNmo10RcRec *l) { ts4_clear_rec3c_vectors_8825FC18(f, l); }
template <class T> struct Q5sNmo10RcVec {
    T *first; T *last; T *cap;
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline T *erase(T *f, T *l) { T *p = q5s_nmo10_rc_copy(l, last, f); q5s_nmo10_rc_destroy(p, last); last = p; return f; }
    __forceinline void clear() { erase(begin(), end()); }
};
struct Q5sNmo10RcObj {
    Q5sNmo10RcVec<Q5sNmo10RcStr> s;     /* 0x00 */
    u32 pad0c;
    Q5sNmo10RcVec<u32> u;       /* 0x10 */
    u32 pad1c;
    Q5sNmo10RcVec<Q5sNmo10RcRec> r;     /* 0x20 */
    u32 pad2c;
    char obj[0x10];     /* 0x30 */
    Q5sNmo10RcVec<Q5sNmo10RcX> x;       /* 0x40 */
    char pad4c[0x2c];
    int f78;            /* 0x78 */
    void reset();
};
void Q5sNmo10RcObj::reset()
{
    s.clear();
    u.clear();
    f78 = -1;
    x.clear();
    r.clear();
    ts4_object_finalize(obj);
}
