/* Swing_DLL.xex 0x88272ED0: constructor of the four-slot block that ts4_slot_quad_init_88273318 clears
 * (q5s_math_slot_init.c has the slot layout). Each 0x2C slot is built by: clear the middle groups (three floats
 * at +0x08, {float, u8, u8} at +0x14, two floats at +0x1C), clear the {float, u8} head, clear the middle groups
 * again, clear the {u8, float} tail; then the whole block is cleared once more by the out-of-line init and the
 * block pointer is returned.
 *
 * Codegen notes (LTCG, /Oc):
 * - Both middle passes go through pointer helpers per group; the address temps CSE across the two passes and stay
 *   as the dead `addi rX,slot,8/0x14/0x1C`. One direct pass removes all twelve.
 * - The out-of-line init must be an `inline` (COMDAT) function the compiler chose not to inline. With an ordinary
 *   external definition in the link the caller knows r3 survives the call and becomes a frameless tail call
 *   (`b`); with no body at all the last slot's dead addis sink below the stores (14 off). The COMDAT body gives
 *   the callee's register use without the tail call: `mr r31,r3 ... bl ... mr r3,r31`. The same body is the
 *   matched 0x88273318 (it byte-matches here too), so this file must not be linked with q5s_math_slot_init.c. */
static const float q5f2d_zero = 0.0f;
typedef struct Q5f2dVf { float v; unsigned char on; } Q5f2dVf;
typedef struct Q5f2dVff { float v; unsigned char on, b; } Q5f2dVff;
typedef struct Q5f2dFv { unsigned char on; float v; } Q5f2dFv;
typedef struct Q5f2dV3 { float c, d, e; } Q5f2dV3;
typedef struct Q5f2dV2 { float i, j; } Q5f2dV2;
typedef struct Q5f2dSlot { Q5f2dVf p; Q5f2dV3 a; Q5f2dVff q; Q5f2dV2 t; Q5f2dFv w; } Q5f2dSlot; /* 0x2C */
typedef struct Q5f2dQuad { Q5f2dSlot s[4]; } Q5f2dQuad;
extern "C" {

static __inline void q5f2d_init_vf(Q5f2dVf *x) { x->v = q5f2d_zero; x->on = 0; }
static __inline void q5f2d_init_vff(Q5f2dVff *y) { y->v = q5f2d_zero; y->on = 0; y->b = 0; }
static __inline void q5f2d_init_fv(Q5f2dFv *w) { w->on = 0; w->v = q5f2d_zero; }
static __inline void q5f2d_init_slot(Q5f2dSlot *s)
{
    q5f2d_init_vf(&s->p);
    s->a.c = q5f2d_zero; s->a.d = q5f2d_zero; s->a.e = q5f2d_zero;
    q5f2d_init_vff(&s->q);
    s->t.i = q5f2d_zero; s->t.j = q5f2d_zero;
    q5f2d_init_fv(&s->w);
}
/* 0x88273318 (matched in q5s_math_slot_init.c): COMDAT copy, see the header note. */
inline void ts4_slot_quad_init_88273318(Q5f2dQuad *q)
{
    q5f2d_init_slot(&q->s[0]);
    q5f2d_init_slot(&q->s[1]);
    q5f2d_init_slot(&q->s[2]);
    q5f2d_init_slot(&q->s[3]);
}

static __inline void q5f2d_ctor_v3(Q5f2dV3 *a) { a->c = q5f2d_zero; a->d = q5f2d_zero; a->e = q5f2d_zero; }
static __inline void q5f2d_ctor_vff(Q5f2dVff *y) { y->on = 0; y->v = q5f2d_zero; y->b = 0; }
static __inline void q5f2d_ctor_v2(Q5f2dV2 *t) { t->i = q5f2d_zero; t->j = q5f2d_zero; }
static __inline void q5f2d_ctor_mid(Q5f2dSlot *s) { q5f2d_ctor_v3(&s->a); q5f2d_ctor_vff(&s->q); q5f2d_ctor_v2(&s->t); }
static __inline void q5f2d_ctor_slot(Q5f2dSlot *s)
{
    q5f2d_ctor_mid(s);
    s->p.on = 0;
    s->p.v = q5f2d_zero;
    q5f2d_ctor_mid(s);
    s->w.on = 0;
    s->w.v = q5f2d_zero;
}

Q5f2dQuad *ts4_slot_quad_ctor_88272ED0(Q5f2dQuad *q)
{
    q5f2d_ctor_slot(&q->s[0]);
    q5f2d_ctor_slot(&q->s[1]);
    q5f2d_ctor_slot(&q->s[2]);
    q5f2d_ctor_slot(&q->s[3]);
    ts4_slot_quad_init_88273318(q);
    return q;
}
}
