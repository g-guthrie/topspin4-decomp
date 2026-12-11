/* nearmiss: 92 off (0x888C9688, plain); blocker: li -1 (hud->w60 = -1) is hoisted to the function top in r10, target materialises it late as li r8,-1 at 0x888C9798, which rotates r8/r9/r10 through the whole member-wise copy; with a non-constant instead of -1 the diff drops to 39 (byte-store order, owner-load hoist) */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32; typedef unsigned char u8;
static __forceinline void cp4(u8 *d, const u8 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; }
struct Q5sWorldCfg_A {
    u32 w0, w4, w8, wc, w10, w14, w18; int per_unit; u32 w20, w24, w28;
    u8 fl[4]; u32 w30, w34; float f38; u32 w3c, w40, w44, w48;
    __forceinline Q5sWorldCfg_A &operator=(const Q5sWorldCfg_A &o) {
        w0 = o.w0; w4 = o.w4; w8 = o.w8; wc = o.wc; w10 = o.w10; w14 = o.w14; w18 = o.w18; per_unit = o.per_unit;
        w20 = o.w20; w24 = o.w24; w28 = o.w28;
        cp4(fl, o.fl);
        w30 = o.w30; w34 = o.w34; f38 = o.f38; w3c = o.w3c; w40 = o.w40; w44 = o.w44; w48 = o.w48;
        return *this;
    }
};
struct Q5sWorldCfg_B { u8 b0, b1, b2, b3; u32 w4, w8, wc;
    inline Q5sWorldCfg_B &operator=(const Q5sWorldCfg_B &o) {
        b0 = o.b0; b1 = o.b1; b2 = o.b2; b3 = o.b3; w4 = o.w4; w8 = o.w8; wc = o.wc; return *this;
    }
};
struct Q5sWorldCfg_C { u32 w0, w4, w8; };
struct Q5sWorldCfg_Hud { char p0[0x28]; u32 hash; char p2c[4]; u32 w30; u32 w34; char p38[0x20]; u32 w58; char p5c[4]; int w60; };
struct Q5sWorldCfg_Mid { char p0[0x10]; Q5sWorldCfg_Hud *hud; };
struct Q5sWorldCfg_Owner { char p0[0x44]; Q5sWorldCfg_Mid *mid; };
struct Q5sWorldCfg {
    void *vt; Q5sWorldCfg_Owner *owner; u32 w8, wc, w10, w14, w18, w1c, w20, w24, w28, w2c; int units; int total;
    u8 b38; char p39[3]; Q5sWorldCfg_A a; Q5sWorldCfg_B b; u8 b98, b99, b9a, b9b; char p9c[4]; u32 wa0; char pa4[4]; u32 wa8; u8 bac; char pad[3]; u32 wb0;
};
extern "C" void ts4_world_configure_888C9688(Q5sWorldCfg *self, const Q5sWorldCfg_A *a, const Q5sWorldCfg_B *b, const Q5sWorldCfg_C *c)
{
    self->a = *a;
    self->b = *b;
    self->b98 = 0;
    self->b99 = 0;
    self->total = self->units * a->per_unit;
    self->w8 = 0;
    self->wc = 0;
    self->w10 = 0;
    self->w14 = 0;
    self->w18 = 0;
    self->w1c = 0;
    self->w20 = a->w24;
    self->w24 = a->w20;
    self->b38 = 0;
    self->b9a = 0;
    self->b9b = 0;
    self->bac = 0;
    self->wa0 = 0;
    self->wa8 = 0;
    self->wb0 = a->w28;
    self->w28 = c->w8;
    self->w2c = c->w0;
    self->owner->mid->hud->hash = 0xDFA2AFF1u;
    self->owner->mid->hud->w30 = b->w4;
    self->owner->mid->hud->w34 = 0;
    self->owner->mid->hud->w60 =
    -1
    ;
    self->owner->mid->hud->w58 = self->w24;
}
