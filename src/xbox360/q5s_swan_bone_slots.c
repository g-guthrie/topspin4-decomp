/* q5s_swan (round 2): bone slot refresh of the swing animation engine. LTCG route, /Oc.
 *
 * 0x886DCCB0: walks a self-relative array of 0x30-byte bone-slot records ({int off; int count}, end computed
 * before begin). For each record: resolves the position slot (+0x14) through a null handle {0, 0xFFFFF, 0},
 * transforms the record's local position (+0x00) by the rig skeleton (rig +0x70) for bone +0x2C and stores it
 * into the slot; then resolves the row slot (+0x20) and, when present, fills it with the bone's matrix row.
 * Caller: the engine update (racket-hand nodes, state+0x210; see drafts/gp7_engine_update.c).
 *
 * Codegen: the two null handles must be two separate locals (h, h2). With one reused handle the compiler
 * keeps a single hoisted 8-byte `ld` and a single zero register; the target hoists two (stack 0x50 and 0x60).
 */
#include "include/ts4/ts4.h"
#include "vx1_vector.h"

typedef struct Ts4Handle12 { unsigned int a, b, c; } Ts4Handle12;

typedef struct Q5sSwanBoneSlot {
    __vector4 pos;          /* +0x00 local position */
    char pad_10[4];
    char slot_pos[0xC];     /* +0x14 position slot handle */
    char slot_row[0xC];     /* +0x20 matrix row slot handle */
    unsigned int bone;      /* +0x2C */
} Q5sSwanBoneSlot;

typedef struct Q5sSwanBoneSlotArr { int off; int count; } Q5sSwanBoneSlotArr;
typedef struct Q5sSwanRig { char pad[0x70]; char skel[1]; } Q5sSwanRig;
typedef struct Q5sSwanBoneSlotOwner { char pad[0x2c]; Q5sSwanRig *rig; } Q5sSwanBoneSlotOwner;

extern void *ts4_if_call_seq_fn_8892EE88_8817F5E0(void *obj, Ts4Handle12 h);
extern unsigned int ts4_call_seq_u32_off24_886459A8(void *skel, unsigned int bone, __vector4 *pos);
extern void ts4_get_matrix_row_88645348(void *skel, unsigned int bone, void *out, unsigned char flag);

static __inline Q5sSwanBoneSlot *q5s_slot_end(Q5sSwanBoneSlotArr *a)
{
    Q5sSwanBoneSlot *e = 0;
    if (a->off != -1)
        e = (Q5sSwanBoneSlot *)((char *)a + (a->count * 0x30 + a->off));
    return e;
}

static __inline Q5sSwanBoneSlot *q5s_slot_begin(Q5sSwanBoneSlotArr *a)
{
    Q5sSwanBoneSlot *e = 0;
    if (a->off != -1)
        e = (Q5sSwanBoneSlot *)((char *)a + a->off);
    return e;
}

/* Swing_DLL.xex 0x886DCCB0 */
void ts4_swan_bone_slots_update_886DCCB0(Q5sSwanBoneSlotOwner *self, Q5sSwanBoneSlotArr *arr)
{
    Q5sSwanBoneSlot *end = q5s_slot_end(arr);
    Q5sSwanBoneSlot *e;
    for (e = q5s_slot_begin(arr); e != end; e++) {
        Ts4Handle12 h, h2;
        __vector4 *slot;
        void *row;
        __vector4 tmp;
        h.a = 0; h.b = 0xFFFFF; h.c = 0;
        slot = (__vector4 *)ts4_if_call_seq_fn_8892EE88_8817F5E0(e->slot_pos, h);
        tmp = e->pos;
        ts4_call_seq_u32_off24_886459A8(self->rig->skel, e->bone, &tmp);
        *slot = tmp;
        h2.a = 0; h2.b = 0xFFFFF; h2.c = 0;
        row = ts4_if_call_seq_fn_8892EE88_8817F5E0(e->slot_row, h2);
        if (row)
            ts4_get_matrix_row_88645348(self->rig->skel, e->bone, row, 0);
    }
}
