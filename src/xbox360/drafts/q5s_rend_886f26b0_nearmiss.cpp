/* nmo4 2026-12-02: plain /Oc is 15 off (size 0x48); LTCG + pp1 /Oc is 2 off (lfs before lvx128). Tried lever N (pointer to v_00 / f_28, taken first or inline), a vector local, explicit g_ts4_script_constants[71] (8 off), pointer locals (15), and moving the vector or the float store to each of the 9 positions (20 orders, all 2): the store order in the source does not matter. */
/* nearmiss: 2 off; blocker: order of the two constant loads. Target materialises &lbl_880FC650 first and does
 * lvx before lfs (pool +0x11C = 1e10f); every form gives the pool address first and lfs before lvx. All stores
 * are in the target's order with this statement order. Tried: literal vs g_ts4_script_constants[0x11C/4],
 * vector through a local / inline helper / pointer, moving the vector statement, placement-new ctor,
 * perm_auto 105 candidates (no gain). */
#include "ts4_vector.h"
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" const __vector4 lbl_880FC650;   /* zero vector */
struct Ts4RendItem34 {
    __vector4 v_00;     /* +0x00 */
    char pad_0010[8];
    u32 f_18;           /* +0x18 */
    u32 f_1C;           /* +0x1C */
    int f_20;           /* +0x20: -1 */
    u32 f_24;           /* +0x24: the argument */
    float f_28;         /* +0x28: 1e10f */
    u8 f_2C;            /* +0x2C */
    u8 f_2D;            /* +0x2D */
    int f_30;           /* +0x30: 13 */
};
/* 0x886F26B0: reset an item record (first argument unused: probably a member of an empty owner). */
extern "C" void ts4_rend_item_reset_886F26B0(void *self, Ts4RendItem34 *o, u32 v)
{
    (void)self;
    o->f_24 = v; o->f_2C = 0; o->f_1C = 0; o->f_18 = 0; o->f_28 = 1e10f; o->f_30 = 13;
    o->v_00 = lbl_880FC650; o->f_2D = 0; o->f_20 = -1;
}
