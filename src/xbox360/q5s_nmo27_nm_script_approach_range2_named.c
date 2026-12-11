/* 0x881D18C0: Lua handler (name, lo, hi, u, v). Looks the name up through
 * fn_881BE700 on the manager [0x88D45A2C] and fn_881BFF38 (string copies made
 * by fn_8818EB10); when found, starts an approach on the object's transform
 * with (u - lo) / (hi - lo) and (v - lo) / (hi - lo), and makes the object
 * the manager's current entry. Returns 0.
 * Route: ltcg, /Oc.
 * Levers: the script zero constant is loaded once into a local and passed as
 * the default of every arg_number call; (hi - lo) is written out in both
 * divisions (a shared local turns them into a reciprocal multiply). */
#ifdef _MSC_VER
#define Q5S_NMO27_SD_INL static __forceinline
#else
#define Q5S_NMO27_SD_INL static inline
#endif
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_sd_u32;
typedef unsigned char q5s_nmo27_sd_u8;
typedef struct Q5sNmo27SdVal { int type; q5s_nmo27_sd_u32 reserved; union { int integer; double number; } value; q5s_nmo27_sd_u8 payload[0x28]; } Q5sNmo27SdVal;
typedef struct Q5sNmo27SdArgs { q5s_nmo27_sd_u8 reserved[0x380]; Q5sNmo27SdVal *items; q5s_nmo27_sd_u32 count; } Q5sNmo27SdArgs;
typedef struct Q5sNmo27SdCtx { q5s_nmo27_sd_u8 reserved[0x10]; Q5sNmo27SdArgs *args; } Q5sNmo27SdCtx;
typedef struct Q5sNmo27SdXf { q5s_nmo27_sd_u8 pad[8]; q5s_nmo27_sd_u8 anim[0x10]; float f18; float pad1c; float f20; } Q5sNmo27SdXf;
typedef struct Q5sNmo27SdOb { q5s_nmo27_sd_u8 pad[0x14]; Q5sNmo27SdXf *x; q5s_nmo27_sd_u8 pad2[4]; q5s_nmo27_sd_u8 f1c; } Q5sNmo27SdOb;
typedef struct Q5sNmo27SdHd { q5s_nmo27_sd_u8 pad[0xc]; Q5sNmo27SdOb *cur; } Q5sNmo27SdHd;
typedef struct Q5sNmo27SdMgr { q5s_nmo27_sd_u8 pad[0x14]; Q5sNmo27SdHd *hd; } Q5sNmo27SdMgr;
extern Q5sNmo27SdVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern float lbl_8814B440[];
extern Q5sNmo27SdMgr *lbl_88D45A2C;
extern char **fn_8818EB10(char **out, void *src);
extern void fn_881BE700(char **out, Q5sNmo27SdMgr *m, char **name, q5s_nmo27_sd_u32 z);
extern Q5sNmo27SdOb *fn_881BFF38(Q5sNmo27SdMgr *m, char **name);
extern void ts4_approach_start_881A38F0(void *a, float f1, float f2);

Q5S_NMO27_SD_INL Q5sNmo27SdVal *arg_at(Q5sNmo27SdArgs *a, q5s_nmo27_sd_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}
Q5S_NMO27_SD_INL double arg_number(Q5sNmo27SdVal *v, double z)
{
    if (v->type == 4) return v->value.number;
    else if (v->type == 1) return v->value.integer;
    return z;
}

q5s_nmo27_sd_u32 ts4_script_approach_range2_named_881D18C0(Q5sNmo27SdCtx *c)
{
    void *p0 = arg_at(c->args, 0)->payload;
    Q5sNmo27SdVal *v1 = arg_at(c->args, 1);
    double zero = g_ts4_script_constants[11];
    double a = arg_number(v1, zero);
    double b = arg_number(arg_at(c->args, 2), zero);
    double u = arg_number(arg_at(c->args, 3), zero);
    double v = arg_number(arg_at(c->args, 4), zero);
    char *name, *t1;
    Q5sNmo27SdOb *o;
    Q5sNmo27SdMgr *m = lbl_88D45A2C;
    fn_881BE700(&name, m, fn_8818EB10(&t1, p0), 0);
    m = lbl_88D45A2C;
    { char *t2; o = fn_881BFF38(m, fn_8818EB10(&t2, &name)); }
    if (o) {
        ts4_approach_start_881A38F0(o->x->anim, (float)((u - a) / (b - a)), (float)((v - a) / (b - a)));
        lbl_88D45A2C->hd->cur = o;
    }
    ts4_str_release(name);
    return 0;
}
