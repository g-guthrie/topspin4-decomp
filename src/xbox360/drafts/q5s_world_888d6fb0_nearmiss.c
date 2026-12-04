/* nearmiss: 152 off (0x248 vs 0x27c); blocker: target keeps the inlined vector-resize helper unfolded (n re-test, double clear) and computes the obj+0x18 rel pointer unfolded; neither a Rel struct form nor a static helper reproduced it within the time-box. LTCG route, see command in header. */
/* 0x888D6FB0: bind the world's channel slots to their animation objects. Two slots (four when the
 * config's set id is 0xDD4BF7D9 or its alt id 0xFB595DB2) each take the object of their row in the
 * owner's row table; a slot copies the object's per-entry values into its own value buffer (resized
 * to the object's entry count), looks up three entry keys and the owner's current key, and points at
 * the row's matching 12-byte records. Stores the sum of the slot entry counts. LTCG route. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldBind_Rel { int off; u32 count; } Q5sWorldBind_Rel;
typedef struct Q5sWorldBind_Off { int off; } Q5sWorldBind_Off;
typedef struct Q5sWorldBind_Entry { u32 key; u32 f04; u32 value; u32 f0c; } Q5sWorldBind_Entry;
typedef struct Q5sWorldBind_Rec { u32 w[3]; } Q5sWorldBind_Rec;
typedef struct Q5sWorldBind_Obj {
    Q5sWorldBind_Rel entries;   /* +0x00 */
    char pad_08[0x0c];
    u32 count;                  /* +0x14 */
    Q5sWorldBind_Off sub;       /* +0x18 self-relative */
} Q5sWorldBind_Obj;
typedef struct Q5sWorldBind_Sub {
    char pad_00[0x28];
    Q5sWorldBind_Rel list;      /* +0x28 */
} Q5sWorldBind_Sub;
typedef struct Q5sWorldBind_Row {
    char pad_00[0x4c];
    int recs;                   /* +0x4C self-relative */
    char pad_50[0x34];
    Q5sWorldBind_Obj *obj;      /* +0x84 */
    char pad_88[0x0c];
} Q5sWorldBind_Row; /* 0x94 */
typedef struct Q5sWorldBind_Table { int rows; } Q5sWorldBind_Table;
typedef struct Q5sWorldBind_Hdr { int table; } Q5sWorldBind_Hdr;
typedef struct Q5sWorldBind_Slot {
    char *list;                 /* +0x00 */
    char pad_04[8];
    Q5sWorldBind_Rec *rec_a;    /* +0x0C */
    Q5sWorldBind_Rec *rec_b;    /* +0x10 */
    u32 count;                  /* +0x14 */
    int values;                 /* +0x18 u32 * */
    int capacity;               /* +0x1C */
    int idx_a;                  /* +0x20 */
    int idx_b;                  /* +0x24 */
    u8 use_a;                   /* +0x28 */
    char pad_29[3];
    Q5sWorldBind_Obj *obj;      /* +0x2C */
} Q5sWorldBind_Slot; /* 0x30 */
typedef struct Q5sWorldBind_Cfg {
    char pad_000[0x22c];
    u32 set_id;                 /* +0x22C */
    char pad_230[8];
    u32 alt_id;                 /* +0x238 */
} Q5sWorldBind_Cfg;
typedef struct Q5sWorldBind_Self {
    char pad_00[0x24];
    Q5sWorldBind_Hdr *hdr;      /* +0x24 */
    char pad_28[0x34];
    u32 total;                  /* +0x5C */
    char pad_60[8];
    Q5sWorldBind_Slot slots[4]; /* +0x68 */
    char pad_128[0x2c];
    Q5sWorldBind_Cfg *cfg;      /* +0x154 */
    char pad_158[0x24];
    u32 key;                    /* +0x17C */
} Q5sWorldBind_Self;

extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
extern void ts4_registry_dispatch_888860A0(int block);
extern int ts4_reltbl_index_of_e10_88800E40(Q5sWorldBind_Obj *obj, u32 *key);

static __inline Q5sWorldBind_Row *q5s_world_bind_row(Q5sWorldBind_Table *t, u32 i)
{
    return (Q5sWorldBind_Row *)((char *)t + t->rows) + i;
}
static __inline Q5sWorldBind_Rec *q5s_world_bind_rec(Q5sWorldBind_Row *row, int i)
{
    return (Q5sWorldBind_Rec *)((char *)&row->recs + row->recs) + i;
}
static __inline char *q5s_world_bind_begin(Q5sWorldBind_Rel *h)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off;
    return p;
}
static __inline char *q5s_world_bind_end(Q5sWorldBind_Rel *h, u32 stride)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off + h->count * stride;
    return p;
}
static void q5s_world_bind_resize(Q5sWorldBind_Slot *s, int n)
{
    if (n == 0) {
        if (s->values != 0) {
            ts4_registry_dispatch_888860A0(s->values);
            s->values = 0;
            s->capacity = 0;
        }
        s->values = 0;
        s->capacity = 0;
    } else {
        s->values = (int)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * 4, 4, 0, 2);
        s->capacity = n;
    }
}

void ts4_world_bind_slots_888D6FB0(Q5sWorldBind_Self *self)
{
    Q5sWorldBind_Hdr *hdr = self->hdr;
    Q5sWorldBind_Table *table = (Q5sWorldBind_Table *)((char *)hdr + hdr->table);
    u32 total = 0;
    u32 n = 2;
    u32 i;
    u32 key;
    if (self->cfg->set_id == 0xDD4BF7D9 || self->cfg->alt_id == 0xFB595DB2)
        n = 4;
    for (i = 0; i < n; i++) {
        Q5sWorldBind_Slot *s = &self->slots[i];
        Q5sWorldBind_Obj *obj = q5s_world_bind_row(table, i)->obj;
        if (obj) {
            Q5sWorldBind_Sub *sub;
            u32 count;
            s->obj = obj;
            {
                Q5sWorldBind_Off *r = &obj->sub;
                sub = (Q5sWorldBind_Sub *)((char *)r + r->off);
            }
            s->list = q5s_world_bind_begin(&sub->list);
            count = obj->count;
            if (count) {
                Q5sWorldBind_Entry *end;
                Q5sWorldBind_Entry *it;
                u32 j;
                int idx;
                s->count = count;
                q5s_world_bind_resize(s, count);
                end = (Q5sWorldBind_Entry *)q5s_world_bind_end(&obj->entries, 0x10);
                it = (Q5sWorldBind_Entry *)q5s_world_bind_begin(&obj->entries);
                j = 0;
                for (; end != it; it++, j++) {
                    if (count <= j)
                        break;
                    ((u32 *)s->values)[j] = it->value;
                }
                key = 0x07791D49;
                s->idx_a = ts4_reltbl_index_of_e10_88800E40(obj, &key);
                key = 0x3E4C9599;
                s->idx_b = ts4_reltbl_index_of_e10_88800E40(obj, &key);
                idx = ts4_reltbl_index_of_e10_88800E40(obj, &self->key);
                s->rec_a = q5s_world_bind_rec(q5s_world_bind_row(table, i), idx);
                ((u32 *)s->values)[idx] = s->use_a ? s->idx_a : s->idx_b;
                key = 0xB6848BD3;
                idx = ts4_reltbl_index_of_e10_88800E40(obj, &key);
                s->rec_b = q5s_world_bind_rec(q5s_world_bind_row(table, i), idx);
            }
        }
        total += s->count;
    }
    self->total = total;
}
/* cmd: python3 tools/fn_check_ltcg.py work/q5/tmp_r16/d6fb0.c ts4_world_bind_slots_888D6FB0=0x888D6FB0 --flags /Oc --include ts4_registry_dispatch_888860A0 --include ts4_node_dispatch_with_target_88613268 --include ts4_reltbl_index_of_e10_88800E40 --context flags(/Ob1):src/xbox360/d2e_registry_dispatch_888860A0.c --context src/xbox360/cx13_core_a.c --context flags(/Ob1):src/xbox360/hs3_i.c --context src/xbox360/pp1_pool_primer.c */
