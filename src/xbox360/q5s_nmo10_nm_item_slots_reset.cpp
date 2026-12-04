/* Swing_DLL.xex 0x887DA038-0x887DA124: reset an owner: ts4_elem_vec_flush_887D9A58(&o->f58, fn_887D9C90(&tmp, o)),
 * then if the item-pointer vector at +0x48 is non-empty, fn_887CDC40 + `delete` each item (inline
 * dtor releases owned +0x18; class operator delete is ts4_tsu_cleanup_end) and clear the vector;
 * finally clear the four slot vectors at +0x08 (stride 0x10) with the fn_88562DC0 copy idiom.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. The emptiness test must be an unsigned
 * size() compared `> 0` (srawi. + beq); `!= 0` or a signed size folds to clrrwi/cmpwi.
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#define __inline inline
#endif
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_tsu_cleanup_end(void *p);
struct Q5sNmo10IsrItem;
struct Q5sNmo10IsrTmp { u32 w[4]; };
extern "C" void fn_887CDC40(Q5sNmo10IsrItem *p);
extern "C" Q5sNmo10IsrTmp *fn_887D9C90(Q5sNmo10IsrTmp *ret, void *o);
extern "C" void ts4_elem_vec_flush_887D9A58(void *dst, Q5sNmo10IsrTmp *src);
template <class T> static __forceinline T *q5s_nmo10_isr_copy(T *first, T *last, T *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (T *)fn_88562DC0(dest, first, n);
        return (T *)((char *)dest + n);
    }
}
template <class T> struct Q5sNmo10IsrVec {
    T *first; T *last; T *cap;
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline u32 size() { return (u32)(end() - begin()); }
    __forceinline void clear() { last = q5s_nmo10_isr_copy(last, last, first); }
};
struct Q5sNmo10IsrItem {
    char pad[0x18]; void *owned;
    __forceinline ~Q5sNmo10IsrItem() { if (owned != 0) ts4_destroy_owned_object(owned); }
    static __forceinline void operator delete(void *p) { ts4_tsu_cleanup_end(p); }
};
struct Q5sNmo10IsrSlot { Q5sNmo10IsrVec<u32> v; u32 pad; };
struct Q5sNmo10IsrObj {
    u32 pad0[2];
    Q5sNmo10IsrSlot slots[4];            /* +0x08 */
    Q5sNmo10IsrVec<Q5sNmo10IsrItem *> items;  /* +0x48 */
    u32 pad54;
    char f58[4];                         /* +0x58 */
    void reset_all();
};
void Q5sNmo10IsrObj::reset_all()
{
    Q5sNmo10IsrTmp tmp;
    ts4_elem_vec_flush_887D9A58(f58, fn_887D9C90(&tmp, this));
    if (items.size() > 0) {
        Q5sNmo10IsrItem **it;
        Q5sNmo10IsrItem **e = items.end();
        for (it = items.begin(); it != e; it++) {
            Q5sNmo10IsrItem *p = *it;
            fn_887CDC40(p);
            delete p;
        }
        items.clear();
    }
    {
        int i;
        for (i = 0; i < 4; i++) {
            slots[i].v.clear();
        }
    }
}
