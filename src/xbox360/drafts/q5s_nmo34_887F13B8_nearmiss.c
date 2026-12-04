/* nmo34 2026-12-03: nearmiss 16 off. Swing_DLL.xex 0x887F13B8 (0xfc, LTCG /Oc): constructor; fn_88617D88 base ctor,
 * vt lbl_880E45B8, counters/defaults (+0x28=0x1e0, +0x2c=3, hash pair 0xDFA2AFF1/0x1DCA7285, float lbl_8814B910),
 * zero the rest, register in lbl_88D45A00. Store order matches only with a volatile self (plain stores: 26 off,
 * loop for +0x78 array: 56 off). Remaining: target materializes constants as 0xdfa2, float hi, 0x1dca, 0x1e0, 3
 * (r8..r4) interleaved with the first stores; ours 0x1e0, 3, 0xdfa2, float, 0x1dca. Tried: no /Oc, /Ob1, partial
 * volatile (51), forceinline init helper with all 120 arg orders (26), constants in locals in either order (16/59).
 * Check: fn_check_ltcg.py <this> ts4_cf_ctor_887F13B8=0x887F13B8 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34CfSelf {
    const void *vt;             /* 0x000 */
    u8 pad04[0x1c - 4];
    u32 f1c, f20, f24;          /* 0x01c */
    u32 f28, f2c;               /* 0x028 */
    u32 f30, f34, f38;          /* 0x030 */
    u32 f3c, f40;               /* 0x03c */
    float f44;                  /* 0x044 */
    u8 b48, b49, b4a, b4b, b4c; /* 0x048 */
    u8 pad4d[3];
    u32 f50, f54, f58;          /* 0x050 */
    u32 pad5c, pad60;
    u32 f64, f68, f6c, f70, f74;/* 0x064 */
    u32 f78[13];                /* 0x078 */
} Q5sNmo34CfSelf;
extern const void *lbl_880E45B8[];
extern const float lbl_8814B910;
extern Q5sNmo34CfSelf *lbl_88D45A00;
extern void fn_88617D88(void *self);
Q5sNmo34CfSelf *ts4_cf_ctor_887F13B8(volatile Q5sNmo34CfSelf *self)
{
    fn_88617D88((void *)self);
    self->f1c = 0;
    self->vt = lbl_880E45B8;
    self->f20 = 0;
    self->f24 = 0;
    self->f30 = 0;
    self->f28 = 0x1e0;
    self->f2c = 3;
    self->f34 = 0;
    self->f38 = 0;
    self->f3c = 0xDFA2AFF1u;
    self->f40 = 0x1DCA7285u;
    self->f44 = lbl_8814B910;
    self->b48 = 0;
    self->b49 = 0;
    self->b4a = 0;
    self->b4b = 0;
    self->b4c = 0;
    self->f78[0] = 0;
    self->f78[1] = 0;
    self->f78[2] = 0;
    self->f78[3] = 0;
    self->f78[4] = 0;
    self->f78[5] = 0;
    self->f78[6] = 0;
    self->f78[7] = 0;
    self->f78[8] = 0;
    self->f78[9] = 0;
    self->f78[10] = 0;
    self->f78[11] = 0;
    self->f78[12] = 0;
    self->f6c = 0;
    self->f54 = 0;
    self->f58 = 0;
    self->f50 = 0;
    self->f68 = 0;
    self->f70 = 0;
    self->f74 = 0;
    lbl_88D45A00 = (Q5sNmo34CfSelf *)self;
    self->f64 = 0;
    return (Q5sNmo34CfSelf *)self;
}
