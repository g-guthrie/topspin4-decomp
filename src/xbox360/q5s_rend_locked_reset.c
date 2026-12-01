/* Renderer objects that reset shared state under the manager lock (manager singleton lbl_88D45A60,
 * lock sub-object at +0x204 with enter = slot 1, leave = slot 2). LTCG route, /Oc; the callee
 * ts4_vec204_move_tail_881B9148 must not be in the link context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4RendLock Ts4RendLock;
typedef struct Ts4RendLockVt {
    void *slot_00;
    void (*enter)(Ts4RendLock *lock);       /* +0x04 V 8877D0E8 */
    void (*leave)(Ts4RendLock *lock);       /* +0x08 V 8877D0E8 */
} Ts4RendLockVt;
struct Ts4RendLock { Ts4RendLockVt *vt; };

typedef struct Ts4RendHandle { u32 node, offset, extra; } Ts4RendHandle;   /* null = {0, 0xFFFFF, 0} */

typedef struct Ts4RendMgr {
    char pad_0000[0x1CC];
    Ts4RendHandle current;  /* +0x1CC V 8877D0E8: reset to the null handle */
    char pad_01D8[0xC];
    u32 f_1E4;              /* +0x1E4 V 8877D0E8: cleared */
    char pad_01E8[0x1C];
    Ts4RendLock lock;       /* +0x204 V 8877D0E8 */
} Ts4RendMgr;

typedef struct Ts4RendEngine { char pad_0000[0x27C]; u32 frame; /* +0x27C V 886F5FB0 8877D0E8 */ } Ts4RendEngine;
typedef struct Ts4RendStats { char pad_0000[0x104]; u32 frame; /* +0x104 V 8877D0E8 */ } Ts4RendStats;

extern Ts4RendMgr *lbl_88D45A60;
extern Ts4RendEngine *lbl_88D45B1C;
extern Ts4RendStats *lbl_88D41FC4;
extern void ts4_vec204_move_tail_881B9148(void *vec);

/* Object of vtable lbl_880EF930 (same shape as the owner of ts4_owned_vec_destroy_8861A720). */
typedef struct Ts4RendOwner880EF930 {
    u8 pad_0000[8];
    u8 flag;                /* +0x08 V 8877D0E8 */
    u8 pad_0009[7];
    u8 items[0x14];         /* +0x10 V 8877D0E8: vector emptied by ts4_vec204_move_tail_881B9148 */
} Ts4RendOwner880EF930;

/* 0x8877D0E8 (virtual slot +0x14 of lbl_880EF930): under the manager lock, stamp the current engine
 * frame into lbl_88D41FC4+0x104, null the manager's current handle, clear this object's flag and empty its
 * item vector. */
void ts4_rend_owner_reset_locked_8877D0E8(Ts4RendOwner880EF930 *self)
{
    Ts4RendLock *lock = &lbl_88D45A60->lock;
    lock->vt->enter(lock);
    lbl_88D41FC4->frame = lbl_88D45B1C->frame;
    lbl_88D45A60->current.node = 0;
    lbl_88D45A60->current.extra = 0;
    lbl_88D45A60->current.offset = 0xfffff;
    lbl_88D45A60->f_1E4 = 0;
    self->flag = 0;
    ts4_vec204_move_tail_881B9148(self->items);
    lock->vt->leave(lock);
}
