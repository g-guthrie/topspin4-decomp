/* 0x881D2808: Lua handler: copy script args 0..2 into variants (fn_881C60C8),
 * look the object up by the arg0 string (fn_881FFA10 on ctx->table, +0x04),
 * and when found pass (arg1 text, arg2 text) as two strings to
 * ts4_call_seq_u32_off30_881CF6E8, then drop the handle and destroy the
 * variants in reverse order. Returns 0.
 * Route: ltcg, /Oc.
 * Levers: (1) variant slots follow declaration order v0, v2, v1 (v0 at 0xE0,
 * v1 at 0x60, v2 at 0xA0); (2) the name string is reused for the arg1 text
 * so it shares slot 0x50; (3) arg1's text pointer is read into a local BEFORE
 * the arg2 string is built (lwz r31,0x70 ahead of the first assign);
 * (4) the first release uses the volatile read form.
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_script_obj_set_pair_881D2808=0x881D2808 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef struct Q5sNmo26SvVal { int type; int pad[3]; const char *text; int pad2[9]; } Q5sNmo26SvVal;
typedef struct Q5sNmo26SvArgs { char pad[0x380]; Q5sNmo26SvVal *items; u32 count; } Q5sNmo26SvArgs;
typedef struct Q5sNmo26SvCtx { char pad0[4]; void *table; char pad8[8]; Q5sNmo26SvArgs *args; } Q5sNmo26SvCtx;
extern Q5sNmo26SvVal *g_ts4_default_script_value;
extern void fn_881C60C8(Q5sNmo26SvVal *v, const Q5sNmo26SvVal *src);
extern void ts4_call_seq_fn_881B19A0_881C6008(Q5sNmo26SvVal *v);
extern void ts4_assign_text_from_c_string(char **s, const char *text);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern void fn_881FFA10(void **out, void *table, char **name, int flag);
extern void ts4_call_seq_u32_off30_881CF6E8(void *h, char **a, char **b);
extern long ts4_if_atomic_interlocked_dec_881876D0(void *h);

u32 ts4_script_obj_set_pair_881D2808(Q5sNmo26SvCtx *c)
{
    Q5sNmo26SvVal v0;
    Q5sNmo26SvVal v2;
    Q5sNmo26SvVal v1;
    char *name;
    void *h;
    fn_881C60C8(&v0, c->args->count > 0 ? &c->args->items[0] : g_ts4_default_script_value);
    fn_881C60C8(&v1, c->args->count > 1 ? &c->args->items[1] : g_ts4_default_script_value);
    fn_881C60C8(&v2, c->args->count > 2 ? &c->args->items[2] : g_ts4_default_script_value);
    ts4_assign_text_from_c_string(&name, v0.text);
    fn_881FFA10(&h, c->table, &name, 1);
    ts4_str_release(*(char *volatile *)&name);
    if (h != 0) {
        char *b;
        const char *p = v1.text;
        ts4_assign_text_from_c_string(&b, v2.text);
        ts4_assign_text_from_c_string(&name, p);
        ts4_call_seq_u32_off30_881CF6E8(h, &name, &b);
        ts4_call_seq_u32_off0_8819AD80(&name);
        ts4_call_seq_u32_off0_8819AD80(&b);
        if (h != 0) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    }
    ts4_call_seq_fn_881B19A0_881C6008(&v2);
    ts4_call_seq_fn_881B19A0_881C6008(&v1);
    ts4_call_seq_fn_881B19A0_881C6008(&v0);
    return 0;
}
