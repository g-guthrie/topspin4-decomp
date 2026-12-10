/* nearmiss: 5 real diffs, size 0x228 vs 0x22c (fn_check counts 59 because of the shift; perm best 42 of 59); in the
 * pending branch of the mode-1 arm the target has li r10,0x29; li r11,2 and its own stw r11,0x18(r31); b exit,
 * here the constants take r11/r10 and the state store is cross-jumped into the shared tail. ~25 source shapes
 * (store order, inline setter, state variable, early returns, switch, inline arm, LTCG /Oc) give the same code.
 * Swing_DLL.xex 0x88909578 (pub): step a button-prompt entry (hold timer thresholds select state 0/2/3/5/6 and
 * post the named prompt events through 0x88907570). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2jPsPrompt {
    u8 pad00[3];
    u8 active;          /* 0x03 */
    u8 pad04[0xc];
    u32 arg;            /* 0x10 */
    u32 pad14;
    int state;          /* 0x18 */
    u32 pad1c;
    u8 mode;            /* 0x20 */
    u8 pad21[7];
    u8 kind;            /* 0x28 */
    u8 pad29;
    u8 held;            /* 0x2a */
    u8 pad2b[9];
    u8 shown;           /* 0x34 */
    u8 pad35[7];
    u8 *busy;           /* 0x3c */
    u32 pad40;
    float *time;        /* 0x44 */
    u32 pad48;
    int icon_a;         /* 0x4c */
    int icon_b;         /* 0x50 */
    int pending;        /* 0x54 */
    u32 id_main;        /* 0x58 */
    u32 id_alt;         /* 0x5c */
} Q5f2jPsPrompt;
typedef struct Q5f2jPsOwner { u8 pad[0x240]; u8 enabled; } Q5f2jPsOwner;
extern const float lbl_8814B440;
extern const float lbl_880D0938;
extern const float lbl_880D0934;
extern char lbl_880D991C[];
extern char lbl_880D9934[];
extern char lbl_880D9950[];
extern void fn_88907570(Q5f2jPsOwner *self, u32 id, const char *name, u32 arg);
extern void fn_88909360(Q5f2jPsOwner *self, Q5f2jPsPrompt *e);
void fn_88909578(Q5f2jPsOwner *self, Q5f2jPsPrompt *e);
static __forceinline u8 q5f2j_ps_held(const Q5f2jPsPrompt *e)
{
    return e->held && e->kind == 1;
}

void fn_88909578(Q5f2jPsOwner *self, Q5f2jPsPrompt *e)
{
    if (e->active && !*e->busy) {
        float t = *e->time;
        if (t > lbl_8814B440) {
            if (t >= lbl_880D0938) {
                e->icon_a = 0;
                e->icon_b = 0;
                e->state = 3;
                e->shown = 0;
                fn_88907570(self, e->id_main, lbl_880D991C, e->arg);
                fn_88909360(self, e);
            } else if (t >= lbl_880D0934) {
                e->state = 0;
            } else if (e->pending == 0) {
                fn_88907570(self, e->id_main, lbl_880D9934, e->arg);
                e->state = 5;
                e->shown = 1;
            } else {
                e->icon_a = 0;
                e->icon_b = 0;
                e->state = 2;
            }
        }
        return;
    }
    if (e->mode == 1 && !q5f2j_ps_held(e)) {
        if (*e->time >= lbl_880D0934) {
            e->shown = 0;
            if (e->pending != 0) {
                e->icon_a = 0x29;
                e->icon_b = 0x29;
                e->state = 2;
            } else {
                e->icon_a = 0;
                e->icon_b = 0;
                e->state = 3;
                fn_88907570(self, e->id_main, lbl_880D991C, e->arg);
            }
        }
        return;
    }
    if (e->pending != 0 && !self->enabled) {
        e->state = 0;
        return;
    }
    fn_88907570(self, e->id_main, lbl_880D9934, e->arg);
    e->state = 5;
    e->shown = 1;
    if (e->kind == 1) {
        fn_88907570(self, e->id_alt, lbl_880D9950, e->arg);
        e->state = 6;
    }
}
