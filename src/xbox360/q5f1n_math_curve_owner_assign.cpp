/* q5f1n_math: 0x88272A10. Member-wise assignment of a 0x170-byte record that embeds the curve set at +0x40.
 * The four aligned vectors (+0x00, +0x10, +0x110, +0x120) are rebuilt from their first three floats with w = 0.0f;
 * the nine floats at +0x140 are three float3 leaves with their own operator=. Field meaning not established.
 * Codegen notes (LTCG /Oc with NO context, not even the pool primer; plain /Oc gives the same bytes): literal 0.0f (kept once in f31), not the extern float; the three float3 leaves give
 * the dead addi pair for +0x140; the vector pair is assigned through a two-reference setter (a nested
 * operator=(const Pair &) leaves one more dead addi of src+0x110, flat members lose the shared dst+0x110 base). */
#include "vx1_vector.h"
typedef unsigned char u8;
typedef unsigned int u32;

struct Q5f1nCoCurveSet { u8 raw[0xb0]; };
extern "C" void ts4_curve_set_assign_88272870(Q5f1nCoCurveSet *dst, const Q5f1nCoCurveSet *src);

union Q5f1nCoV4 {
    __vector4 v;
    float f[4];
};

struct Q5f1nCoVec {
    Q5f1nCoV4 u;
    Q5f1nCoVec &operator=(const Q5f1nCoVec &o)
    {
        Q5f1nCoV4 t;
        t.f[0] = o.u.f[0];
        t.f[1] = o.u.f[1];
        t.f[2] = o.u.f[2];
        t.f[3] = 0.0f;
        u.v = t.v;
        return *this;
    }
};

struct Q5f1nCoPair {
    Q5f1nCoVec a, b;
    void set(const Q5f1nCoVec &x, const Q5f1nCoVec &y) { a = x; b = y; }

};

struct Q5f1nCoF3 {
    float x, y, z;
    Q5f1nCoF3 &operator=(const Q5f1nCoF3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Q5f1nCoTail {
    Q5f1nCoF3 a, b, c;
};

struct Q5f1nCoOwner {
    Q5f1nCoVec v00;          /* +0x000 */
    Q5f1nCoVec v10;          /* +0x010 */
    u32 w20;                 /* +0x020 */
    float f24;               /* +0x024 */
    u8 b28, b29;             /* +0x028 */
    float f2c, f30;          /* +0x02C */
    u8 pad34[0xc];
    Q5f1nCoCurveSet curves;  /* +0x040 */
    float ff0;               /* +0x0F0 */
    u32 wf4;                 /* +0x0F4 */
    float ff8;               /* +0x0F8 */
    u8 bfc;                  /* +0x0FC */
    u32 w100;                /* +0x100 */
    u8 b104;                 /* +0x104 */
    Q5f1nCoPair pair;        /* +0x110 */
    float f130;              /* +0x130 */
    u8 b134, b135;           /* +0x134 */
    u32 w138;                /* +0x138 */
    u8 pad13c[4];
    Q5f1nCoTail tail;        /* +0x140 */
};

extern "C" void ts4_curve_owner_assign_88272A10(Q5f1nCoOwner *dst, const Q5f1nCoOwner *src)
{
    dst->v00 = src->v00;
    dst->v10 = src->v10;
    dst->w20 = src->w20;
    dst->f24 = src->f24;
    dst->b28 = src->b28;
    dst->b29 = src->b29;
    dst->f2c = src->f2c;
    dst->f30 = src->f30;
    ts4_curve_set_assign_88272870(&dst->curves, &src->curves);
    dst->ff0 = src->ff0;
    dst->wf4 = src->wf4;
    dst->ff8 = src->ff8;
    dst->bfc = src->bfc;
    dst->w100 = src->w100;
    dst->b104 = src->b104;
    dst->pair.set(src->pair.a, src->pair.b);
    dst->f130 = src->f130;
    dst->b134 = src->b134;
    dst->b135 = src->b135;
    dst->w138 = src->w138;
    dst->tail = src->tail;
}
