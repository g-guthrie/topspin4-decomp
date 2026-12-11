/* nearmiss: 19 off (LTCG /Oc, --context src/xbox360/pp1_pool_primer.c); 0x886F9110 ctor, vtable lbl_880F210C.
 * All 18 stores are now in the target's order (float stores through a separate float pointer, restrict `o`),
 * with the named constants (1.0f = g_ts4_script_constants[0], 0.0f = g_ts4_event_value) instead of pool literals.
 * Concrete blocker: prologue schedule and registers only. Target: lis,lis,lis, li 0, li 1, addi vt, lfs f0, li 0xd,
 * then the 0.0 load into f13 after two stores; ours materialises li 0 / li 1 before the second lis, sinks the
 * 0.0 load to its store (f0) and puts li 0xd / addi vt late. Hoisted locals without the float pointer give the
 * target's head but move the stfs up (21 off). */
typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8;
extern void *lbl_880F210C;
extern const float g_ts4_script_constants[]; extern const float g_ts4_event_value;
typedef struct O { void *vt; int f4, f8; u8 bC, bD; char padE[2]; u8 b10; char pad11[3]; int f14; float f18, f1C, f20, f24; int f28, f2C, f30; int f34, f38, f3C, f40; } O;
O *fn_886F9110(O *__restrict o)
{
    float one = g_ts4_script_constants[0];
    float zero = g_ts4_event_value;
    float *f = &o->f18;
    o->f8 = 0; o->f4 = 0; o->bC = 1; o->bD = 0; o->b10 = 0; f[0] = one; f[1] = one; o->f14 = 0; f[2] = one; o->f2C = 0; f[3] = zero; o->f30 = 0xD;
    o->vt = &lbl_880F210C;
    o->f34 = 0;
    o->f38 = 0;
    o->f3C = 0;
    o->f40 = -1;
    o->f28 = -1;
    return o;
}
