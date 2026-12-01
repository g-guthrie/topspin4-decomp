/* 0x888C9B30: under the owner's lock, find the 0xC0BA51F5 track, collect its per-slot entries, step it,
 * then start or release every collected slot and step it again. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldSlotSync_Lock {
    virtual void s0();
    virtual void Enter();     /* slot 1 */
    virtual void Leave();     /* slot 2 */
};

struct Q5sWorldSlotSync_Entry {
    char pad0[0x44];
    int slot;                 /* +0x44 */
};

struct Q5sWorldSlotSync_Track {
    char pad0[0x14];
    u32 kind;                         /* +0x14 */
    char pad18[4];
    Q5sWorldSlotSync_Entry **begin;   /* +0x1C */
    Q5sWorldSlotSync_Entry **end;     /* +0x20 */
};

struct Q5sWorldSlotSync_Owner {
    char pad0[0x40];
    Q5sWorldSlotSync_Track **begin;   /* +0x40 */
    Q5sWorldSlotSync_Track **end;     /* +0x44 */
    char pad48[0x14];
    Q5sWorldSlotSync_Lock lock;       /* +0x5C */
    char pad60[0x1D];
    u8 synced;                        /* +0x7D */
};

struct Q5sWorldSlotSync_SlotDesc {
    char pad0[8];
    u8 mode;                          /* +0x08 */
    char pad9[3];
};

struct Q5sWorldSlotSync_Descs {
    int off;
    u32 count;
    Q5sWorldSlotSync_SlotDesc *at(u32 i) { return (Q5sWorldSlotSync_SlotDesc *)((char *)((Q5sWorldSlotSync_SlotDesc *)this + i) + off); }
};

struct Q5sWorldSlotSync_Config {
    char pad0[0x30];
    u32 steps_before;                 /* +0x30 */
    int steps_after;                  /* +0x34 */
    char pad38[0x30];
    Q5sWorldSlotSync_Descs descs;     /* +0x68 */
};

struct Q5sWorldSlotSync_Root {
    char pad0[0x24];
    Q5sWorldSlotSync_Config *config;  /* +0x24 */
    char pad28[0xC];
    Q5sWorldSlotSync_Owner *owner;    /* +0x34 */
};

struct Q5sWorldSlotSync_Vec {
    Q5sWorldSlotSync_Entry **first;
    Q5sWorldSlotSync_Entry **last;
    u32 size() const { return last - first; }
};

struct Q5sWorldSlotSync_Self {
    void *unk0;
    Q5sWorldSlotSync_Root *root;      /* +0x04 */
    char pad8[0xB0];
    Q5sWorldSlotSync_Vec active;      /* +0xB8 */
};

extern "C" void ts4_u32_vec_push_back_881898E8(void *vec, void *value);
extern "C" void ts4_repeat_step_88879DA0(Q5sWorldSlotSync_Track *t, u32 n);
extern "C" void fn_888C99E0(Q5sWorldSlotSync_Self *self, u32 slot);
extern "C" void ts4_slot_release_888C9940(Q5sWorldSlotSync_Self *self, u32 slot);

static inline Q5sWorldSlotSync_Track *q5s_world_slot_sync_find_track(Q5sWorldSlotSync_Owner *o, u32 kind)
{
    for (Q5sWorldSlotSync_Track **it = o->begin; it != o->end; ++it) {
        Q5sWorldSlotSync_Track *t = *it;
        if (t != 0 && t->kind == kind)
            return t;
    }
    return 0;
}

static inline Q5sWorldSlotSync_Entry *q5s_world_slot_sync_find_entry(Q5sWorldSlotSync_Track *t, int slot)
{
    for (Q5sWorldSlotSync_Entry **it = t->begin; it != t->end; ++it) {
        if ((*it)->slot == slot)
            return *it;
    }
    return 0;
}

extern "C" void ts4_world_slots_sync_888C9B30(Q5sWorldSlotSync_Self *self)
{
    int op1_pad0 = 0;   /* dead local: shifts the OP1 symbol numbering so descs.at() adds (i*12 + hdr) first (operand_order_pad.py) */
    Q5sWorldSlotSync_Lock *lock = &self->root->owner->lock;
    lock->Enter();
    Q5sWorldSlotSync_Track *track = q5s_world_slot_sync_find_track(self->root->owner, 0xC0BA51F5);
    for (u32 i = 0; i < self->root->config->descs.count; ++i) {
        Q5sWorldSlotSync_Entry *e = q5s_world_slot_sync_find_entry(track, i);
        if (e != 0)
            ts4_u32_vec_push_back_881898E8(&self->active, &e);
    }
    u32 n = self->root->config->steps_before;
    if (n > 600)
        n = 600;
    ts4_repeat_step_88879DA0(track, n);
    for (u32 i = 0; i < self->active.size(); ++i) {
        if ((long)self->active.first[i] != 0) {
            if (self->root->config->descs.at(i)->mode == 1)
                fn_888C99E0(self, i);
            else
                ts4_slot_release_888C9940(self, i);
        }
    }
    int m = self->root->config->steps_after;
    if (m > 600)
        m = 600;
    ts4_repeat_step_88879DA0(track, m);
    self->root->owner->synced = 1;
    lock->Leave();
}
