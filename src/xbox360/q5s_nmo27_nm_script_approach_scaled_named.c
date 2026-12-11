/* 0x881D1540: Lua handler (name, a, b). Looks the name up through
 * fn_881BE700 on the manager [0x88D45A2C] and fn_881BFF38 (string copies made
 * by fn_8818EB10); when found, starts an approach on the object's transform
 * with a and b scaled by k = c15 / (f20 * f18 * C), and makes the object the
 * manager's current entry. Returns 0.
 * Route: ltcg, /Oc.
 * Levers: the script zero constant is loaded once into a local and passed as
 * the default of both arg_number calls (keeps it in f31, which is reused as
 * the second value); the f20 * f18 product is promoted to double (fmul, not
 * fmuls). */
#ifdef _MSC_VER
#define Q5S_NMO27_SB_INL static __forceinline
#else
#define Q5S_NMO27_SB_INL static inline
#endif
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_sb_u32;
typedef unsigned char q5s_nmo27_sb_u8;
typedef struct Q5sNmo27SbVal { int type; q5s_nmo27_sb_u32 reserved; union { int integer; double number; } value; q5s_nmo27_sb_u8 payload[0x28]; } Q5sNmo27SbVal;
typedef struct Q5sNmo27SbArgs { q5s_nmo27_sb_u8 reserved[0x380]; Q5sNmo27SbVal *items; q5s_nmo27_sb_u32 count; } Q5sNmo27SbArgs;
typedef struct Q5sNmo27SbCtx { q5s_nmo27_sb_u8 reserved[0x10]; Q5sNmo27SbArgs *args; } Q5sNmo27SbCtx;
typedef struct Q5sNmo27SbXf { q5s_nmo27_sb_u8 pad[8]; q5s_nmo27_sb_u8 anim[0x10]; float f18; float pad1c; float f20; } Q5sNmo27SbXf;
typedef struct Q5sNmo27SbOb { q5s_nmo27_sb_u8 pad[0x14]; Q5sNmo27SbXf *x; q5s_nmo27_sb_u8 pad2[4]; q5s_nmo27_sb_u8 f1c; } Q5sNmo27SbOb;
typedef struct Q5sNmo27SbHd { q5s_nmo27_sb_u8 pad[0xc]; Q5sNmo27SbOb *cur; } Q5sNmo27SbHd;
typedef struct Q5sNmo27SbMgr { q5s_nmo27_sb_u8 pad[0x14]; Q5sNmo27SbHd *hd; } Q5sNmo27SbMgr;
extern Q5sNmo27SbVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern float lbl_8814B440[];
extern Q5sNmo27SbMgr *lbl_88D45A2C;
extern char **fn_8818EB10(char **out, void *src);
extern void fn_881BE700(char **out, Q5sNmo27SbMgr *m, char **name, q5s_nmo27_sb_u32 z);
extern Q5sNmo27SbOb *fn_881BFF38(Q5sNmo27SbMgr *m, char **name);
extern void ts4_approach_start_881A38F0(void *a, float f1, float f2);

Q5S_NMO27_SB_INL Q5sNmo27SbVal *arg_at(Q5sNmo27SbArgs *a, q5s_nmo27_sb_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}
Q5S_NMO27_SB_INL double arg_number(Q5sNmo27SbVal *v, double z)
{
    if (v->type == 4) return v->value.number;
    else if (v->type == 1) return v->value.integer;
    return z;
}

q5s_nmo27_sb_u32 ts4_script_approach_scaled_named_881D1540(Q5sNmo27SbCtx *c)
{
    void *p0 = arg_at(c->args, 0)->payload;
    Q5sNmo27SbVal *v1 = arg_at(c->args, 1);
    double zero = g_ts4_script_constants[11];
    double d1 = arg_number(v1, zero);
    double d2 = arg_number(arg_at(c->args, 2), zero);
    char *name, *t1;
    Q5sNmo27SbOb *o;
    Q5sNmo27SbMgr *m = lbl_88D45A2C;
    fn_881BE700(&name, m, fn_8818EB10(&t1, p0), 0);
    m = lbl_88D45A2C;
    { char *t2; o = fn_881BFF38(m, fn_8818EB10(&t2, &name)); }
    if (o) {
        Q5sNmo27SbXf *x = o->x;
        double k = g_ts4_script_constants[15] / ((double)x->f20 * x->f18 * g_ts4_script_constants[0xa30 / 8]);
        ts4_approach_start_881A38F0(x->anim, (float)(k * d1), (float)(k * d2));
        lbl_88D45A2C->hd->cur = o;
    }
    ts4_str_release(name);
    return 0;
}
