/* Swing_DLL.xex 0x88272870: member-wise assignment of a 0xB0-byte record made of four 0x2C-byte segments
 * (math). Each segment is {float+flag, four floats+two flags, two floats+flag, float}; the three leaf
 * groups have their own (inlined) operator=, which is what leaves the dead `addi` of each later segment
 * address (source then destination) at the top of the function. Field meaning not established.
 * Codegen notes: the outer function returns void (returning the destination swaps the last addi pair);
 * a plain-float segment (no leaf operator=) drops the addi; an array of four becomes a loop. */
typedef unsigned char u8;

struct Q5f1gSegHead {
    float v;                                     /* +0x00 */
    u8 on;                                       /* +0x04 */
    Q5f1gSegHead &operator=(const Q5f1gSegHead &o) { v = o.v; on = o.on; return *this; }
};
struct Q5f1gSegQuad {
    float f08, f0c, f10, f14;                    /* +0x08 */
    u8 b18, b19;                                 /* +0x18 */
    Q5f1gSegQuad &operator=(const Q5f1gSegQuad &o)
    {
        f08 = o.f08; f0c = o.f0c; f10 = o.f10; f14 = o.f14; b18 = o.b18; b19 = o.b19;
        return *this;
    }
};
struct Q5f1gSegTail {
    float f1c, f20;                              /* +0x1C */
    u8 b24;                                      /* +0x24 */
    Q5f1gSegTail &operator=(const Q5f1gSegTail &o) { f1c = o.f1c; f20 = o.f20; b24 = o.b24; return *this; }
};
struct Q5f1gCurveSeg {
    Q5f1gSegHead head;                           /* +0x00 */
    Q5f1gSegQuad quad;                           /* +0x08 */
    Q5f1gSegTail tail;                           /* +0x1C */
    float f28;                                   /* +0x28 */
};
struct Q5f1gCurveSet {
    Q5f1gCurveSeg a, b, c, d;                    /* +0x00, +0x2C, +0x58, +0x84 */
};

extern "C" void ts4_curve_set_assign_88272870(Q5f1gCurveSet *dst, const Q5f1gCurveSet *src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
