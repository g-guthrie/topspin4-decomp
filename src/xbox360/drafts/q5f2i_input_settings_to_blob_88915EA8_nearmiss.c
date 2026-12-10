/* nearmiss: 28 off (perm best 28, 354 candidates), plain route; fn_88915EA8 (input, settings object -> self-relative blob;
 * the inverse 0x88916158 is matched in q5f2i_input_settings_from_blob.c with the same statements mirrored).
 * The scalar fields, the first sub-record and its 5-entry table (through +0x1C8) are byte-exact. The 28
 * differences are all in the second 5-entry table (offset word at sub+0x18), from its second store on:
 * same instructions, but the value / address temporaries take r4..r9 in a different rotation and a few
 * value loads swap places with the address add (e.g. original `lwz r4,0x530(r3); add r5,r9,r10;
 * stw r4,0xc(r5)`, candidate `lwz r5; add r4; stw r5,0xc(r4)`).
 * No change at all (identical output) from: value-first / address-first / both-in-locals statement forms,
 * a fresh sub pointer variable, numbering pads 0-12. Worse: an inline per-table copy helper (31-35),
 * array-of-parts typing with a stepped pointer (65). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ent { u32 x; u32 y; u8 b; } Ent;
typedef struct Rel { int off; } Rel;
typedef struct Sub { Rel a; u32 p4[2]; u32 fc, f10, f14; Rel b; u32 p1c[2]; u32 f24, f28, f2c; } Sub;
typedef struct Dst {
    u32 p0; u8 f4; u8 p5[3]; u8 f8, f9, fa, fb; char pc[0x18];
    Rel sub;            /* 0x24 */
    char p28[8];
    u32 f30; u8 f34, f35, f36, f37; char p38[0xc];
    u8 f44, f45, f46; u32 f48; u8 f4c, f4d; u32 f50;
} Dst;
typedef struct Set { u32 x[5]; u32 y[5]; u8 b[5]; } Set;
typedef struct Src {
    char p0[0x4c5];
    u8 c5, c6, c7; u32 c8; u8 cc, cd; u32 d0;
    u8 d4, d5, d6, d7, d8; u32 dc; u8 e0, e1, e2, e3;
    u32 e4, e8, ec;
    Set a;              /* 0x4f0 */
    u32 f520, f524, f528;
    Set b;              /* 0x52c */
} Src;
void fn_88915EA8(Src *src, Dst *dst);

static __forceinline Sub *get_sub(Rel *r) { return (Sub *)((char *)r + r->off); }
static __forceinline Ent *get_ent(Rel *r) { return (Ent *)((char *)r + r->off); }

/* Swing_DLL.xex 0x88915EA8 */
void fn_88915EA8(Src *src, Dst *dst)
{
    Sub *sub;
    dst->f44 = src->c5;
    dst->f45 = src->c6;
    dst->f46 = src->c7;
    dst->f48 = src->c8;
    dst->f4c = src->cc;
    dst->f4d = src->cd;
    dst->f50 = src->d0;
    dst->f4 = src->d4;
    dst->f8 = src->d5;
    dst->f9 = src->d6;
    dst->fa = src->d7;
    dst->fb = src->d8;
    dst->f30 = src->dc;
    dst->f34 = src->e0;
    dst->f35 = src->e1;
    dst->f36 = src->e2;
    dst->f37 = src->e3;
    sub = get_sub(&dst->sub);
    sub->fc = src->e4;
    sub->f10 = src->e8;
    sub->f14 = src->ec;
    get_ent(&sub->a)[0].x = src->a.x[0];
    get_ent(&sub->a)[1].x = src->a.x[1];
    get_ent(&sub->a)[2].x = src->a.x[2];
    get_ent(&sub->a)[3].x = src->a.x[3];
    get_ent(&sub->a)[4].x = src->a.x[4];
    get_ent(&sub->a)[0].y = src->a.y[0];
    get_ent(&sub->a)[1].y = src->a.y[1];
    get_ent(&sub->a)[2].y = src->a.y[2];
    get_ent(&sub->a)[3].y = src->a.y[3];
    get_ent(&sub->a)[4].y = src->a.y[4];
    get_ent(&sub->a)[0].b = src->a.b[0];
    get_ent(&sub->a)[1].b = src->a.b[1];
    get_ent(&sub->a)[2].b = src->a.b[2];
    get_ent(&sub->a)[3].b = src->a.b[3];
    get_ent(&sub->a)[4].b = src->a.b[4];
    sub = get_sub(&dst->sub);
    sub->f24 = src->f520;
    sub->f28 = src->f524;
    sub->f2c = src->f528;
    get_ent(&sub->b)[0].x = src->b.x[0];
    get_ent(&sub->b)[1].x = src->b.x[1];
    get_ent(&sub->b)[2].x = src->b.x[2];
    get_ent(&sub->b)[3].x = src->b.x[3];
    get_ent(&sub->b)[4].x = src->b.x[4];
    get_ent(&sub->b)[0].y = src->b.y[0];
    get_ent(&sub->b)[1].y = src->b.y[1];
    get_ent(&sub->b)[2].y = src->b.y[2];
    get_ent(&sub->b)[3].y = src->b.y[3];
    get_ent(&sub->b)[4].y = src->b.y[4];
    get_ent(&sub->b)[0].b = src->b.b[0];
    get_ent(&sub->b)[1].b = src->b.b[1];
    get_ent(&sub->b)[2].b = src->b.b[2];
    get_ent(&sub->b)[3].b = src->b.b[3];
    get_ent(&sub->b)[4].b = src->b.b[4];
}
