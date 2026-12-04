/* Containers: fill [first, last) of 0x84-byte records with *val (std::fill, inline element
 * assignment). Each vector member and the u32 that follows it (+0x0C/+0x18, +0x1C/+0x28, +0x2C/+0x38)
 * is assigned by its own force-inlined pair helper; that is what makes the target hoist the val-side
 * vector addresses (val+0xC, +0x1C, +0x2C, +0x3C, +0x48) and load each trailing u32 as 0xC off them,
 * and keep the element cursor at first+0x28. Flat field-by-field (with or without pair structs) is 26 off.
 * LTCG route, /Oc, no context. */
typedef unsigned int u32; typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo21RcV { u32 w[3]; } Q5sNmo21RcV;
extern void fn_881A84E8(Q5sNmo21RcV *d, Q5sNmo21RcV *s);
extern void ts4_item6vec_assign_881A7FF8(Q5sNmo21RcV *d, Q5sNmo21RcV *s);
extern void ts4_vector_assign_881A7A20(Q5sNmo21RcV *d, Q5sNmo21RcV *s);
extern void fn_881A88D8(Q5sNmo21RcV *d, Q5sNmo21RcV *s);
extern void ts4_vector_u16quad_assign_881A7C88(Q5sNmo21RcV *d, Q5sNmo21RcV *s);
extern void ts4_vector_keyed8_assign_881A7E30(Q5sNmo21RcV *d, Q5sNmo21RcV *s);
typedef struct Q5sNmo21FlPair { Q5sNmo21RcV v; u32 x; } Q5sNmo21FlPair;
typedef struct Q5sNmo21FlRec {
    Q5sNmo21RcV a; Q5sNmo21FlPair items; Q5sNmo21FlPair v1c; Q5sNmo21FlPair v2c;
    Q5sNmo21RcV quads; Q5sNmo21RcV keyed; u8 b54; u8 pad55[3]; u32 w58[7];
    float f74; u8 b78; u8 pad79[3]; u32 x7c; u32 x80;
} Q5sNmo21FlRec;
static __forceinline void q5s_nmo21_fl_items(Q5sNmo21FlPair *d, Q5sNmo21FlPair *s)
{ ts4_item6vec_assign_881A7FF8(&d->v, &s->v); d->x = s->x; }
static __forceinline void q5s_nmo21_fl_v1c(Q5sNmo21FlPair *d, Q5sNmo21FlPair *s)
{ ts4_vector_assign_881A7A20(&d->v, &s->v); d->x = s->x; }
static __forceinline void q5s_nmo21_fl_v2c(Q5sNmo21FlPair *d, Q5sNmo21FlPair *s)
{ fn_881A88D8(&d->v, &s->v); d->x = s->x; }
void ts4_rec84_fill_881A99D0(Q5sNmo21FlRec *first, Q5sNmo21FlRec *last, Q5sNmo21FlRec *val)
{
    for (; first != last; ++first) {
        Q5sNmo21FlRec *d = first;
        fn_881A84E8(&d->a, &val->a);
        q5s_nmo21_fl_items(&d->items, &val->items);
        q5s_nmo21_fl_v1c(&d->v1c, &val->v1c);
        q5s_nmo21_fl_v2c(&d->v2c, &val->v2c);
        ts4_vector_u16quad_assign_881A7C88(&d->quads, &val->quads);
        ts4_vector_keyed8_assign_881A7E30(&d->keyed, &val->keyed);
        d->b54 = val->b54;
        d->w58[0] = val->w58[0]; d->w58[1] = val->w58[1]; d->w58[2] = val->w58[2];
        d->w58[3] = val->w58[3]; d->w58[4] = val->w58[4]; d->w58[5] = val->w58[5];
        d->w58[6] = val->w58[6];
        d->f74 = val->f74;
        d->b78 = val->b78;
        d->x7c = val->x7c;
        d->x80 = val->x80;
    }
}
