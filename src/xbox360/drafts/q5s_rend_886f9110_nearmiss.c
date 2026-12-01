/* nearmiss: ~20 off (plain and LTCG /Oc); 0x886F9110 ctor, vtable lbl_880F210C.
 * Blocker: target stores in source order f8,f4,bC,bD,b10,f18,f1C,f14,f20,f2C,f24,f30,vt,f34,f38,
 * f3C,f40,f28 with the stfs kept between the int stores; cl hoists/groups the float stores in
 * every form tried (direct, sub-struct forceinline init, extern float reloads). */
typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8;
extern void *lbl_880F210C;
typedef struct O { void *vt; int f4, f8; u8 bC, bD; char padE[2]; u8 b10; char pad11[3]; int f14; float f18, f1C, f20, f24; int f28, f2C, f30; int f34, f38, f3C, f40; } O;
O *f(O *o)
{
    o->f8 = 0; o->f4 = 0; o->bC = 1; o->bD = 0; o->b10 = 0; o->f18 = 1.0f; o->f1C = 1.0f; o->f14 = 0; o->f20 = 1.0f; o->f2C = 0; o->f24 = 0.0f; o->f30 = 0xD;
    o->vt = &lbl_880F210C;
    o->f34 = 0;
    o->f38 = 0;
    o->f3C = 0;
    o->f40 = -1;
    o->f28 = -1;
    return o;
}
