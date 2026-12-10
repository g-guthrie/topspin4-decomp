/* Swing_DLL.xex 0x888D66C8: publish the formatted save name of slot i
 * (0xb0-byte slots in a self-relative table) to the watch manager.
 * Supersedes the equivalent version in eq_q5_gameplay_small_c.c.
 *
 * Codegen notes: the manager and the name go through named locals in a block
 * (argument-move order); the five pad locals shift the function-local symbol
 * number of the slot address so the adds come out as (i*0xb0 + table) + off
 * (period-8 operand-order rule, docs/agents/near-misses/OP1.md). */
typedef unsigned int u32;

typedef struct Q5f2cSaveSlot { char pad0[0xc]; u32 id; char pad10[0xa0]; } Q5f2cSaveSlot;
typedef struct Q5f2cSaveTable { int off; } Q5f2cSaveTable;
typedef struct Q5f2cSaveOwner { char pad0[0x1c]; Q5f2cSaveTable *slots; } Q5f2cSaveOwner;

extern void ts4_format_save_name_888677D0(u32 id, char *out);
extern void *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_watch_register_path_886223B0(void *mgr, u32 i, char *name);

void ts4_save_slot_publish_name_888D66C8(Q5f2cSaveOwner *self, u32 i)
{
    char name[0x200];
    int pad0 = 0;
    int pad1 = 0;
    int pad2 = 0;
    int pad3 = 0;
    int pad4 = 0;
    Q5f2cSaveTable *t = self->slots;
    Q5f2cSaveSlot *s = (Q5f2cSaveSlot *)((char *)t + i * sizeof(Q5f2cSaveSlot));
    s = (Q5f2cSaveSlot *)((char *)s + t->off);
    ts4_format_save_name_888677D0(s->id, name);
    {
        void *m = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
        char *n = name;
        ts4_watch_register_path_886223B0(m, i, n);
    }
    (void)pad0;
    (void)pad1;
    (void)pad2;
    (void)pad3;
    (void)pad4;
}
