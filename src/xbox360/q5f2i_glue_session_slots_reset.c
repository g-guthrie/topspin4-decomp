/* Swing_DLL.xex 0x889B68A8 (glue): reset the session slot table. Does nothing while +0x0 is -1 or (after
 * clearing the option flag, 889B4418) +0xC is not -1. Binds the slot table on first use (service 0x82CE8C7A,
 * vslot 19 -> +0x10; record 0xAF3F8C5F of lbl_88D458F0 with the null handle -> +0x14), clears the `used`
 * byte (+0x99C) of every 0x9A0-byte slot of the self-relative table, zeroes +0x8/+0xC and notifies the
 * title server (889B5BE0). Plain route.
 * Codegen notes: the count is hoisted (`n = count; i != n` gives beq + mtctr) and the table is re-read per
 * iteration. The slot address add wants (index, rel) operand order, which follows the function-local symbol
 * number of `t` (matching-tips "Operand order of indexed add"): five dead locals shift it; no natural
 * arrangement of named locals or inline helpers was found (1 off without them). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iSrHandle { void *node; u32 offset; u32 extra; } Q5f2iSrHandle;
typedef struct Q5f2iSrSlot { char p0[0x99c]; u8 used; char p99d[3]; } Q5f2iSrSlot;
typedef struct Q5f2iSrTable { int rel; u32 count; } Q5f2iSrTable;
typedef struct Q5f2iSrSvc Q5f2iSrSvc;
struct Q5f2iSrSvcVt { void *s[19]; Q5f2iSrTable *(*resolve)(Q5f2iSrSvc *, u32 index); };
struct Q5f2iSrSvc { struct Q5f2iSrSvcVt *vt; };
typedef struct Q5f2iSrSelf { int f0; u32 f4; u32 f8; int fc; Q5f2iSrTable *table; void *rec; } Q5f2iSrSelf;
extern void *lbl_88D458F0;
extern void *g_ts4_title_server;
extern void ts4_glue_opt_set_flag_889B4418(u32 on);
extern void *ts4_find_service(u32 id);
extern void *ts4_hash_find_881AB900(void *table, u32 hash, Q5f2iSrHandle h);
extern void ts4_if_call_seq_fn_889B5A30_889B5BE0(void *server);
void ts4_glue_session_slots_reset_889B68A8(Q5f2iSrSelf *self);

void ts4_glue_session_slots_reset_889B68A8(Q5f2iSrSelf *self)
{
    int op1_pad0 = 0, op1_pad1 = 0, op1_pad2 = 0, op1_pad3 = 0, op1_pad4 = 0; /* local numbering (tools/operand_order_pad.py) */
    (void)op1_pad0; (void)op1_pad1; (void)op1_pad2; (void)op1_pad3; (void)op1_pad4;
    if (self->f0 == -1) return;
    ts4_glue_opt_set_flag_889B4418(0);
    if (self->fc != -1) return;
    if (!self->table) {
        Q5f2iSrSvc *svc = (Q5f2iSrSvc *)ts4_find_service(0x82CE8C7A);
        Q5f2iSrHandle h;
        void *rec;
        if (svc) self->table = svc->vt->resolve(svc, 0);
        h.node = 0;
        h.offset = 0xFFFFF;
        h.extra = 0;
        rec = ts4_hash_find_881AB900(lbl_88D458F0, 0xAF3F8C5F, h);
        if (rec) self->rec = rec;
    }
    if (self->table) {
        u32 i, n = self->table->count;
        for (i = 0; i != n; i++) {
            Q5f2iSrTable *t = self->table;
            int off = t->rel;
            ((Q5f2iSrSlot *)((char *)t + off))[i].used = 0;
        }
        self->f8 = 0;
        self->fc = 0;
        if (g_ts4_title_server) ts4_if_call_seq_fn_889B5A30_889B5BE0(g_ts4_title_server);
    }
}
