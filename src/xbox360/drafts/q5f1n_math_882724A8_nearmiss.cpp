/* NEAR MISS 0x882724A8 (same size 0x3c8, about 200 words differ, all scheduling/slot numbering; LTCG /Oc, no context).
 * Sibling of ts4_curve_owner_assign_88272A10 (q5f1n_math_curve_owner_assign.cpp), same idioms.
 * Target: the dead `addi r11,r4,0xb0; addi r10,r3,0xb0` (word triples) sit in the head, in two registers, after the
 * hoisted items of the six first vectors; six temp slots (-0x90..-0x40), +0x130/+0x140 reuse the -0x40/-0x50 slots.
 * This form: both addi in r11 after the +0x100..+0x120 w stores, and a seventh slot (-0x30).
 * Tried: references to the word group bound before any vector statement (addi early in r11/r10 as in the target, but
 * they then come before the +0xA0 vector's items, seven slots again); bound at the statement or pointer form (same as
 * this); holder operator=, word leaves as arrays (6x3, 3x6, 2x9, 18x1) or nested 2/3 groups (sizes differ); vector
 * assignment by value / via load helper / xyzw struct (no change); vectors in nested mid/end structs (base+index
 * addressing, wrong); pair setters for +0x70/+0x110/+0x130 (wrong). */
/* q5f1n_math: 0x882724A8. Member-wise assignment of a 0x198-byte record: scalar head, eleven aligned vectors
 * (rebuilt from their first three floats with w = 0.0f), six word triples at +0xB0 and six float triples at +0x150.
 * Field meaning not established. */
#include "vx1_vector.h"
typedef unsigned char u8;
typedef unsigned int u32;

union Q5f1nCrV4 {
    __vector4 v;
    float f[4];
};

struct Q5f1nCrVec {
    Q5f1nCrV4 u;
    Q5f1nCrVec &operator=(const Q5f1nCrVec &o)
    {
        Q5f1nCrV4 t;
        t.f[0] = o.u.f[0];
        t.f[1] = o.u.f[1];
        t.f[2] = o.u.f[2];
        t.f[3] = 0.0f;
        u.v = t.v;
        return *this;
    }
};

struct Q5f1nCrF3 {
    float x, y, z;
    Q5f1nCrF3 &operator=(const Q5f1nCrF3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Q5f1nCrI3 {
    u32 x, y, z;
    Q5f1nCrI3 &operator=(const Q5f1nCrI3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Q5f1nCrI3x6 { Q5f1nCrI3 a, b, c, d, e, f; };
struct Q5f1nCrF3x6 { Q5f1nCrF3 a, b, c, d, e, f; };

struct Q5f1nCrRig {
    float f00;               /* +0x000 */
    u32 w04;                 /* +0x004 */
    float f08, f0c, f10;     /* +0x008 */
    u32 w14, w18, w1c, w20, w24, w28, w2c; /* +0x014 */
    u8 b30, b31, b32, b33, b34;            /* +0x030 */
    u8 pad35[0xb];
    Q5f1nCrVec v40, v50, v60, v70, v80;    /* +0x040 */
    float f90, f94, f98;     /* +0x090 */
    u8 pad9c[4];
    Q5f1nCrVec va0;          /* +0x0A0 */
    Q5f1nCrI3x6 words;       /* +0x0B0 */
    u8 padf8[8];
    Q5f1nCrVec v100, v110, v120, v130, v140; /* +0x100 */
    Q5f1nCrF3x6 floats;      /* +0x150 */
};

extern "C" void fn_882724A8(Q5f1nCrRig *dst, const Q5f1nCrRig *src)
{
    dst->f00 = src->f00;
    dst->w04 = src->w04;
    dst->f08 = src->f08;
    dst->f0c = src->f0c;
    dst->f10 = src->f10;
    dst->w14 = src->w14;
    dst->w18 = src->w18;
    dst->w1c = src->w1c;
    dst->w20 = src->w20;
    dst->w24 = src->w24;
    dst->w28 = src->w28;
    dst->w2c = src->w2c;
    dst->b30 = src->b30;
    dst->b31 = src->b31;
    dst->b32 = src->b32;
    dst->b33 = src->b33;
    dst->b34 = src->b34;
    dst->v40 = src->v40;
    dst->v50 = src->v50;
    dst->v60 = src->v60;
    dst->v70 = src->v70;
    dst->v80 = src->v80;
    dst->f90 = src->f90;
    dst->f94 = src->f94;
    dst->f98 = src->f98;
    dst->va0 = src->va0;
    dst->words = src->words;
    dst->v100 = src->v100;
    dst->v110 = src->v110;
    dst->v120 = src->v120;
    dst->v130 = src->v130;
    dst->v140 = src->v140;
    dst->floats = src->floats;
}
