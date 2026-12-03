/* 0x881D1B40: Lua handler (name, lo, hi, value). Looks the name up through
 * fn_881BE700 on the manager [0x88D45A2C] and fn_881BFF38 (string copies made
 * by fn_8818EB10); when found, starts an approach on the object's transform
 * towards (value - lo) / (hi - lo), sets the object's +0x1c flag and makes it
 * the manager's current entry. Returns 0.
 * Route: ltcg, /Oc.
 * Levers: the script zero constant is loaded once into a local and passed as
 * the default of the three arg_number calls (it stays in f31, which then
 * holds the last value). */
#ifdef _MSC_VER
#define Q5S_NMO27_SC_INL static __forceinline
#else
#define Q5S_NMO27_SC_INL static inline
#endif
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_sc_u32;
typedef unsigned char q5s_nmo27_sc_u8;
typedef struct Q5sNmo27ScVal { int type; q5s_nmo27_sc_u32 reserved; union { int integer; double number; } value; q5s_nmo27_sc_u8 payload[0x28]; } Q5sNmo27ScVal;
typedef struct Q5sNmo27ScArgs { q5s_nmo27_sc_u8 reserved[0x380]; Q5sNmo27ScVal *items; q5s_nmo27_sc_u32 count; } Q5sNmo27ScArgs;
typedef struct Q5sNmo27ScCtx { q5s_nmo27_sc_u8 reserved[0x10]; Q5sNmo27ScArgs *args; } Q5sNmo27ScCtx;
typedef struct Q5sNmo27ScXf { q5s_nmo27_sc_u8 pad[8]; q5s_nmo27_sc_u8 anim[0x10]; float f18; float pad1c; float f20; } Q5sNmo27ScXf;
typedef struct Q5sNmo27ScOb { q5s_nmo27_sc_u8 pad[0x14]; Q5sNmo27ScXf *x; q5s_nmo27_sc_u8 pad2[4]; q5s_nmo27_sc_u8 f1c; } Q5sNmo27ScOb;
typedef struct Q5sNmo27ScHd { q5s_nmo27_sc_u8 pad[0xc]; Q5sNmo27ScOb *cur; } Q5sNmo27ScHd;
typedef struct Q5sNmo27ScMgr { q5s_nmo27_sc_u8 pad[0x14]; Q5sNmo27ScHd *hd; } Q5sNmo27ScMgr;
extern Q5sNmo27ScVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern float lbl_8814B440[];
extern Q5sNmo27ScMgr *lbl_88D45A2C;
extern char **fn_8818EB10(char **out, void *src);
extern void fn_881BE700(char **out, Q5sNmo27ScMgr *m, char **name, q5s_nmo27_sc_u32 z);
extern Q5sNmo27ScOb *fn_881BFF38(Q5sNmo27ScMgr *m, char **name);
extern void ts4_approach_start_881A38F0(void *a, float f1, float f2);

Q5S_NMO27_SC_INL Q5sNmo27ScVal *arg_at(Q5sNmo27ScArgs *a, q5s_nmo27_sc_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}
Q5S_NMO27_SC_INL double arg_number(Q5sNmo27ScVal *v, double z)
{
    if (v->type == 4) return v->value.number;
    else if (v->type == 1) return v->value.integer;
    return z;
}

q5s_nmo27_sc_u32 ts4_script_approach_range_named_881D1B40(Q5sNmo27ScCtx *c)
{
    void *p0 = arg_at(c->args, 0)->payload;
    Q5sNmo27ScVal *v1 = arg_at(c->args, 1);
    double zero = g_ts4_script_constants[11];
    double a = arg_number(v1, zero);
    double b = arg_number(arg_at(c->args, 2), zero);
    double v = arg_number(arg_at(c->args, 3), zero);
    char *name, *t1;
    Q5sNmo27ScOb *o;
    Q5sNmo27ScMgr *m = lbl_88D45A2C;
    fn_881BE700(&name, m, fn_8818EB10(&t1, p0), 0);
    m = lbl_88D45A2C;
    { char *t2; o = fn_881BFF38(m, fn_8818EB10(&t2, &name)); }
    if (o) {
        ts4_approach_start_881A38F0(o->x->anim, lbl_8814B440[0], (float)((v - a) / (b - a)));
        o->f1c = 1;
        lbl_88D45A2C->hd->cur = o;
    }
    ts4_str_release(name);
    return 0;
}
