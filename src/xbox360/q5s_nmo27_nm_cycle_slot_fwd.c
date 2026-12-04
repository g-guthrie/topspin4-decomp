/* 0x881E07A8: forward counterpart of ts4_obj_cycle_slot_881E0628
 * (q5s_nmo26_nm_cycle_slot.c). When flag 0x40 at +0x7c is set: step the
 * position back modulo the entry count, call fn_881C3428(slot, 1), force the
 * apply argument to 1 and step forward again. Then look up the named entry for
 * lbl_880E8AFC, bind ts4_if_get_u32_off0_881E0C00 / ts4_chain_push_slot_values_881E0CA0
 * into the entry's lists (+0x0C, +0x10), apply it with fn_881C3268 and drop the handle.
 * Route: ltcg, no flags (signed % keeps the twllei/twi divide traps).
 * Levers: volatile handle copy (from nmo26 cycle_slot); the back-step reads pos
 * through an address-taken local (lever A) to get `add r11,r11,r30` (pos first).
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo27CfH { char pad[0xc]; void *l0; void *l1; } Q5sNmo27CfH;
typedef struct Q5sNmo27CfObj { char pad0[0x2c]; int pos; char pad30[0x44]; void *slots; char pad78[4]; u8 flags; } Q5sNmo27CfObj;
extern int ts4_if_call_seq_u8_off7d_881E1480(Q5sNmo27CfObj *self);
extern const char lbl_880E8AFC[];
extern void ts4_assign_text_from_c_string(char **out, const char *s);
extern char **ts4_if_call_seq_lbl_880E7494_881E0B80(char **out, Q5sNmo27CfObj *self, char **name, u32 f);
extern void *ts4_refslot_get_or_create_881CECD0(void *key);
extern void fn_881C2CB8(void **out, void *slot, char **name);
extern void fn_881C3428(void *slot, u32 a);
extern void ts4_bind_callback_u32_881E1E50(void *list, Q5sNmo27CfObj *self, void *fn);
extern void ts4_if_get_u32_off0_881E0C00(void);
extern void ts4_chain_push_slot_values_881E0CA0(void);
extern void fn_881C3268(void *slot, void **h, u32 a);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);

void ts4_obj_cycle_slot_fwd_881E07A8(Q5sNmo27CfObj *self, u32 a1)
{
    int n;
    char *name;
    char *tmp;
    void *h;
    Q5sNmo27CfH *t;
    n = ts4_if_call_seq_u8_off7d_881E1480(self);
    if (self->flags & 0x40) {
        { int p; int *pp = &p; *pp = self->pos; self->pos = (*pp + n - 1) % n; }
        fn_881C3428(ts4_refslot_get_or_create_881CECD0(self->slots), 1);
        a1 = 1;
        self->pos = (self->pos + 1) % n;
    }
    ts4_assign_text_from_c_string(&name, lbl_880E8AFC);
    fn_881C2CB8(&h, ts4_refslot_get_or_create_881CECD0(self->slots),
                ts4_if_call_seq_lbl_880E7494_881E0B80(&tmp, self, &name, 1));
    ts4_str_release(tmp);
    ts4_str_release(name);
    t = *(Q5sNmo27CfH *volatile *)&h;
    ts4_bind_callback_u32_881E1E50(&t->l0, self, (void *)ts4_if_get_u32_off0_881E0C00);
    ts4_bind_callback_u32_881E1E50(&t->l1, self, (void *)ts4_chain_push_slot_values_881E0CA0);
    fn_881C3268(ts4_refslot_get_or_create_881CECD0(self->slots), &h, a1);
    if (t != 0) ts4_if_atomic_interlocked_dec_881876D0(t);
}
