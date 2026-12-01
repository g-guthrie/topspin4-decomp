/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_watch_remove.json.
 *
 * 0x88622268: under the list's lock (object at +0x2DD0, virtual Lock/Unlock at slots 1/2), delete every item
 * whose key (+0x204) equals `key` and erase it from the pointer vector at +0x24 (memmove the tail down).
 * The item destructor frees its buffer (+0x20C) and deletes its owned object (+0x208) when that is set;
 * the item memory goes back to the engine heap (lbl_88D45B38: owning sub-heap, else the fallback at +0x24).
 * Codegen: `delete *it` (re-read through the iterator) keeps the item null test; a named `p` used for the
 * key compare lets MSVC drop it.
 */
typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
typedef int ts4_iptr;
#else
typedef long ts4_iptr;
#endif

extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);

struct Ts4HeapRoot {
    char pad_00[0x24];
    void *fallback;
    void Free(void *p);
};
extern "C" Ts4HeapRoot *lbl_88D45B38;
extern "C" void *ts4_find_range_owner_8860D360(Ts4HeapRoot *heap, void *p);
extern "C" void ts4_node_visit_8860DBC8(void *owner, void *p);

inline void Ts4HeapRoot::Free(void *p)
{
    if (p) {
        void *r = ts4_find_range_owner_8860D360(this, p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(fallback, p);
    }
}

struct Ts4Deletable {
    virtual void Delete(int flags);
};

struct Ts4Lock {
    virtual void slot0();
    virtual void Lock();
    virtual void Unlock();
};

struct Ts4WatchItem {
    char pad_000[0x204];
    u32 key;                 /* +0x204 */
    ts4_iptr obj;            /* +0x208 owned object, tested as an int (cmpwi) */
    void *buf;               /* +0x20C */
    ~Ts4WatchItem()
    {
        if (obj) {
            lbl_88D45B38->Free(buf);
            Ts4Deletable *o = (Ts4Deletable *)obj;
            if (o) o->Delete(1);
        }
    }
    void operator delete(void *p) { lbl_88D45B38->Free(p); }
};

struct Ts4WatchList {
    char pad_000[0x24];
    struct Vec { Ts4WatchItem **first; Ts4WatchItem **last; } items; /* +0x24 */
    char pad_02c[0x2dd0 - 0x2c];
    Ts4Lock lock;            /* +0x2DD0 */
};

extern "C" void ts4_watch_list_remove_key_88622268(Ts4WatchList *self, u32 key)
{
    u8 found;
    Ts4Lock *lk = &self->lock;
    Ts4WatchList::Vec *v;
    lk->Lock();
    v = &self->items;
    do {
        Ts4WatchItem **it;
        Ts4WatchItem **end = self->items.last;
        found = 0;
        for (it = v->first; it != end; ++it) {
            if (key == (*it)->key) {
                delete *it;
                Ts4WatchItem **next = it + 1;
                if (next != v->last)
                    fn_88562DC0(it, next, (char *)v->last - (char *)next);
                --v->last;
                found = 1;
                break;
            }
        }
    } while (found);
    lk->Unlock();
}
