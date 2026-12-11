/* Service table (lbl_88D45B38 object): 0x8C keyed slots at +0x30, an entry-pointer vector at
 * +0x24/+0x28 and a lock object at +0x2DD0 (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

struct Ts4SvcLock {
    virtual void slot0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};

struct Ts4SvcSized {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual int Size();                          /* +0x14 */
};

struct Ts4SvcEntry {
    char pad_000[0x204];
    u32 id;                                      /* +0x204 */
    Ts4SvcSized *data;                           /* +0x208 */
};

struct Ts4SvcSlot {
    int key;
    u32 id;
};

struct Ts4SvcTable {
    char pad_000[0x24];
    Ts4SvcEntry **first;                         /* +0x24 */
    Ts4SvcEntry **last;                          /* +0x28 */
    char pad_02c[4];
    Ts4SvcSlot slots[0x8C];                      /* +0x30 */
    char pad_490[0x2DD0 - 0x490];
    Ts4SvcLock lock;                             /* +0x2DD0 */
};

/* 0x8860E208: under the lock, for every slot keyed `key` add Size() + 0x4C of each entry with the
 * slot's id; returns the total. */
extern "C" int ts4_svc_sum_entry_sizes_8860E208(Ts4SvcTable *t, int key)
{
    int total;
    Ts4SvcEntry **last;
    int i;
    t->lock.Lock();
    total = 0;
    last = t->last;
    for (i = 0; i < 0x8C; i++) {
        if (t->slots[i].key == key) {
            u32 id = t->slots[i].id;
            Ts4SvcEntry **p;
            for (p = t->first; p != last; ++p) {
                if (id == (*p)->id)
                    total += (*p)->data->Size() + 0x4C;
            }
        }
    }
    t->lock.Unlock();
    return total;
}
