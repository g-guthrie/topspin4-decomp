/* Swing_DLL.xex 0x88805138 (0x78, LTCG /Oc): constructor of an object with vtable lbl_880E3818: +4 = 0, then four
 * 0x20-byte slots at +8/+0x28/+0x48/+0x68, each a {u32, u32} head (both zeroed) and three {u32, u32} pairs whose
 * first words are zeroed (third, first, second). Lever: the slot init calls two inline helpers on member addresses
 * (`head_init(&s->h); tri_init(&s->t);`); that two-level shape is what leaves the target's four dead
 * `addi rX,r3,slot` instructions (a flat run of stores, a loop or one-level helpers leave none). */
typedef unsigned int u32;
extern const void *lbl_880E3818;
typedef struct Q5sNmo35Head { u32 a, b; } Q5sNmo35Head;
typedef struct Q5sNmo35Pair { u32 v, w; } Q5sNmo35Pair;
typedef struct Q5sNmo35Tri { Q5sNmo35Pair a, b, c; } Q5sNmo35Tri;
typedef struct Q5sNmo35Sub { Q5sNmo35Head h; Q5sNmo35Tri t; } Q5sNmo35Sub;
typedef struct Q5sNmo35Quad { const void *vt; u32 f4; Q5sNmo35Sub s[4]; } Q5sNmo35Quad;
static __inline void q5s_nmo35_head_init(Q5sNmo35Head *h)
{
    h->a = 0;
    h->b = 0;
}
static __inline void q5s_nmo35_tri_init(Q5sNmo35Tri *t)
{
    t->c.v = 0;
    t->a.v = 0;
    t->b.v = 0;
}
static __inline void q5s_nmo35_sub_init(Q5sNmo35Sub *s)
{
    q5s_nmo35_head_init(&s->h);
    q5s_nmo35_tri_init(&s->t);
}
void ts4_quad_slots_ctor_88805138(Q5sNmo35Quad *q)
{
    q->f4 = 0;
    q->vt = &lbl_880E3818;
    q5s_nmo35_sub_init(&q->s[0]);
    q5s_nmo35_sub_init(&q->s[1]);
    q5s_nmo35_sub_init(&q->s[2]);
    q5s_nmo35_sub_init(&q->s[3]);
}
