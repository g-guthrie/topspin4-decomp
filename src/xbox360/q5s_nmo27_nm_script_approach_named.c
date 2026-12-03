/* 0x881D1718: Lua handler (name, value). Looks the name up through
 * fn_881BE700 on the manager [0x88D45A2C] and fn_881BFF38 (both take string
 * copies made by fn_8818EB10); when found, starts an approach on the object's
 * transform towards value / limit, where limit = (int)(f20 * f18 * K + c)
 * (value >= limit gives the constant at g_ts4_script_constants[15]), sets the
 * object's +0x1c flag and makes it the manager's current entry. Returns 0.
 * Route: ltcg, /Oc.
 * Levers: read the manager global into a local before the copy call; take the
 * argument payload address before reading argument 1; the second string copy
 * in its own block so the FP conversion temp shares its slot; the
 * `value >= limit` arm first. */
#ifdef _MSC_VER
#define Q5S_NMO27_SA_INL static __forceinline
#else
#define Q5S_NMO27_SA_INL static inline
#endif
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_sa_u32;
typedef unsigned char q5s_nmo27_sa_u8;
typedef struct Q5sNmo27SaVal { int type; q5s_nmo27_sa_u32 reserved; union { int integer; double number; } value; q5s_nmo27_sa_u8 payload[0x28]; } Q5sNmo27SaVal;
typedef struct Q5sNmo27SaArgs { q5s_nmo27_sa_u8 reserved[0x380]; Q5sNmo27SaVal *items; q5s_nmo27_sa_u32 count; } Q5sNmo27SaArgs;
typedef struct Q5sNmo27SaCtx { q5s_nmo27_sa_u8 reserved[0x10]; Q5sNmo27SaArgs *args; } Q5sNmo27SaCtx;
typedef struct Q5sNmo27SaXf { q5s_nmo27_sa_u8 pad[8]; q5s_nmo27_sa_u8 anim[0x10]; float f18; float pad1c; float f20; } Q5sNmo27SaXf;
typedef struct Q5sNmo27SaOb { q5s_nmo27_sa_u8 pad[0x14]; Q5sNmo27SaXf *x; q5s_nmo27_sa_u8 pad2[4]; q5s_nmo27_sa_u8 f1c; } Q5sNmo27SaOb;
typedef struct Q5sNmo27SaHd { q5s_nmo27_sa_u8 pad[0xc]; Q5sNmo27SaOb *cur; } Q5sNmo27SaHd;
typedef struct Q5sNmo27SaMgr { q5s_nmo27_sa_u8 pad[0x14]; Q5sNmo27SaHd *hd; } Q5sNmo27SaMgr;
extern Q5sNmo27SaVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern float lbl_8814B440[];
extern Q5sNmo27SaMgr *lbl_88D45A2C;
extern char **fn_8818EB10(char **out, void *src);
extern void fn_881BE700(char **out, Q5sNmo27SaMgr *m, char **name, q5s_nmo27_sa_u32 z);
extern Q5sNmo27SaOb *fn_881BFF38(Q5sNmo27SaMgr *m, char **name);
extern void ts4_approach_start_881A38F0(void *a, float f1, float f2);

Q5S_NMO27_SA_INL Q5sNmo27SaVal *arg_at(Q5sNmo27SaArgs *a, q5s_nmo27_sa_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}
Q5S_NMO27_SA_INL double arg_number(Q5sNmo27SaVal *v)
{
    if (v->type == 4) return v->value.number;
    else if (v->type == 1) return v->value.integer;
    return g_ts4_script_constants[11];
}

q5s_nmo27_sa_u32 ts4_script_approach_named_881D1718(Q5sNmo27SaCtx *c)
{
    void *p0 = arg_at(c->args, 0)->payload;
    double d = arg_number(arg_at(c->args, 1));
    char *name, *t1;
    Q5sNmo27SaOb *o;
    Q5sNmo27SaMgr *m = lbl_88D45A2C;
    fn_881BE700(&name, m, fn_8818EB10(&t1, p0), 0);
    m = lbl_88D45A2C;
    { char *t2; o = fn_881BFF38(m, fn_8818EB10(&t2, &name)); }
    if (o) {
        Q5sNmo27SaXf *x = o->x;
        double n = (double)(int)(x->f20 * x->f18 * ((float *)g_ts4_script_constants)[0x15c / 4] + lbl_8814B440[0x4d0 / 4]);
        double r;
        if (d >= n) r = g_ts4_script_constants[15]; else r = d / n;
        ts4_approach_start_881A38F0(x->anim, lbl_8814B440[0], (float)r);
        o->f1c = 1;
        lbl_88D45A2C->hd->cur = o;
    }
    ts4_str_release(name);
    return 0;
}
