/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - input: flag object constructor.
 * Byte-matched with tools/fn_check.py (/Oc). Replaces the equivalence-tier copy
 * ts4_flag_obj_ctor_88886608 in eq_q5_gameplay_small_d.c. */
typedef unsigned int u32;
typedef unsigned char u8;

extern void *fn_88617D88(void *self);
extern char lbl_880DF438[];
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];

typedef struct Q5f2lWords5 { u32 w4, w8, wc, w10, w14; } Q5f2lWords5;
typedef struct Q5f2lShell {
    void *vtbl;             /* +0x00 */
    Q5f2lWords5 w;          /* +0x04 */
    char pad18[4];
    u8 b1c;                 /* +0x1c */
} Q5f2lShell;
typedef struct Q5f2lFlagObj {
    void *vtbl;             /* +0x00 */
    char base[0x18];
    u8 b1c;                 /* +0x1c */
    u8 b1d;                 /* +0x1d */
    char pad1e[2];
    Q5f2lShell sub;         /* +0x20 */
} Q5f2lFlagObj;

static __inline void q5f2l_words5_zero(Q5f2lWords5 *w) { w->w4 = 0; w->w8 = 0; w->wc = 0; w->w10 = 0; w->w14 = 0; }
/* the nested helper call keeps the dead `addi r10,r31,0x20` of the original */
static __inline void q5f2l_shell_init(Q5f2lShell *s)
{
    s->vtbl = ts4_vtbl_Ts4TrackerShell880D6B70;
    s->b1c = 0;
    q5f2l_words5_zero(&s->w);
}

/* Swing_DLL.xex 0x88886608: base-construct (88617D88), clear both flags, set the vtable and
 * construct the tracker shell member at +0x20. Callers use the fn_ name. */
Q5f2lFlagObj *fn_88886608(Q5f2lFlagObj *o)
{
    fn_88617D88(o);
    o->b1c = 0;
    o->vtbl = lbl_880DF438;
    o->b1d = 0;
    q5f2l_shell_init(&o->sub);
    return o;
}
