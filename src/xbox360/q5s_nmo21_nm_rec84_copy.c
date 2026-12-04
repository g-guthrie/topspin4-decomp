/* Containers: copy [first, last) of 0x84-byte records onto dest (std::copy with the inline element
 * assignment), returning the new dest end. The element assignment is split into two force-inlined
 * sub-record helpers (0x00-0x18 and 0x18-0x84); that split is what makes the loop keep `dest` plus the
 * two +0x28 cursors the target uses (a split at 0x28 moves both cursors to +0x38). LTCG route, /Oc,
 * no context. */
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
typedef struct Q5sNmo21RcP1 { Q5sNmo21RcV a; Q5sNmo21RcV items; } Q5sNmo21RcP1;
typedef struct Q5sNmo21RcP2 {
    u32 x18; Q5sNmo21RcV v1c; u32 x28; Q5sNmo21RcV v2c; u32 x38; Q5sNmo21RcV quads; Q5sNmo21RcV keyed; u8 b54; u8 pad55[3]; u32 w58[7];
    float f74; u8 b78; u8 pad79[3]; u32 x7c; u32 x80;
} Q5sNmo21RcP2;
typedef struct Q5sNmo21RcRec { Q5sNmo21RcP1 p1; Q5sNmo21RcP2 p2; } Q5sNmo21RcRec;
static __forceinline void q5s_nmo21_rc_p1(Q5sNmo21RcP1 *d, Q5sNmo21RcP1 *s)
{
    fn_881A84E8(&d->a, &s->a);
    ts4_item6vec_assign_881A7FF8(&d->items, &s->items);
}
static __forceinline void q5s_nmo21_rc_p2(Q5sNmo21RcP2 *d, Q5sNmo21RcP2 *s)
{
    d->x18 = s->x18;
    ts4_vector_assign_881A7A20(&d->v1c, &s->v1c);
    d->x28 = s->x28;
    fn_881A88D8(&d->v2c, &s->v2c);
    d->x38 = s->x38;
    ts4_vector_u16quad_assign_881A7C88(&d->quads, &s->quads);
    ts4_vector_keyed8_assign_881A7E30(&d->keyed, &s->keyed);
    d->b54 = s->b54;
    d->w58[0] = s->w58[0]; d->w58[1] = s->w58[1]; d->w58[2] = s->w58[2];
    d->w58[3] = s->w58[3]; d->w58[4] = s->w58[4]; d->w58[5] = s->w58[5];
    d->w58[6] = s->w58[6];
    d->f74 = s->f74;
    d->b78 = s->b78;
    d->x7c = s->x7c;
    d->x80 = s->x80;
}
/* 0x881A9AE0 */
Q5sNmo21RcRec *ts4_rec84_copy_881A9AE0(Q5sNmo21RcRec *first, Q5sNmo21RcRec *last, Q5sNmo21RcRec *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first) {
        q5s_nmo21_rc_p1(&dest->p1, &first->p1);
        q5s_nmo21_rc_p2(&dest->p2, &first->p2);
    }
    return dest;
}
