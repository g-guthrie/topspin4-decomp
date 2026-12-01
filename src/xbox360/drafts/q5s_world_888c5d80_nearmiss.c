/* nearmiss: 28 off; target hoists the -1 default id of the inlined 0x888C5C00 into r25 (li r25,-1 in the preheader, __savegprlr_25); our build re-materializes li r3,-1 in the arm (__savegprlr_26). Body otherwise identical. Tried if-form id, a hoisted const local, a def-parameter helper.
 * check: fn_check_ltcg.py <abs> ts4_pad_zero_all_888C5D80=0x888C5D80 --flags /Oc --include ts4_pad_record_find_88614938 --context src/xbox360/pr2_signin.c --context src/xbox360/q5s_res_pad_stick.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Q5W4Slot { u8 active; char pad[0x3b]; } Q5W4Slot;
typedef struct Q5W4PadSet {
    char pad0[0x54];
    Q5W4Slot slots[8];       /* +0x54, 0x3c apart */
} Q5W4PadSet;
typedef struct Q5W4StickOut Q5W4StickOut;
extern int ts4_pad_send_stick_888C5C00(Q5W4StickOut *o, int pad, float x, float y);

void ts4_pad_zero_all_888C5D80(Q5W4PadSet *self)
{
    unsigned int i;
    u8 ok = 1;
    for (i = 0; i < 8; i++) {
        if (self->slots[i].active)
            ok &= ts4_pad_send_stick_888C5C00((Q5W4StickOut *)self, i, 0.0f, 0.0f);
    }
    *((u8 *)self + 0x1fc) = ok;
}
