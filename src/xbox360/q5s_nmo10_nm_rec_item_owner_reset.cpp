/* Swing_DLL.xex 0x8893E550-0x8893E6D0: reset an owner: virtual detach() (slot 0x4c) and stop()
 * (slot 0x38); if the record-pointer vector at +0x50 is non-empty, clear each record's u32 vector
 * (+0x20) and delete it (inline dtor frees +0x20 when non-null and +0x08 unconditionally; class
 * operator delete is ts4_tsu_cleanup_end), then clear the vector; likewise for the polymorphic
 * item vector at +0x44 (virtual shutdown() at slot 1, then virtual delete); finally zero byte
 * +0x08 and call ts4_vec204_move_tail_881B9148(this + 0x10).
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c, same STL modeling as
 * q5s_nmo10_nm_item_slots_reset.cpp (unsigned size() > 0 gives srawi.; inline clear()).
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_tsu_cleanup_end(void *p);
extern "C" void ts4_vec204_move_tail_881B9148(void *v);
template <class T> static __forceinline T *q5s_nmo10_ow_copy(T *first, T *last, T *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (T *)fn_88562DC0(dest, first, n);
        return (T *)((char *)dest + n);
    }
}
template <class T> struct Q5sNmo10OwVec {
    T *first; T *last; T *cap;
    __forceinline ~Q5sNmo10OwVec() { if (first != 0) ts4_destroy_owned_object(first); }
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline u32 size() { return (u32)(end() - begin()); }
    __forceinline void clear() { last = q5s_nmo10_ow_copy(last, last, first); }
};
struct Q5sNmo10OwBuf {
    u32 *p;
    __forceinline ~Q5sNmo10OwBuf() { ts4_destroy_owned_object(p); }
};
struct Q5sNmo10OwRec {
    u32 pad0[2];
    Q5sNmo10OwBuf buf;          /* +0x08 */
    u32 pad0c[5];
    Q5sNmo10OwVec<u32> vals;    /* +0x20 */
    static __forceinline void operator delete(void *p) { ts4_tsu_cleanup_end(p); }
};
struct Q5sNmo10OwItem {
    virtual ~Q5sNmo10OwItem();
    virtual void shutdown();    /* +0x04 */
};
struct Q5sNmo10OwObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void stop();        /* +0x38 */
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void detach();      /* +0x4c */
    u32 pad04;
    unsigned char b8;           /* +0x08 */
    char pad09[7];
    char f10[0x44 - 0x10];      /* +0x10 */
    Q5sNmo10OwVec<Q5sNmo10OwItem *> items;  /* +0x44 */
    Q5sNmo10OwVec<Q5sNmo10OwRec *> recs;    /* +0x50 */
    void reset();
};
void Q5sNmo10OwObj::reset()
{
    detach();
    stop();
    if (recs.size() > 0) {
        Q5sNmo10OwRec **it;
        Q5sNmo10OwRec **e = recs.end();
        for (it = recs.begin(); it != e; it++) {
            Q5sNmo10OwRec *p = *it;
            p->vals.clear();
            delete p;
        }
        recs.clear();
    }
    if (items.size() > 0) {
        Q5sNmo10OwItem **it;
        Q5sNmo10OwItem **e = items.end();
        for (it = items.begin(); it != e; it++) {
            Q5sNmo10OwItem *p = *it;
            p->shutdown();
            delete p;
        }
        items.clear();
    }
    b8 = 0;
    ts4_vec204_move_tail_881B9148(f10);
}
