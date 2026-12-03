/* 0x8820FEE8 (0x120): config reader. Runs the base reader ts4_obj_read_config_881CE5B8, reads
 * the string field lbl_880EA0BC from the config (fn_88837880; a non-string
 * value gives lbl_880C1320) into a ref-counted name. When the name is not
 * empty: look it up in lbl_88D41FC4's table at +0x14 (ts4_get_u32_off0_88197750), copy the
 * key (fn_8818EB10), fetch the referenced object (fn_881EB370) and store it
 * at self+0x44 (ts4_counted_ptr_assign_881C38D0); then release the temporaries (ts4_if_atomic_interlocked_dec_881876D0 on
 * the object ref, ts4_call_seq_u32_off0_8819AD80). Releases the name inline. Returns 1.
 * Route: ltcg, /Oc. Checked:
 *   python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo26_nm_cfg_name_ref.c
 *     ts4_obj_read_name_ref_8820FEE8=0x8820FEE8 --flags /Oc  -> MATCH size 0x120
 * Shape: the value helper of q5s_nmo15_nm_cfg_read_881C9058.c (kind 4 =
 * string, data+0x18); the name is read once through `*(char *volatile *)&name`
 * so it goes straight into r30; the call chain is one nested expression. */
typedef unsigned int q5s_nmo26_cn_u32;
#include "fam4_refstr.h"
typedef struct Q5sNmo26CnTmp {
    q5s_nmo26_cn_u32 w0;
    q5s_nmo26_cn_u32 w1;
    int kind;
    q5s_nmo26_cn_u32 w3;
    union { const char *data; double n; int b; } v;
    q5s_nmo26_cn_u32 w5, w6;
} Q5sNmo26CnTmp;
typedef struct Q5sNmo26CnMgr { unsigned char pad[0x14]; unsigned char f14[4]; } Q5sNmo26CnMgr;
typedef struct Q5sNmo26CnSelf { unsigned char pad[0x44]; unsigned char f44[4]; } Q5sNmo26CnSelf;
typedef struct Q5sNmo26CnA { q5s_nmo26_cn_u32 w; } Q5sNmo26CnA;
typedef struct Q5sNmo26CnRef { void *p; } Q5sNmo26CnRef;
extern void ts4_obj_read_config_881CE5B8(Q5sNmo26CnSelf *self, void *cfg);
extern void fn_88837880(Q5sNmo26CnTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo26CnTmp *t);
extern const char lbl_880EA0BC[];
extern const char lbl_880C1320[];
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5sNmo26CnMgr *lbl_88D41FC4;
extern void *ts4_get_u32_off0_88197750(Q5sNmo26CnA *out, void *tbl, char **name);
extern char **fn_8818EB10(char **out, void *src);
extern Q5sNmo26CnRef *fn_881EB370(Q5sNmo26CnRef *out, Q5sNmo26CnMgr *m, char **name);
extern void ts4_counted_ptr_assign_881C38D0(void *dst, Q5sNmo26CnRef *r);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *p);
extern void ts4_call_seq_u32_off0_8819AD80(Q5sNmo26CnA *a);

static __inline const char *q5s_nmo26_cn_str(Q5sNmo26CnTmp *t)
{
    if (t->kind != 4) {
        ts4_lua_ref_reset_881B19A0(t);
        return lbl_880C1320;
    } else {
        const char *s = t->v.data + 0x18;
        ts4_lua_ref_reset_881B19A0(t);
        return s;
    }
}

int ts4_obj_read_name_ref_8820FEE8(Q5sNmo26CnSelf *self, void *cfg)
{
    Q5sNmo26CnTmp t;
    char *name;
    char *p;
    ts4_obj_read_config_881CE5B8(self, cfg);
    fn_88837880(&t, cfg, lbl_880EA0BC);
    ts4_assign_text_from_c_string(&name, q5s_nmo26_cn_str(&t));
    p = *(char *volatile *)&name;
    if (TS4_STR_REP(p)->length != 0) {
        Q5sNmo26CnMgr *m = lbl_88D41FC4;
        Q5sNmo26CnA a;
        char *b;
        Q5sNmo26CnRef c;
        ts4_counted_ptr_assign_881C38D0(self->f44, fn_881EB370(&c, m, fn_8818EB10(&b, ts4_get_u32_off0_88197750(&a, m->f14, &name))));
        if (c.p) { ts4_if_atomic_interlocked_dec_881876D0(c.p); c.p = 0; }
        ts4_call_seq_u32_off0_8819AD80(&a);
    }
    ts4_str_release(p);
    return 1;
}
