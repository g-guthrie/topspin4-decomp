/* Engine manager (lbl_88D45B1C): look up a registered object by id under the manager's lock
 * (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

struct Ts4MgrLock {
    virtual void v0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};
struct Ts4MgrItem { u32 f0; u32 id; };           /* id at +0x4 */
struct Ts4MgrTable {
    char pad_00[0x88];
    Ts4MgrItem **first;                          /* +0x88 */
    Ts4MgrItem **last;                           /* +0x8C */
};
struct Ts4Mgr {
    u32 f0;
    Ts4MgrTable *table;                          /* +0x4 */
    char pad_08[0x27C];
    Ts4MgrLock lock;                             /* +0x284 */
};
extern "C" Ts4Mgr *lbl_88D45B1C;

/* 0x8860BB30: service lookup by key (id at +0x4 of each registered service). */
extern "C" Ts4MgrItem *ts4_find_service(u32 id)
{
    Ts4MgrLock *l = &lbl_88D45B1C->lock;
    Ts4MgrItem **it;
    Ts4MgrItem **end;
    l->Lock();
    end = lbl_88D45B1C->table->last;
    for (it = lbl_88D45B1C->table->first; it != end; ++it) {
        Ts4MgrItem *p = *it;
        if (id == p->id) {
            l->Unlock();
            return p;
        }
    }
    l->Unlock();
    return 0;
}
