/*
 * DRAFT (q5s_nmo23, near miss): fn_881FCB00, float setter with snap/force flags.
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo23_881FCB00_nearmiss.c
 *        fn_881FCB00=0x881FCB00 --flags /Oc   -> FAIL, size 0x60 vs 0x64
 * Blocker: target opens with `lfs f13,0x44(r3); fmr f0,f1` and then loads g_ts4_event_value into f1
 * (v lives in f0). Every form below keeps v in f1 and loads the zero into f0, one instruction short.
 * Tried (all the same 0x60 result): plain form below; float return with a zero local; inline
 * setter helper taking the float; inline zero getter returning float; re-reading self->cur for the
 * later stores (late-forwarded reload); without /Oc. Link test needs (long) for the cmpwi.
 * q5s_nmo24 also tried (all the same 0x60): a `float nv = v` copy used for the stores; a static helper
 * taking `const float *`; the nested-if form (`cur != v || force`); the zero into a local loaded after
 * the early return; the literal 0.0f (g_ts4_event_value is the pooled 0.0f, see classes.h) - same
 * shape, only the reloc differs.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo23SvTgt { u32 pad[3]; float v; } Q5sNmo23SvTgt;
typedef struct Q5sNmo23SvSelf {
    char pad0[0x44];
    float cur;   /* 44 */
    float tgt;   /* 48 */
    float vel;   /* 4c */
    char pad50[0x10];
    Q5sNmo23SvTgt *link; /* 60 */
    u8 snap;     /* 64 */
} Q5sNmo23SvSelf;
extern const float g_ts4_event_value;
extern void fn_881CAE38(Q5sNmo23SvTgt *t);

void fn_881FCB00(Q5sNmo23SvSelf *self, float v, u8 force)
{
    if (v == self->cur && !force)
        return;
    self->cur = v;
    self->vel = g_ts4_event_value;
    if (!self->snap && !force)
        return;
    self->tgt = v;
    if ((long)self->link == 0)
        return;
    self->link->v = v;
    fn_881CAE38(self->link);
}
