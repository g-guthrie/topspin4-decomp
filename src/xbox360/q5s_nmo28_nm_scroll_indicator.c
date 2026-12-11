/* Update a list's scroll indicator (q5s_nmo28). When the list has an indicator object (+0x64): in
 * continuous mode (bit 0x80 of +0x7D) set it to pos / (count - 1); otherwise set it to 0, 1 or 0.5 for the
 * first page, the last page or anything between, then show it when the items do not fit one page (+0x4C),
 * or hide it and reset it to 0. Route: LTCG, /Oc, with pp1_pool_primer.c as context for the 1.0f pool
 * constant (g_ts4_script_constants + 0). Lever: each branch makes its own fn_881FCB00 call; a shared call
 * after the if/else through a float variable leaves an extra `mr r3,r31` in the else branch. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo28SbObj Q5sNmo28SbObj;
typedef struct Q5sNmo28SbObjVt {
    void *m[18];
    void (*set_visible)(Q5sNmo28SbObj *o, int on); /* +0x48 */
} Q5sNmo28SbObjVt;
struct Q5sNmo28SbObj { Q5sNmo28SbObjVt *vt; };
typedef struct Q5sNmo28SbSelf {
    u8 pad[0x28];
    u32 first;          /* +0x28 */
    u32 pos;            /* +0x2c */
    u8 pad2[0x1c];
    u32 page;           /* +0x4c, items per page */
    u8 pad3[0x14];
    Q5sNmo28SbObj *bar; /* +0x64, tested with a signed compare */
    u8 pad4[0x15];
    u8 flags;           /* +0x7d, 0x80 = continuous */
} Q5sNmo28SbSelf;
extern const char lbl_8814B910[];
extern const float g_ts4_script_constants[];
extern u32 ts4_if_call_seq_u8_off7d_881E1480(Q5sNmo28SbSelf *self);
extern void fn_881FCB00(Q5sNmo28SbObj *o, float v, int flag);

/* 0x881E0970 */
void ts4_list_update_scroll_indicator_881E0970(Q5sNmo28SbSelf *self)
{
    if ((int)(unsigned long)self->bar != 0) {
        if (self->flags & 0x80) {
            u32 pos = self->pos;
            fn_881FCB00(self->bar, (float)pos / (float)(ts4_if_call_seq_u8_off7d_881E1480(self) - 1), 0);
        } else {
            u32 first = self->first;
            u32 n = ts4_if_call_seq_u8_off7d_881E1480(self);
            float zero = *(const float *)(lbl_8814B910 - 0x4d0);
            float v;
            if (first == 0)
                v = zero;
            else if (first == n - self->page + 1)
                v = g_ts4_script_constants[0];
            else
                v = *(const float *)lbl_8814B910;
            fn_881FCB00(self->bar, v, 1);
            if (n > self->page - 1) {
                self->bar->vt->set_visible(self->bar, 1);
            } else {
                self->bar->vt->set_visible(self->bar, 0);
                fn_881FCB00(self->bar, zero, 0);
            }
        }
    }
}
