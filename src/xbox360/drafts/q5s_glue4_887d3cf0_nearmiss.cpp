/* nearmiss: 11 off; tail scheduling: the target loads the 0.5f threshold (lbl_8814B910) right after st->timer, ours after the timers base. Reaching 11 needed volatile on both the st->value store and the st->timer read (without them the timer load is hoisted above the value store: 21 off). perm_auto 300 s on the helper found nothing. Likely blocker: the original type/alias shape that stops the hoist (st->timer probably reached through another pointer type). */
/* Swing_DLL.xex glue 0x887D3CF0: refresh a slot-state record from its owner's current set: whether the slot is
 * the set's first/second marker, whether the slot's entry key still matches, the derived flag combinations,
 * the entry value, and the slot's timer verdict hash (elapsed against the 0.5 threshold). */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct GlueSlotEntry { int key; u32 value; } GlueSlotEntry;   /* 8 bytes */

typedef struct GlueSlotSetHdr {
    char pad_0000[0x20];
    Ts4RelArray12 entries;                  /* +0x20 GlueSlotEntry */
    int second;                             /* +0x2C */
    char pad_0030[0x7C - 0x30];
    int first;                              /* +0x7C */
} GlueSlotSetHdr;

typedef struct GlueSlotTimer {              /* 0x140 bytes */
    char pad_0000[0x10];
    float stamp;                            /* +0x10 */
    char pad_0014[0x140 - 0x14];
} GlueSlotTimer;

typedef struct GlueSlotTimers {
    char pad_0000[0x104];
    Ts4RelArray12 timers;                   /* +0x104 GlueSlotTimer */
} GlueSlotTimers;

typedef struct GlueSlotOwner2 {
    char pad_0000[0xA8];
    GlueSlotSetHdr *set;                    /* +0xA8 */
    char pad_00ac[0x11C - 0xAC];
    GlueSlotTimers *timers;                 /* +0x11C */
} GlueSlotOwner2;

typedef struct GlueSlotState {
    char pad_0000[0x5C];
    u32 value;                              /* +0x5C */
    int timer;                              /* +0x60 */
    int slot;                               /* +0x64 */
    int key;                                /* +0x68 */
    char pad_006c[0x76 - 0x6C];
    bool is_first;                            /* +0x76 */
    u8 pad_0077;
    bool is_second;                           /* +0x78 */
    u8 second_kept;                         /* +0x79 */
    u8 second_lost;                         /* +0x7A */
    u8 other_kept;                          /* +0x7B */
    u8 other_lost;                          /* +0x7C */
    char pad_007d[0xAC - 0x7D];
    u32 verdict;                            /* +0xAC */
} GlueSlotState;

extern "C" const float g_ts4_script_constants[];
extern "C" const float lbl_8814B910;                   /* 0.5f */

static __inline GlueSlotTimer *glue_slot_timer(Ts4RelArray12 *a, int i)
{
    return (GlueSlotTimer *)((char *)a + (i * (int)sizeof(GlueSlotTimer) + a->offset));
}

static __inline GlueSlotEntry *glue_slot_entry(Ts4RelArray12 *a, int i)
{
    return (GlueSlotEntry *)((char *)a + a->offset) + i;
}

static __inline void glue_slot_state_verdict(GlueSlotOwner2 *self, GlueSlotState *st)
{
    float now = g_ts4_script_constants[0];
    float limit = lbl_8814B910;
    if (!(now - glue_slot_timer(&self->timers->timers, *(int volatile *)&st->timer)->stamp > limit))
        st->verdict = 0xAAC53E41u;
    else
        st->verdict = 0x51374B6Bu;
}

extern "C" void ts4_glue_slot_state_refresh_887D3CF0(GlueSlotOwner2 *self, GlueSlotState *st)
{
    int slot = st->slot;
    st->is_first = self->set->first == slot;
    st->is_second = self->set->second == slot;
    st->second_kept = st->is_second && glue_slot_entry(&self->set->entries, slot)->key == st->key;
    st->second_lost = st->is_second && !st->second_kept;
    st->other_kept = !st->is_second && glue_slot_entry(&self->set->entries, slot)->key == st->key;
    st->other_lost = !st->is_second && !st->other_kept;
    *(u32 volatile *)&st->value = glue_slot_entry(&self->set->entries, slot)->value;
    glue_slot_state_verdict(self, st);
}
