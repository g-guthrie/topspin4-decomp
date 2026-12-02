/* nearmiss: 9 off; register swap only (iterator r27 vs it+1 r28 are numbered the other way round). Tried: erase forms (named next, it+1 inline, element-count size, returning it), for vs while, C vs C++, perm_auto --ltcg --targeted 294 candidates. Check (LTCG /Oc): python3 tools/fn_check_ltcg.py <this> ts4_drop_inactive_entries_8863DC80=0x8863DC80 --flags /Oc --include ts4_find_range_owner_8860D360 --include ts4_node_visit_8860DBC8 --include ts4_destroy_owned_object --include ts4_tsu_cleanup_end --include ts4_pend_purge_8863CE58 --context src/xbox360/cx11_core_c.c --context src/xbox360/d7w_node_visit_8860DBC8.cpp --context 'flags(/Ob1):src/xbox360/cx26_core_b.c' --context 'flags(/Ob1):src/xbox360/tw2_88886100.c' --context src/xbox360/q5s_eng_pend_purge.cpp --context src/xbox360/pp1_pool_primer.c */
/* Q5S eng r15: drop every inactive entry (word +0x20 clear) from the pointer vector at +0x450: free its
 * two engine-heap buffers (+0x10, +0x14; lbl_88D45B38 owning sub-heap, else the fallback at +0x24), destroy
 * its owned object (+0x4), release the entry and erase it (memmove of the tail); then purge the pending list. */
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);

struct Q5sEngDpurHeap {
    char pad_00[0x24];
    void *fallback;
    void Free(void *p);
};
extern "C" Q5sEngDpurHeap *lbl_88D45B38;
extern "C" void *ts4_find_range_owner_8860D360(Q5sEngDpurHeap *heap, void *p);
extern "C" void ts4_node_visit_8860DBC8(void *owner, void *p);
extern "C" void ts4_destroy_owned_object(void *obj);
extern "C" void ts4_tsu_cleanup_end(void *p);
extern "C" void ts4_pend_purge_8863CE58(void *owner);

inline void Q5sEngDpurHeap::Free(void *p)
{
    if (p) {
        void *r = ts4_find_range_owner_8860D360(this, p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(fallback, p);
    }
}

struct Q5sEngDpurEntry {
    u32 f0;
    void *obj;          /* +0x04 */
    u32 f8, fc;
    void *buf10;        /* +0x10 */
    void *buf14;        /* +0x14 */
    u32 f18, f1c;
    int active;         /* +0x20 */
};
struct Q5sEngDpurVec {
    Q5sEngDpurEntry **first;
    Q5sEngDpurEntry **last;
    void erase(Q5sEngDpurEntry **it)
    {
        Q5sEngDpurEntry **next = it + 1;
        if (next != last)
            fn_88562DC0(it, next, (char *)last - (char *)next);
        --last;
    }
};
struct Q5sEngDpurOwner {
    u8 pad_000[0x450];
    Q5sEngDpurVec items;    /* +0x450 */
};

extern "C" void ts4_drop_inactive_entries_8863DC80(Q5sEngDpurOwner *self)
{
    Q5sEngDpurEntry **it = self->items.first;
    while (self->items.last != it) {
        Q5sEngDpurEntry *p = *it;
        if (p->active == 0) {
            lbl_88D45B38->Free(p->buf10);
            lbl_88D45B38->Free(p->buf14);
            ts4_destroy_owned_object(p->obj);
            ts4_tsu_cleanup_end(p);
            self->items.erase(it);
        } else {
            ++it;
        }
    }
    ts4_pend_purge_8863CE58(self);
}
