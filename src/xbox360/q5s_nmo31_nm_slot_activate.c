/* 0x887DD550: when the object's slot is enabled, point its cursor at the selected 0x2c-byte entry of its self-relative table, set its three ready flags, look up the default id {0, 0xFFFFF, 0} in its sequence and take over the hit's mark byte. LTCG route, /Oc. Key form: assign cur before the three flag stores (flags-first is 27 off). Name kept as fn_887DD550 because cx40_e.c calls it by that name. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo31AcId { u32 a; u32 b; u32 c; } Q5sNmo31AcId;
typedef struct Q5sNmo31AcRel { int off; } Q5sNmo31AcRel;
typedef struct Q5sNmo31AcTgt { char pad[0x120]; u8 mark; } Q5sNmo31AcTgt;
typedef struct Q5sNmo31AcObj {
    char pad0[0x38];
    Q5sNmo31AcRel rel;
    char pad3c[0x48 - 0x3c];
    void *cur;
    char pad4c[0x60 - 0x4c];
    u32 idx;
    char pad64[0x88 - 0x64];
    char seq[0x94 - 0x88];
    u8 saved;
    u8 f95, f96, f97;
} Q5sNmo31AcObj;
typedef struct Q5sNmo31AcSelf { u32 f0; u32 sel; int on[1]; } Q5sNmo31AcSelf;
extern Q5sNmo31AcTgt *ts4_if_call_seq_fn_8892EE88_8817F5E0(void *seq, Q5sNmo31AcId id);

static void *q5s_nmo31_ac_at(Q5sNmo31AcRel *r, u32 i)
{
    return (char *)r + (i * 0x2c + r->off);
}

u8 fn_887DD550(Q5sNmo31AcSelf *s, Q5sNmo31AcObj **pp)
{
    Q5sNmo31AcObj *o = *pp;
    Q5sNmo31AcId id;
    Q5sNmo31AcTgt *t;
    if (s->on[o->idx] == 0)
        return 0;
    o->cur = q5s_nmo31_ac_at(&o->rel, s->sel);
    o->f95 = 1;
    o->f96 = 1;
    o->f97 = 1;
    id.a = 0;
    id.b = 0xFFFFF;
    id.c = 0;
    t = ts4_if_call_seq_fn_8892EE88_8817F5E0(o->seq, id);
    if (t) {
        o->saved = t->mark;
        t->mark = 1;
    }
    return 1;
}
