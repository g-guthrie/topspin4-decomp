/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8). Route: LTCG (/Oc).
 * 0x886220F8: sister of 0x88622268 keyed by an int id at +0x210: under the lock at +0x2DD0 delete and erase every
 * item with that id, then reset (to -1) every one of the 0x8C slots at +0x30 that still names it.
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

struct EngIdItem {
    char pad_000[0x208];
    ts4_iptr obj;            /* +0x208 owned object, tested as an int (cmpwi) */
    void *buf;               /* +0x20C */
    int id;                  /* +0x210 */
    ~EngIdItem()
    {
        if (obj) {
            lbl_88D45B38->Free(buf);
            Ts4Deletable *o = (Ts4Deletable *)obj;
            if (o) o->Delete(1);
        }
    }
    void operator delete(void *p) { lbl_88D45B38->Free(p); }
};

struct EngIdSlot { int id; u32 v; };

struct EngIdList {
    char pad_000[0x24];
    struct Vec { EngIdItem **first; EngIdItem **last; } items; /* +0x24 */
    char pad_02c[0x30 - 0x2c];
    EngIdSlot slots[0x8c];   /* +0x30 */
    char pad_490[0x2dd0 - 0x490];
    Ts4Lock lock;            /* +0x2DD0 */
};

extern "C" void ts4_id_list_remove_886220F8(EngIdList *self, int id)
{
    u8 found;
    Ts4Lock *lk = &self->lock;
    EngIdList::Vec *v;
    int i;
    lk->Lock();
    v = &self->items;
    do {
        EngIdItem **it;
        EngIdItem **end = self->items.last;
        found = 0;
        for (it = v->first; it != end; ++it) {
            if (id == (*it)->id) {
                delete *it;
                EngIdItem **next = it + 1;
                if (next != v->last)
                    fn_88562DC0(it, next, (char *)v->last - (char *)next);
                --v->last;
                found = 1;
                break;
            }
        }
    } while (found);
    for (i = 0; i < 0x8c; ++i)
        if (self->slots[i].id == id)
            self->slots[i].id = -1;
    lk->Unlock();
}
