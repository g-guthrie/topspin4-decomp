/* Q5S eng r15: under the engine lock (lbl_88D45B1C + 0x284), set the object's id and add the object to the
 * module list (vector at +0x88 of lbl_88D45B1C->modules) unless it is already there (0x88617788). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sEngMregLock;
typedef struct Q5sEngMregLockVt {
    void (*slot0)(struct Q5sEngMregLock *);
    void (*enter)(struct Q5sEngMregLock *);
    void (*leave)(struct Q5sEngMregLock *);
} Q5sEngMregLockVt;
typedef struct Q5sEngMregLock { const Q5sEngMregLockVt *vt; } Q5sEngMregLock;
typedef struct Q5sEngMregObj { u32 f0; u32 id; } Q5sEngMregObj;
typedef struct Q5sEngMregVec { Q5sEngMregObj **first; Q5sEngMregObj **last; Q5sEngMregObj **end; } Q5sEngMregVec;
typedef struct Q5sEngMregMods { u8 pad_00[0x88]; Q5sEngMregVec list; } Q5sEngMregMods;
typedef struct Q5sEngMregRoot {
    u32 f0;
    Q5sEngMregMods *mods;        /* +0x4 */
    u8 pad_08[0x284 - 8];
    Q5sEngMregLock lock;         /* +0x284 */
} Q5sEngMregRoot;

extern Q5sEngMregRoot *lbl_88D45B1C;
void ts4_u32_vec_push_back_881898E8(Q5sEngMregVec *v, Q5sEngMregObj **val);

static __forceinline Q5sEngMregObj **q5s_eng_mreg_find(Q5sEngMregObj **first, Q5sEngMregObj **last, Q5sEngMregObj *val)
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

/* 0x88617788 */
void ts4_module_register_88617788(Q5sEngMregObj *obj, u32 id)
{
    Q5sEngMregLock *lock = &lbl_88D45B1C->lock;
    Q5sEngMregObj **last;
    lock->vt->enter(lock);
    obj->id = id;
    last = lbl_88D45B1C->mods->list.last;
    if (q5s_eng_mreg_find(lbl_88D45B1C->mods->list.first, last, obj) == last) {
        Q5sEngMregObj *o = obj;
        ts4_u32_vec_push_back_881898E8(&lbl_88D45B1C->mods->list, &o);
    }
    lock->vt->leave(lock);
}
