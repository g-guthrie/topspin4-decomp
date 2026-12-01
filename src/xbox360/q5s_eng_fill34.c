/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): uninitialized_fill over 0x34-byte records (q5s eng).
 * Route: LTCG (/Oc). Context: src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_fill34.json.
 *
 * Same shape as ts4_e90_fill_88217C60 (cx27_core_d.c): the scalar fields of *val are read once before the loop.
 * The 0x14-byte name goes through fn_8856AAF8 (memcpy), the six-word block at +0x18 is a struct assignment:
 * cl copies it with an lwzu/stwu ctr loop, while an explicit six-iteration loop is fully unrolled.
 */
typedef unsigned int u32;
typedef struct Ts4Words6 { u32 w[6]; } Ts4Words6;
typedef struct Ts4Item34 {
    char name[0x14];   /* +0x00 */
    u32 f14;           /* +0x14 */
    Ts4Words6 g;       /* +0x18 */
    u32 f30;           /* +0x30 */
} Ts4Item34;

extern void *fn_8856AAF8(void *dst, const void *src, u32 n);

/* Swing_DLL.xex 0x881AC438: construct copies of *val over [first, last) */
void ts4_item34_fill_881AC438(Ts4Item34 *first, Ts4Item34 *last, const Ts4Item34 *val)
{
    u32 f14, f30;
    const Ts4Words6 *g;
    if (first == last) return;
    f14 = val->f14;
    g = &val->g;
    f30 = val->f30;
    do {
        fn_8856AAF8(first->name, val->name, 0x14);
        first->f14 = f14;
        first->g = *g;
        first->f30 = f30;
        first++;
    } while (first != last);
}
