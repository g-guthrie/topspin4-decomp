/* 0x881E19C0: script handler (q5s_nmo28). Copy script arg 0 into a variant; when it is a string (type 2),
 * look the name up in the scene's object table (lbl_88D41FC4->+0x6C->+0x50, passed with a temporary
 * reference) and return the found entry's object (+0x28) when ts4_loop_get_u32_off0_881CB498 finds key
 * lbl_88C698BC on it, else 0. Any other variant type returns the context owner's object (ctx->+0x0C->+0x28).
 * Route: ltcg, /Oc.
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef struct Q5sNmo28SfVal { int type; int pad[3]; const char *text; int pad2[11]; } Q5sNmo28SfVal;
typedef struct Q5sNmo28SfArgs { char pad[0x380]; Q5sNmo28SfVal *items; u32 count; } Q5sNmo28SfArgs;
typedef struct Q5sNmo28SfOwner { char pad[0x28]; u32 obj; } Q5sNmo28SfOwner;
typedef struct Q5sNmo28SfCtx { char pad0[0xc]; Q5sNmo28SfOwner *owner; Q5sNmo28SfArgs *args; } Q5sNmo28SfCtx;
typedef struct Q5sNmo28SfTable { u32 w0; long refs; } Q5sNmo28SfTable;
typedef struct Q5sNmo28SfScene { char pad[0x50]; Q5sNmo28SfTable *table; } Q5sNmo28SfScene;
typedef struct Q5sNmo28SfApp { char pad[0x6c]; Q5sNmo28SfScene *scene; } Q5sNmo28SfApp;
typedef struct Q5sNmo28SfEnt { char pad[0x28]; u32 obj; } Q5sNmo28SfEnt;
extern Q5sNmo28SfVal *g_ts4_default_script_value;
extern Q5sNmo28SfApp *lbl_88D41FC4;
extern char lbl_88C698BC[];
extern void fn_881C60C8(Q5sNmo28SfVal *v, const Q5sNmo28SfVal *src);
extern void ts4_call_seq_fn_881B19A0_881C6008(Q5sNmo28SfVal *v);
extern void ts4_assign_text_from_c_string(char **s, const char *text);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern void fn_881FFA10(Q5sNmo28SfEnt **out, Q5sNmo28SfTable *table, char **name, int flag);
extern long ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern int ts4_loop_get_u32_off0_881CB498(u32 obj, void *key);

u32 ts4_script_find_scene_obj_881E19C0(Q5sNmo28SfCtx *c)
{
    Q5sNmo28SfVal v;
    fn_881C60C8(&v, c->args->count > 0 ? &c->args->items[0] : g_ts4_default_script_value);
    if (v.type == 2) {
        char *name;
        Q5sNmo28SfEnt *h;
        Q5sNmo28SfTable *t;
        ts4_assign_text_from_c_string(&name, v.text);
        t = lbl_88D41FC4->scene->table;
        if (t)
            _InterlockedIncrement(&t->refs);
        fn_881FFA10(&h, t, &name, 1);
        if (t)
            ts4_if_atomic_interlocked_dec_881876D0(t);
        ts4_call_seq_u32_off0_8819AD80(&name);
        if (h) {
            if ((unsigned char)ts4_loop_get_u32_off0_881CB498(h->obj, lbl_88C698BC)) {
                u32 r = h->obj;
                ts4_if_atomic_interlocked_dec_881876D0(h);
                h = 0;
                ts4_call_seq_fn_881B19A0_881C6008(&v);
                return r;
            }
            if (h) {
                ts4_if_atomic_interlocked_dec_881876D0(h);
                h = 0;
            }
        }
        ts4_call_seq_fn_881B19A0_881C6008(&v);
        return 0;
    }
    {
        u32 r = c->owner->obj;
        ts4_call_seq_fn_881B19A0_881C6008(&v);
        return r;
    }
}
