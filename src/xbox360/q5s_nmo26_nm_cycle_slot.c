/* 0x881E0628: step the object's position backwards modulo the entry count
 * (signed %, trapped divide, so NO /Oc), look up the named slot entry for
 * lbl_880E8AE8 through ts4_if_call_seq_lbl_880E7494_881E0B80 and
 * fn_881C2CB8, bind two callbacks into the entry's lists (+0x0C, +0x10)
 * with ts4_bind_callback_u32_881E1E50, apply the entry with fn_881C3268, refresh with
 * ts4_list_update_scroll_indicator_881E0970 and drop the entry handle.
 * Route: ltcg, no flags (the target keeps the twllei/twi divide traps).
 * Lever: the handle is copied into its register local with a volatile read
 * (t = *(T *volatile *)&h); a plain copy schedules `addi r3,r30,0xc` ahead of
 * the callback address (2 off).
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_obj_cycle_slot_881E0628=0x881E0628
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo26CsH { char pad[0xc]; void *l0; void *l1; } Q5sNmo26CsH;
typedef struct Q5sNmo26CsObj { char pad0[0x28]; int pos; char pad2c[0x48]; void *slots; } Q5sNmo26CsObj;
extern int ts4_if_call_seq_u8_off7d_881E1480(Q5sNmo26CsObj *self);
extern const char lbl_880E8AE8[];
extern void ts4_assign_text_from_c_string(char **out, const char *s);
extern char **ts4_if_call_seq_lbl_880E7494_881E0B80(char **out, Q5sNmo26CsObj *self, char **name, u32 f);
extern void *ts4_refslot_get_or_create_881CECD0(void *key);
extern void fn_881C2CB8(void **out, void *slot, char **name);
extern void ts4_bind_callback_u32_881E1E50(void *list, Q5sNmo26CsObj *self, void *fn);
extern void ts4_chain_pull_slot_values_881E0E28(void);
extern void ts4_call_seq_fn_881E0A88_881E0F78(void);
extern void fn_881C3268(void *slot, void **h, u32 a);
extern void ts4_list_update_scroll_indicator_881E0970(Q5sNmo26CsObj *self);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);

void ts4_obj_cycle_slot_881E0628(Q5sNmo26CsObj *self, u32 a1)
{
    int n;
    char *name;
    char *tmp;
    void *h;
    Q5sNmo26CsH *t;
    n = ts4_if_call_seq_u8_off7d_881E1480(self);
    self->pos = (n + self->pos - 1) % n;
    ts4_assign_text_from_c_string(&name, lbl_880E8AE8);
    fn_881C2CB8(&h, ts4_refslot_get_or_create_881CECD0(self->slots),
                ts4_if_call_seq_lbl_880E7494_881E0B80(&tmp, self, &name, 1));
    ts4_str_release(tmp);
    ts4_str_release(name);
    t = *(Q5sNmo26CsH *volatile *)&h;
    ts4_bind_callback_u32_881E1E50(&t->l0, self, (void *)ts4_chain_pull_slot_values_881E0E28);
    ts4_bind_callback_u32_881E1E50(&t->l1, self, (void *)ts4_call_seq_fn_881E0A88_881E0F78);
    fn_881C3268(ts4_refslot_get_or_create_881CECD0(self->slots), &h, a1);
    ts4_list_update_scroll_indicator_881E0970(self);
    if (t != 0) ts4_if_atomic_interlocked_dec_881876D0(t);
}
