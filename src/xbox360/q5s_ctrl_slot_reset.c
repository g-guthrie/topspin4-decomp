/* Q5S ctrl: slot-table reset. LTCG route (/Oc + pp1_pool_primer.c). */

/* Self-relative slot table: slot i lives at (char *)table + table->offset + i * sizeof(slot). */
typedef struct Q5sCtrlSlot { int value; unsigned int hash; } Q5sCtrlSlot;
typedef struct Q5sCtrlSlotTable { int offset; unsigned int count; char pad08[4]; int filled; } Q5sCtrlSlotTable;
typedef struct Q5sCtrlFlags12 { unsigned char f[12]; } Q5sCtrlFlags12;
typedef struct Q5sCtrlShared { char pad000[0x2f0]; Q5sCtrlFlags12 flags; } Q5sCtrlShared;
typedef struct Q5sCtrlCtx { char pad00[0x44]; Q5sCtrlShared *shared; } Q5sCtrlCtx;
typedef struct Q5sCtrlSlotOwner {
    char pad00[0x1c];
    Q5sCtrlCtx *ctx;          /* +0x1c */
    char pad20[0x28 - 0x20];
    Q5sCtrlSlotTable *table;  /* +0x28 */
} Q5sCtrlSlotOwner;

static void q5s_ctrl_flags12_clear(Q5sCtrlFlags12 *f)
{
    f->f[0] = 0; f->f[1] = 0; f->f[2] = 0; f->f[3] = 0; f->f[4] = 0; f->f[5] = 0;
    f->f[6] = 0; f->f[7] = 0; f->f[8] = 0; f->f[9] = 0; f->f[10] = 0; f->f[11] = 0;
}

static Q5sCtrlSlot *q5s_ctrl_slot_at(Q5sCtrlSlotTable *t, unsigned int i)
{
    return (Q5sCtrlSlot *)((char *)t + i * sizeof(Q5sCtrlSlot) + t->offset);
}

/* Swing_DLL.xex 0x886643F8: set every slot's name hash to the empty-name hash 0x968230B3, clear the twelve
 * per-slot flags in the shared state and zero the table's fill count.
 * The three dead locals set the OP1 symbol numbering that gives the target's (i*8 + table) + offset add order
 * (docs/agents/matching-tips.md, "Self-relative add order"; found with tools/operand_order_pad.py, 3 pads). */
void ts4_ctrl_reset_slot_table_886643F8(Q5sCtrlSlotOwner *o)
{
    int pad0 = 0, pad1 = 0, pad2 = 0;
    unsigned int i;
    unsigned int n = o->table->count;
    for (i = 0; i < n; i++)
        q5s_ctrl_slot_at(o->table, i)->hash = 0x968230B3;
    q5s_ctrl_flags12_clear(&o->ctx->shared->flags);
    o->table->filled = 0;
    (void)pad0; (void)pad1; (void)pad2;
}
