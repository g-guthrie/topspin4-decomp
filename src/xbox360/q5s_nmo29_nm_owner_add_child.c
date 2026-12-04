/* 0x881DF058: add a child to an owner (q5s_nmo29). Notifies the owner (vt +0x50 with 1), stores the owner in
 * child +0xC, takes a temporary reference on the child, appends a counted copy to the owner's pointer vector at
 * +0x54 (reserve count+1, placement-checked slot, returns the old count), drops the temporary reference, then
 * runs fn_881DFA08(owner, owner->f2c) and returns the new child's index.
 * Route: ltcg, /Oc. Matched first try with the push_back as a static inline taking `T **value`.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_owner_add_child.c ts4_owner_add_child_881DF058=0x881DF058 --flags /Oc */
typedef unsigned int u32;
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
typedef struct Q5sNmo29ChVec { u32 p0; void **data; u32 count; u32 cap; } Q5sNmo29ChVec;
typedef struct Q5sNmo29ChOwner Q5sNmo29ChOwner;
typedef struct Q5sNmo29ChOwnerVt { void *m[20]; void (*touch)(Q5sNmo29ChOwner *o, int on); } Q5sNmo29ChOwnerVt;
typedef struct Q5sNmo29ChItem { void *vt; long refs; u32 f8; Q5sNmo29ChOwner *owner; } Q5sNmo29ChItem;
struct Q5sNmo29ChOwner { Q5sNmo29ChOwnerVt *vt; u32 pad[10]; u32 f2c; u32 pad2[9]; Q5sNmo29ChVec items; };
extern void ts4_pv_reserve_881F25F0(Q5sNmo29ChVec *v, u32 n);
extern long ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern void fn_881DFA08(Q5sNmo29ChOwner *o, u32 x);

static __inline u32 q5s_nmo29_ch_push(Q5sNmo29ChVec *v, Q5sNmo29ChItem **value)
{
    Q5sNmo29ChItem **slot;
    ts4_pv_reserve_881F25F0(v, v->count + 1);
    slot = (Q5sNmo29ChItem **)(v->data + v->count);
    if (slot != 0) {
        *slot = *value;
        _InterlockedIncrement(&(*value)->refs);
    }
    return v->count++;
}

u32 ts4_owner_add_child_881DF058(Q5sNmo29ChOwner *self, Q5sNmo29ChItem *item)
{
    u32 idx;
    self->vt->touch(self, 1);
    item->owner = self;
    _InterlockedIncrement(&item->refs);
    idx = q5s_nmo29_ch_push(&self->items, &item);
    ts4_if_atomic_interlocked_dec_881876D0(item);
    fn_881DFA08(self, self->f2c);
    return idx;
}
