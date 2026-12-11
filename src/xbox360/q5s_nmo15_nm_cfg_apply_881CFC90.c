/* 0x881CFC90: when flag bit 0 at +0x40 is set: look up the config field lbl_880E7D4C on the table at +0x30, build a record {0, +0x38, event value, name text} and a large local object (ctor 0x881C6390), pass both to 0x881D02C0, then destroy the local object inline (sub-object 0x881C6008, element array 0x881C2390) and release the Lua temporary. Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15FcTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    union {
        const char *data;
        double n;
        int b;
    } v;
    u32 w5, w6;
} Q5sNmo15FcTmp;
typedef struct Q5sNmo15FcRec {
    u32 a;      /* +0x0 */
    u32 b;      /* +0x4 */
    float c;    /* +0x8 */
    char *name; /* +0xC */
} Q5sNmo15FcRec;
typedef struct Q5sNmo15FcBig {
    u8 pad0[0x380];
    char *elems;  /* +0x380 */
    u32 count;    /* +0x384 */
    u8 pad388[8];
    u8 sub[0x40]; /* +0x390 */
} Q5sNmo15FcBig;
typedef struct Q5sNmo15FcObj {
    u8 pad0[0x30];
    void *cfg;  /* +0x30 */
    u32 pad34;
    u32 x38;    /* +0x38 */
    u32 pad3c;
    u32 flags;  /* +0x40 */
} Q5sNmo15FcObj;
extern void fn_88837880(Q5sNmo15FcTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15FcTmp *t);
extern void ts4_call_seq_u32_off380_881C6390(Q5sNmo15FcBig *b);
extern void ts4_call_seq_fn_881B19A0_881C6008(void *p);
extern void ts4_each_call_881C2390(char *elems, u32 count);
extern void *ts4_assign_text_from_c_string(void *out, const char *s);
extern void fn_881D02C0(Q5sNmo15FcObj *self, void *name, Q5sNmo15FcRec *r, Q5sNmo15FcBig *b);
extern const char lbl_880E7D4C[];
extern const float g_ts4_event_value;

void ts4_obj_refresh_881CFC90(Q5sNmo15FcObj *self)
{
    if (self->flags & 1) {
        Q5sNmo15FcTmp t;
        Q5sNmo15FcRec r;
        Q5sNmo15FcBig big;
        fn_88837880(&t, self->cfg, lbl_880E7D4C);
        r.a = 0;
        r.b = self->x38;
        r.c = g_ts4_event_value;
        ts4_call_seq_u32_off380_881C6390(&big);
        fn_881D02C0(self, ts4_assign_text_from_c_string(&r.name, t.v.data + 0x18), &r, &big);
        ts4_call_seq_fn_881B19A0_881C6008(big.sub);
        if (big.elems)
            ts4_each_call_881C2390(big.elems, big.count);
        ts4_lua_ref_reset_881B19A0(&t);
    }
}
