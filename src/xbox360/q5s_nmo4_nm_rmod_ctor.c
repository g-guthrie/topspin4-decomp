/* Swing_DLL.xex 0x88912018: constructor of an input r-mod object.
 * Runs the base constructor fn_88636DC8, sets the vtable lbl_880D75C4, clears the three words at +0x2c, sets the id
 * slot at +0x38 to {0, 0xFFFFF (no id), 0} and clears the pair at +0x50.
 * LTCG route, /Oc, context flags(/Ob1):me_ts4_ctor_register_current_88636DC8.c (the base ctor) + pool primer. The 0xFFFFF id is stored through a pointer to the field (`int *pi = &s->id; *pi = ...`):
 * the plain store lets the scheduler put the ori of 0xFFFFF before the vtable store (2 off). */
typedef unsigned int u32;
typedef struct Q5sRmod_IdSlot { int a; int id; int b; } Q5sRmod_IdSlot;
typedef struct Q5sRmod_Tri { u32 a, b, c; } Q5sRmod_Tri;
typedef struct Q5sRmod_Pair { u32 a, b; } Q5sRmod_Pair;
typedef struct Q5sRmod {
    const void **vt;
    char pad04[0x28];
    Q5sRmod_Tri t;      /* +0x2c */
    Q5sRmod_IdSlot s0;  /* +0x38 */
    char pad44[0xc];
    Q5sRmod_Pair p;     /* +0x50 */
} Q5sRmod;

extern const void *lbl_880D75C4[];
void *fn_88636DC8(void *self);

static __inline void q5s_rmod_tri_init(Q5sRmod_Tri *s) { s->a = 0; s->b = 0; s->c = 0; }
static __inline void q5s_rmod_id_init(Q5sRmod_IdSlot *s)
{
    int *pi;
    s->a = 0;
    s->b = 0;
    pi = &s->id;
    *pi = 0xFFFFF;
}
static __inline void q5s_rmod_pair_init(Q5sRmod_Pair *s) { s->a = 0; s->b = 0; }

/* 0x88912018 */
Q5sRmod *ts4_input_rmod_ctor_88912018(Q5sRmod *m)
{
    fn_88636DC8(m);
    m->vt = lbl_880D75C4;
    q5s_rmod_tri_init(&m->t);
    q5s_rmod_id_init(&m->s0);
    q5s_rmod_pair_init(&m->p);
    return m;
}
