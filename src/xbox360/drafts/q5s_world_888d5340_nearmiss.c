/* nearmiss: 116 off (0x214 vs 0x218); blocker: the target loads a->off and b->off and all four entry fields (type via lwzx, kept in a callee-saved copy) before the 0x44-byte record stores, which suggests the record is built by an inline constructor whose arguments are evaluated first; field-by-field stores, locals loaded first and an indexed type read are all CSEd differently. Pad lookup branch and push_back already match. /Oc plain: fn_check.py SRC ts4_world_build_roster_888D5340=0x888D5340 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#else
void *memcpy(void *, const void *, __SIZE_TYPE__);
#endif

typedef struct Q5sWorldRoster_Rec {
    int order;      /* +0x00 */
    int f04;        /* +0x04 */
    int f08;        /* +0x08 */
    u32 a04;        /* +0x0C */
    u32 a08;        /* +0x10 */
    u32 type;       /* +0x14 */
    u32 b18;        /* +0x18 */
    int user;       /* +0x1C */
    int f20;        /* +0x20 */
    int f24;        /* +0x24 */
    int f28;        /* +0x28 */
    u8 flag;        /* +0x2C */
    u8 pad_2d[3];
    int seat;       /* +0x30 */
    u32 pad_id;     /* +0x34 */
    u32 a10;        /* +0x38 */
    int f3c;        /* +0x3C */
    int f40;        /* +0x40 */
} Q5sWorldRoster_Rec; /* 0x44 */
typedef struct Q5sWorldRoster_Vec {
    Q5sWorldRoster_Rec *begin;  /* +0x00 */
    Q5sWorldRoster_Rec *end;    /* +0x04 */
    Q5sWorldRoster_Rec *cap;    /* +0x08 */
} Q5sWorldRoster_Vec;
typedef struct Q5sWorldRoster_AEntry {
    u32 type;       /* +0x00 */
    u32 f04;        /* +0x04 */
    u32 f08;        /* +0x08 */
    u32 pad_id;     /* +0x0C */
    u32 f10;        /* +0x10 */
} Q5sWorldRoster_AEntry; /* 0x14 */
typedef struct Q5sWorldRoster_A {
    int off;        /* +0x00 self-relative offset of the entries */
} Q5sWorldRoster_A;
typedef struct Q5sWorldRoster_BEntry {
    u8 pad_00[0x18];
    u32 f18;        /* +0x18 */
    u8 pad_1c[0x14];
} Q5sWorldRoster_BEntry; /* 0x30 */
typedef struct Q5sWorldRoster_B {
    int off;        /* +0x00 self-relative offset of the entries */
    int count;      /* +0x04 */
} Q5sWorldRoster_B;
typedef struct Q5sWorldRoster_Dst {
    u8 pad_00[0x18];
    u32 kind;       /* +0x18 */
    u32 f1c;        /* +0x1C */
    u32 f20;        /* +0x20 */
    u32 f24;        /* +0x24 */
} Q5sWorldRoster_Dst;
typedef struct Q5sWorldRoster_Src {
    u8 pad_00[0x0C];
    u32 fc;         /* +0x0C */
    u32 f10;        /* +0x10 */
} Q5sWorldRoster_Src;
typedef struct Q5sWorldRoster_Self {
    u8 pad_00[0x24];
    Q5sWorldRoster_Dst *dst;    /* +0x24 */
    Q5sWorldRoster_Src *src;    /* +0x28 */
    Q5sWorldRoster_Vec recs;    /* +0x2C */
    int sel_a;      /* +0x38 */
    int sel_b;      /* +0x3C */
} Q5sWorldRoster_Self;
typedef struct Q5sWorldRoster_PadRec {
    u8 pad_00[0x10];
    int user_index; /* +0x10 */
} Q5sWorldRoster_PadRec;
typedef struct Q5sWorldRoster_App {
    u8 pad_000[0x234];
    void *pads;     /* +0x234 */
} Q5sWorldRoster_App;

extern Q5sWorldRoster_App *lbl_88D45B1C;
extern Q5sWorldRoster_PadRec *ts4_pad_record_find_88614938(void *pads, u32 pad);
extern Q5sWorldRoster_Rec *ts4_dc44_copy_881817A0(Q5sWorldRoster_Rec *first, Q5sWorldRoster_Rec *last, Q5sWorldRoster_Rec *dst);
extern void ts4_vector_grow_append_8817F148(Q5sWorldRoster_Vec *v, Q5sWorldRoster_Rec *where, const Q5sWorldRoster_Rec *item);
extern void ts4_reltab_fill_records_888D5298(Q5sWorldRoster_Self *self);

void ts4_world_build_roster_888D5340(Q5sWorldRoster_Self *self, Q5sWorldRoster_A *a, Q5sWorldRoster_B *b)
{
    Q5sWorldRoster_Vec *v = &self->recs;
    Q5sWorldRoster_Rec rec;
    int n;
    int i;
    int seat;
    int guests;
    u32 type;
    u32 a04;
    u32 b18;
    u32 a08;

    v->end = ts4_dc44_copy_881817A0(v->end, v->end, v->begin);
    n = b->count;
    seat = 0;
    guests = 0;
    for (i = 0; i < n; i++) {
        Q5sWorldRoster_AEntry *ae = (Q5sWorldRoster_AEntry *)((char *)a + a->off) + i;
        Q5sWorldRoster_BEntry *be = (Q5sWorldRoster_BEntry *)((char *)b + b->off) + i;
        rec.order = i + 1;
        rec.f04 = 0;
        rec.f08 = 0;
        rec.f20 = 0;
        rec.f24 = 0;
        rec.f28 = 0;
        rec.flag = 0;
        a04 = ae->f04;
        b18 = be->f18;
        type = ((Q5sWorldRoster_AEntry *)((char *)a + a->off))[i].type;
        a08 = ae->f08;
        rec.a04 = a04;
        rec.b18 = b18;
        rec.type = type;
        rec.a08 = a08;
        if (type == 0x64A3FAF1) {
            Q5sWorldRoster_PadRec *pr = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, ae->pad_id);
            rec.user = (pr ? pr->user_index : -1) + 1;
        } else {
            rec.user = ++guests;
        }
        rec.f3c = 0;
        rec.f40 = 0;
        rec.pad_id = ae->pad_id;
        rec.a10 = ae->f10;
        if (type == 0x64A3FAF1)
            rec.seat = seat++;
        if (v->end != v->cap) {
            if (v->end)
                memcpy(v->end, &rec, sizeof(rec));
            v->end++;
        } else {
            ts4_vector_grow_append_8817F148(v, v->end, &rec);
        }
    }
    for (i = 0; i < n; i++) {
        Q5sWorldRoster_Rec *r = &v->begin[i];
        if (r->type == 0x2C2712A4)
            r->seat = seat++;
    }
    ts4_reltab_fill_records_888D5298(self);
    self->dst->kind = 0x807E12F7;
    self->dst->f1c = self->src->fc;
    self->dst->f20 = self->src->f10;
    self->dst->f24 = self->src->f10;
    self->sel_a = -1;
    self->sel_b = -1;
}
