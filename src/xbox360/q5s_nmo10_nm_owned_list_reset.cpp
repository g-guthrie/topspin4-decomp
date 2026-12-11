/* Swing_DLL.xex 0x88927D10-0x88927E78: reset an owner of polymorphic items: walk the item-pointer
 * vector (+0x54) backwards and, for each item whose bit in the live vector<bool> (+0x60) is set, call
 * its virtual release() (slot 5) and delete it (virtual deleting dtor, flag 1); then clear the item
 * vector, the bit vector (ts4_bit_copy_88171960 erase) and the u32 vector at +0x74, zero byte +0x08
 * and call ts4_vec204_move_tail_881B9148(this + 0x10).
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. The walk must use reverse iterators with
 * rbegin()/rend() held in locals and size() read before them (begin loaded first, begin kept in its
 * own register); a plain end-to-begin pointer loop loads end first and reuses &items (86 off).
 * Bit test = inline vector<bool> operator[] via begin() + i (Dinkumware _Advance) and deref.
 */
#include "include/ts4/ts4.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
template <class T> static __forceinline T *q5s_nmo10_bv_copy(T *first, T *last, T *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (T *)fn_88562DC0(dest, first, n);
        return (T *)((char *)dest + n);
    }
}
template <class T> struct Q5sNmo10BvRit {
    T *cur;
    __forceinline Q5sNmo10BvRit(T *p) : cur(p) {}
    __forceinline T &operator*() const { T *t = cur; return *--t; }
    __forceinline Q5sNmo10BvRit &operator++() { --cur; return *this; }
    __forceinline bool operator!=(const Q5sNmo10BvRit &o) const { return cur != o.cur; }
};
template <class T> struct Q5sNmo10BvVec {
    T *first; T *last; T *cap;
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline void clear() { last = q5s_nmo10_bv_copy(last, last, first); }
    __forceinline int size() { return (int)(end() - begin()); }
    __forceinline Q5sNmo10BvRit<T> rbegin() { return Q5sNmo10BvRit<T>(end()); }
    __forceinline Q5sNmo10BvRit<T> rend() { return Q5sNmo10BvRit<T>(begin()); }
};
struct Q5sNmo10BvIter : Ts4BitIt {
    Q5sNmo10BvIter() {}
    Q5sNmo10BvIter(const Q5sNmo10BvIter &o) : Ts4BitIt(o) {}
    __forceinline Q5sNmo10BvIter &operator+=(int n)
    {
        int o = bit + n;
        word += o / 32;
        if ((o %= 32) < 0) {
            bit = o + 32;
            --word;
        } else {
            bit = o;
        }
        return *this;
    }
    __forceinline Q5sNmo10BvIter operator+(int n) const
    {
        Q5sNmo10BvIter tmp = *this;
        return tmp += n;
    }
    __forceinline bool operator*() const { return (*word & (1u << bit)) != 0; }
};
extern "C" Q5sNmo10BvIter ts4_bit_copy_88171960(Q5sNmo10BvIter first, Q5sNmo10BvIter last, Q5sNmo10BvIter dest);
struct Q5sNmo10BvBits {
    Q5sNmo10BvIter start;    /* +0x00 */
    Q5sNmo10BvIter finish;   /* +0x08 */
    u32 *eos;                /* +0x10 */
    __forceinline Q5sNmo10BvIter begin() const { return start; }
    __forceinline Q5sNmo10BvIter end() const { return finish; }
    __forceinline bool operator[](int i) const { return *(begin() + i); }
    __forceinline void erase(Q5sNmo10BvIter f, Q5sNmo10BvIter l)
    {
        Q5sNmo10BvIter n = ts4_bit_copy_88171960(l, end(), f);
        finish = n;
    }
    __forceinline void clear() { erase(begin(), end()); }
};
struct Q5sNmo10BvItem {
    virtual ~Q5sNmo10BvItem();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void release();   /* +0x14 */
};
extern "C" void ts4_vec204_move_tail_881B9148(void *v);
struct Q5sNmo10BvObj {
    u32 pad0[2];
    unsigned char b8;                       /* +0x08 */
    char pad9[7];
    char f10[0x54 - 0x10];                  /* +0x10 */
    Q5sNmo10BvVec<Q5sNmo10BvItem *> items;  /* +0x54 */
    Q5sNmo10BvBits live;                    /* +0x60 */
    Q5sNmo10BvVec<u32> ids;                 /* +0x74 */
    void reset();
};
void Q5sNmo10BvObj::reset()
{
    {
        int i = items.size();
        Q5sNmo10BvRit<Q5sNmo10BvItem *> it = items.rbegin();
        Q5sNmo10BvRit<Q5sNmo10BvItem *> re = items.rend();
        for (; it != re; ++it) {
            --i;
            if (live[i]) {
                Q5sNmo10BvItem *o = *it;
                o->release();
                delete o;
            }
        }
    }
    items.clear();
    live.clear();
    ids.clear();
    b8 = 0;
    ts4_vec204_move_tail_881B9148(f10);
}
