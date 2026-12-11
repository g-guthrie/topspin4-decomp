/* nearmiss: 58 off at 0x888C9850, size 0xe8 vs 0xec; Ts4TrackerShell member ctor whose sub-ctors were LTCG-inlined from another (unmatched) module; needs that module's source as context. Header from scratch hdr inlined below. */
#include "include/ts4/ts4.h"
#include "include/ts4/classes.h"
typedef unsigned int u32; typedef unsigned char u8;
extern "C" const float g_ts4_script_constants[];
struct In48 { int a, b, c; In48(); void Clear(); };
struct Sub3C {
    int f0, f4, f8; In48 in; int f18, f1c, f20, f24, f28; u8 b2c; char p2d[3]; int f30, f34; float f38; int f3c, f40, f44, f48;
    Sub3C();
    void Reset();
};
struct In90 { int v; In90(); };
struct Sub88 {
    u8 b0, b1, b2, b3; int f4; In90 f8; int fc;
    Sub88();
    void Reset();
};
struct Obj {
    Ts4TrackerShell shell; u32 f4; int f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34; u8 b38; char p39[3];
    Sub3C s3c; Sub88 s88; char p98[0x18]; int fb0;
    Obj(u32 a);
};
Obj::Obj(u32 a) : f8(0), fc(0), f10(0), f14(0), f18(0), f1c(0), f20(0), f24(0), f28(0), f2c(0), f30(0x3c), f34(0), b38(0)
{
    fb0 = 1;
    f4 = a;
}
