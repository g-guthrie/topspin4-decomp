/* nearmiss: 55 off (fn_check_ltcg /Oc, pool primer); concrete blocker: the unrolled std::find loop folds the pointer step into
 * lwzu 4 (three per trip) where the target keeps addi r3,4 + lwz 0(r3) and is 0xC bytes longer; everything else (vtable
 * store, lock, find tail, erase with memmove, unlock) lines up. Tried: ref/value/functor compare, goto-done form,
 * first += 1, iterator class, 4-byte struct elements, plain C: all give the same lwzu loop. */
/* Engine services registered with the manager (lbl_88D45B1C): base destructor that unregisters the service from the
 * manager's service vector under the manager's lock (eng subsystem, Q5S round 3). */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct EngService;

struct EngMgrLock {
    virtual void v0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};
struct EngServiceVec {
    EngService **first;
    EngService **last;
};
struct EngMgrTable {
    char pad_00[0x88];
    EngServiceVec services;                      /* +0x88 */
};
struct EngMgr {
    u32 f0;
    EngMgrTable *table;                          /* +0x4 */
    char pad_08[0x27C];
    EngMgrLock lock;                             /* +0x284 */
};
struct EngService {
    void *vt;
};
extern "C" EngMgr *lbl_88D45B1C;
extern "C" char lbl_880F78D4[];
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */

static __forceinline EngService **eng_find(EngService **first, EngService **last, EngService *const &val)
{
    int trip = (int)(last - first) >> 2;
    for (; trip > 0; --trip) {
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*first == val) return first;
        ++first;
    case 2:
        if (*first == val) return first;
        ++first;
    case 1:
        if (*first == val) return first;
    case 0:
    default:
        return last;
    }
}

static __forceinline void eng_erase(EngServiceVec *v, EngService **pos)
{
    EngService **next = pos + 1;
    if (v->last != next)
        fn_88562DC0(pos, next, (u32)((char *)v->last - (char *)next));
    --v->last;
}

/* 0x8860BBD8 */
extern "C" void ts4_service_base_dtor_8860BBD8(EngService *self)
{
    EngMgrLock *l;
    EngService **last;
    EngService **it;
    self->vt = lbl_880F78D4;
    l = &lbl_88D45B1C->lock;
    l->Lock();
    last = lbl_88D45B1C->table->services.last;
    it = eng_find(lbl_88D45B1C->table->services.first, last, self);
    if (it != last)
        eng_erase(&lbl_88D45B1C->table->services, it);
    l->Unlock();
}
