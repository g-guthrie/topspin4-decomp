/* Refresh a percent read-out: when the owner is not frozen (+0x1F) and the item is shown (+0x60), turn the
 * item's float value into "100 - floor(value * 100)" and, when it changed, store it at +0x6C and format it
 * into the item's text field through fn_889074A8 (the value goes in the fifth argument register, r7).
 * Then, when the alternate mode (+0x22) and the hint (+0x2D6) are on, push one of two fixed strings into
 * the ref slot at +0x2CC (q5s_nmo28). Route: LTCG, /Oc, with pp1_pool_primer.c as context for the
 * 100.0f pool constant (g_ts4_script_constants + 0x20). */
typedef unsigned char u8;

typedef struct Q5sNmo28PcItem {
    u8 pad[0x10];
    void *label_a;      /* +0x10 */
    void *label_b;      /* +0x14 */
    u8 pad2[0x48];
    u8 shown;           /* +0x60 */
    u8 pad3[3];
    float *value;       /* +0x64 */
    u8 pad4[4];
    int percent;        /* +0x6C */
    u8 pad5[4];
    void *field;        /* +0x74 */
} Q5sNmo28PcItem;

typedef struct Q5sNmo28PcSelf {
    u8 pad[0x1F];
    u8 frozen;          /* +0x1F */
    u8 pad2[2];
    u8 alt;             /* +0x22 */
    u8 pad3[0x2A1];
    u8 has_slot;        /* +0x2C4 */
    u8 pad4[7];
    void *slot;         /* +0x2CC */
    u8 pad5[4];
    u8 mode;            /* +0x2D4 */
    u8 pad6;
    u8 show_hint;       /* +0x2D6 */
} Q5sNmo28PcSelf;

extern double floor(double);
extern const char lbl_880D9818[];
extern const char lbl_880D982C[];
extern const char lbl_880D9848[];
extern void fn_889074A8(Q5sNmo28PcSelf *self, void *field, const char *fmt_arg, void *label, int value);
extern void *ts4_assign_text_from_c_string(char **out, const char *s);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern void *ts4_refslot_get_or_create_881CECD0(void *slot);
extern void fn_881C31D0(void *obj, char **text, int flags);

/* 0x88908A18 */
void ts4_percent_label_refresh_88908A18(Q5sNmo28PcSelf *self, Q5sNmo28PcItem *it)
{
    if (!self->frozen && it->shown) {
        int v = (int)(float)floor(*it->value * 100.0f);
        v = 100 - v;
        if (it->percent != v) {
            it->percent = v;
            fn_889074A8(self, it->field, lbl_880D9818, self->alt ? it->label_b : it->label_a, v);
        }
    }
    if (self->alt && self->show_hint) {
        char *t;
        void *slot;
        ts4_assign_text_from_c_string(&t, self->mode ? lbl_880D982C : lbl_880D9848);
        slot = self->slot;
        if (self->has_slot)
            fn_881C31D0(ts4_refslot_get_or_create_881CECD0(slot), &t, 0);
        ts4_call_seq_u32_off0_8819AD80(&t);
    }
}
