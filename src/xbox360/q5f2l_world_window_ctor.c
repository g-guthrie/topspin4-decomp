/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - world: window object constructor.
 * Byte-matched with tools/fn_check.py (/Oc). Replaces the equivalence-tier copy
 * ts4_window_obj_ctor_888DF740 in eq_q5_gameplay_small_d.c. */
typedef unsigned int u32;
typedef unsigned char u8;

extern void *fn_88617D88(void *self);
extern char lbl_880DBD80[];

typedef struct Q5f2lHandle12 { u32 node, offset, extra; } Q5f2lHandle12;
typedef struct Q5f2lPair { u32 a, b; } Q5f2lPair;
typedef struct Q5f2lWinObj {
    void *vtbl;             /* +0x00 */
    char base[0x18];
    Q5f2lPair pair;         /* +0x1c */
    u32 w24;                /* +0x24 */
    Q5f2lHandle12 h28;      /* +0x28 */
    Q5f2lHandle12 h34;      /* +0x34 */
    u8 b40;                 /* +0x40 */
} Q5f2lWinObj;

static __inline void q5f2l_handle_null(Q5f2lHandle12 *h) { h->node = 0; h->extra = 0; h->offset = 0xfffff; }
static __inline void q5f2l_pair_zero(Q5f2lPair *p) { p->a = 0; p->b = 0; }

/* Swing_DLL.xex 0x888DF740: base-construct (88617D88), set the vtable, zero three words and
 * reset two 12-byte handles to the null handle {0, 0xfffff, 0}. Callers use the fn_ name. */
Q5f2lWinObj *fn_888DF740(Q5f2lWinObj *o)
{
    fn_88617D88(o);
    o->vtbl = lbl_880DBD80;
    q5f2l_pair_zero(&o->pair);
    o->w24 = 0;
    q5f2l_handle_null(&o->h28);
    q5f2l_handle_null(&o->h34);
    o->b40 = 0;
    return o;
}
