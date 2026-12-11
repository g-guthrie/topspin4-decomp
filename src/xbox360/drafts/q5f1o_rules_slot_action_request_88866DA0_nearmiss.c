/* nearmiss: 7 off (sweep best 6, perm best 7 after 177 candidates); blocker: store/constant scheduling of
 * the inlined action constructor only (0x88866EF8-0x88866F10: vt store vs ori, kind store vs hash store).
 * Everything else is exact on the LTCG route: /Oc, includes ts4_range_has_887E97E8,
 * ts4_range_remove_887E98F0, ts4_find_entry_by_alt_id_88866C30, ts4_find_entry_887EA1E0,
 * ts4_range_has_either_887E9860, ts4_node_dispatch_with_target_88613268, ts4_action_queue_add_887EA280;
 * contexts cx40_f.c, d1_big5_find_entry.c, cx40_c.c, cx40_ltcg_d.c, cx40_ctx_e.c, cx13_core_a.c,
 * q5s_nmo32_nm_action_queue_add.c, flags(/Ob1):q5s_cont_r6_u32_push.c, pp1_pool_primer.c (hs3_j.c left out).
 * Needed so far: `0 == a->state` (addi rX,rY,0 before cntlzw), `done = 0` assigned after `value = 0`
 * (done becomes the zero register), result/done as two variables, the find-entry body in context
 * (r4/r5 are not reloaded before the remove call). Swept 380 sub-object partitions of the constructor. */
/* Swing_DLL.xex 0x88866DA0 (rules): resolves the pending queue action for one 0x20-byte slot record.
 * The record (self-relative table at +0x214 of the owner at +0x24) names an entry; when the entry
 * has a usable id (+0x100): if an action of kind lbl_88C6BED0 for the local pad has finished,
 * report its outcome through `out`, take its value and remove it (returns 1); otherwise, unless one
 * is already queued, allocate a new action (0x38 bytes) and add it to the queue (lbl_88D45A0C).
 * Returns 1 when there is nothing to wait for. Plain route. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Queue Queue;
typedef struct Action {
    const void *vt;
    u32 f04;
    u32 f08;
    u8 f0c;
    u8 pad0d[3];
    u32 pad_index;   /* +0x10 */
    u32 kind;        /* +0x14 */
    u32 hash;        /* +0x18 */
    u32 f1c;
    u8 active;       /* +0x20 */
    u8 pad21[3];
    u32 entry_id;    /* +0x24 */
    u32 f28;
    u32 value;       /* +0x2c */
    u32 slot;        /* +0x30 */
    int state;       /* +0x34 */
} Action;
typedef struct Entry { char pad000[0x100]; u32 id; } Entry;
typedef struct SlotRec { char pad00[0x10]; u32 entry; char pad14[0xc]; } SlotRec;
typedef struct RelArray { int offset; } RelArray;
typedef struct Owner { char pad000[0x214]; RelArray slots; } Owner;
typedef struct Hold { char pad000[0x314]; u32 pad_index; } Hold;
typedef struct Self {
    char pad00[0x1d];
    u8 busy;         /* +0x1d */
    char pad1e[2];
    u32 saved_entry; /* +0x20 */
    Owner *owner;    /* +0x24 */
    void *table;     /* +0x28 */
} Self;

extern Hold *lbl_88D45A60;
extern Queue *lbl_88D45A0C;
extern void *lbl_88D45B38;
extern u32 lbl_88C6BED0;
extern const char lbl_880E4BA0[];
extern const char lbl_880E0788[];
extern Entry *ts4_find_entry_by_alt_id_88866C30(u32 id, void *table);
extern u8 ts4_range_has_887E97E8(Queue *q, u32 *kind, u32 pad, u32 key);
extern Action *ts4_find_entry_887EA1E0(Queue *q, u32 *kind, u32 pad);
extern u32 ts4_range_remove_887E98F0(Queue *q, u32 *kind, u32 pad, u32 key);
extern u8 ts4_range_has_either_887E9860(Queue *q, u32 *kind, u32 pad, u32 key);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 flags, u32 pool);
extern u8 ts4_action_queue_add_887EA280(Queue *q, Action *act, u32 key);
extern void ts4_set_flag_mirror_to_service_787_88865508(Self *self, int arg);

/* Inline constructor of the action: the base part is written through sub-object pointers
 * (header, pad word, key pair), the same shape as the out-of-line constructors of this family. */
typedef struct ActLinks { u32 f04; u32 f08; } ActLinks;
typedef struct ActPad { u8 f0c; u8 pad0d[3]; u32 pad_index; } ActPad;
typedef struct ActKind { u32 kind; u32 hash; u32 f1c; } ActKind;
static __inline void q5f1o_act_links(ActLinks *l) { l->f04 = 0; l->f08 = 0; }
static __inline void q5f1o_act_pad(ActPad *p, u32 pad) { p->f0c = 0; p->pad_index = pad; }
static __inline void q5f1o_act_kind2(ActKind *k, const u32 *kind) { k->kind = *kind; k->hash = 0xDFA2AFF1; }
static __inline void q5f1o_action_ctor(Action *a, u32 pad)
{
    q5f1o_act_links((ActLinks *)&a->f04);
    q5f1o_act_pad((ActPad *)&a->f0c, pad);
    a->vt = lbl_880E4BA0;
    q5f1o_act_kind2((ActKind *)&a->kind, &lbl_88C6BED0);
    a->f1c = 0;
    a->vt = lbl_880E0788;
    a->entry_id = 0;
    a->f28 = 0;
    a->value = 0;
    a->state = 7;
}

u8 fn_88866DA0(Self *self, u32 index, u8 *out)
{
    RelArray *arr = &self->owner->slots;
    SlotRec *rec = (SlotRec *)((char *)arr + arr->offset) + index;
    Entry *e = ts4_find_entry_by_alt_id_88866C30(rec->entry, self->table);
    u8 result = 1;
    if (e != 0 && e->id != 0x2CE33943 && e->id != 0) {
        u32 pad;
        u32 value;
        Queue *q;
        u8 done;
        pad = 0;
        if (lbl_88D45A60 != 0)
            pad = lbl_88D45A60->pad_index;
        self->busy = 1;
        q = lbl_88D45A0C;
        value = 0;
        done = 0;
        if (ts4_range_has_887E97E8(q, &lbl_88C6BED0, pad, 0) == 1) {
            Action *a = ts4_find_entry_887EA1E0(q, &lbl_88C6BED0, pad);
            *out = 0 == a->state;
            value = a->value;
            ts4_range_remove_887E98F0(q, &lbl_88C6BED0, pad, 0);
            done = 1;
        } else if (!ts4_range_has_either_887E9860(q, &lbl_88C6BED0, pad, 0)) {
            Action *p = (Action *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x38, 4, 0, 2);
            Action *act;
            if (p != 0) {
                q5f1o_action_ctor(p, pad);
                act = p;
            } else {
                act = 0;
            }
            act->active = 1;
            act->entry_id = e->id;
            act->slot = index;
            ts4_action_queue_add_887EA280(q, act, 0);
            ts4_set_flag_mirror_to_service_787_88865508(self, 0);
        }
        if (done) {
            if (*out) {
                self->saved_entry = rec->entry;
                rec->entry = value;
                return done;
            }
            ts4_set_flag_mirror_to_service_787_88865508(self, 1);
        }
        result = done;
    }
    return result;
}
