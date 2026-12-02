/* Swing_DLL.xex 0x887D96E0-0x887D97B8: clear the owned item list at +0x380: for each item,
 * reset() its u32 vector (inline clear via the fn_88562DC0 copy helper), then `delete` it
 * (inline destructor clears the vector again and releases its storage; class operator delete
 * is ts4_tsu_cleanup_end); finally clear the list itself with the plain __inline copy helper.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c, only as C++: the `delete` null test
 * survives the earlier dereference and the destructor's clear gets its clrrwi copy. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#define __inline inline
#endif
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_tsu_cleanup_end(void *p);
template <class T> static __forceinline T *q5s_nmo10_itx_copy(T *first, T *last, T *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (T *)fn_88562DC0(dest, first, n);
        return (T *)((char *)dest + n);
    }
}
template <class T> static __inline T *q5s_nmo10_itx_pcopy(T *first, T *last, T *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (T *)fn_88562DC0(dest, first, n);
        return (T *)((char *)dest + n);
    }
}
struct Q5sNmo10ItxVec {
    u32 *first; u32 *last; u32 *cap;
    __forceinline void clear() { last = q5s_nmo10_itx_copy(last, last, first); }
    __forceinline ~Q5sNmo10ItxVec() { if (first != 0) ts4_destroy_owned_object(first); }
};
struct Q5sNmo10ItxItem {
    u32 a; u32 b; Q5sNmo10ItxVec v;
    __forceinline void reset() { v.clear(); }
    __forceinline ~Q5sNmo10ItxItem() { v.clear(); }
    static __forceinline void operator delete(void *p) { ts4_tsu_cleanup_end(p); }
};
struct Q5sNmo10ItxList { Q5sNmo10ItxItem **first; Q5sNmo10ItxItem **last; Q5sNmo10ItxItem **cap; };
struct Q5sNmo10ItxObj {
    char pad[0x380]; Q5sNmo10ItxList items;
    void clear_items();
};
void Q5sNmo10ItxObj::clear_items()
{
    Q5sNmo10ItxList *l = &items;
    Q5sNmo10ItxItem **it, **end = items.last;
    for (it = l->first; it != end; it++) {
        Q5sNmo10ItxItem *p = *it;
        p->reset();
        delete p;
    }
    l->last = q5s_nmo10_itx_pcopy(l->last, l->last, l->first);
}
