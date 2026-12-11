/* ts4_obj_read_entry_ref_882112C8: config reader. Base read (fn_881F4D38), then the string
 * field lbl_880E93F8 (default lbl_880C1320) names an entry that is looked up
 * in the shared manager (held with an inline addref) and stored as a counted
 * pointer at +0x24. Returns 1.
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_obj_read_entry_ref_882112C8=0x882112C8 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo26EnTmp {
    u32 w0, w1;
    int kind;
    u32 w3;
    union { const char *data; double n; } v;
    u32 w5, w6;
} Q5sNmo26EnTmp;
typedef struct Q5sNmo26EnMgr { u32 w0; long refs; } Q5sNmo26EnMgr;
typedef struct Q5sNmo26EnObj { u8 pad0[0x24]; void *entry; } Q5sNmo26EnObj;
extern void fn_881F4D38(Q5sNmo26EnObj *self, void *cfg);
extern void fn_88837880(Q5sNmo26EnTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo26EnTmp *t);
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5sNmo26EnMgr *ts4_if_get_u32_lbl_88D41FC4_881ED038(void);
extern void *ts4_entry_find_name_881F23F0(Q5sNmo26EnMgr *mgr, char **name);
extern void **fn_881F08F0(void **dst, void *e);
extern void ts4_counted_ptr_assign_881C38D0(void **dst, void **src);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *p);
extern const char lbl_880E93F8[];
extern const char lbl_880C1320[];

static __inline const char *q5s_nmo26_en_str(Q5sNmo26EnTmp *t, const char *def)
{
    if (t->kind != 4) {
        ts4_lua_ref_reset_881B19A0(t);
        return def;
    } else {
        const char *s = t->v.data + 0x18;
        ts4_lua_ref_reset_881B19A0(t);
        return s;
    }
}

u32 ts4_obj_read_entry_ref_882112C8(Q5sNmo26EnObj *self, void *cfg)
{
    Q5sNmo26EnTmp t;
    char *name;
    Q5sNmo26EnMgr *mgr;
    void *ref;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E93F8);
    ts4_assign_text_from_c_string(&name, q5s_nmo26_en_str(&t, lbl_880C1320));
    mgr = ts4_if_get_u32_lbl_88D41FC4_881ED038();
    if (mgr != 0)
        _InterlockedIncrement(&mgr->refs);
    ts4_counted_ptr_assign_881C38D0(&self->entry, fn_881F08F0(&ref, ts4_entry_find_name_881F23F0(mgr, &name)));
    if (ref != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(ref);
        ref = 0;
    }
    if (mgr != 0)
        ts4_if_atomic_interlocked_dec_881876D0(mgr);
    ts4_str_release(name);
    return 1;
}
