/* nmo31: 0x887C8050 is the constructor of the singleton held in lbl_88D45A4C. It runs the base ctor fn_887C7C90, sets the vtable and the +0x130 name, builds two owner links (vtable lbl_880EA6B4) and an Id12 {0, 0xFFFFF, 0}, binds both links to this (the first one enabled), clears the state fields and publishes this. The sub-object inits are inline helpers taking the member address: the target keeps the dead owner and flag stores, which direct field stores lose (39 off). The name stays fn_887C8050 because fk_003.c and fk_003_1.c call it by that name. LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo31GcLink { const void *vt; void *owner; u8 on; u8 pad[3]; } Q5sNmo31GcLink;
typedef struct Q5sNmo31GcId { u32 a, b, c; } Q5sNmo31GcId;
typedef struct Q5sNmo31Gc {
    const void *vt;                 /* 0x000 */
    char p0[0x70 - 4];
    u8 b70, b71;                    /* 0x070 */
    char p1[0x108 - 0x72];
    u32 f108, f10c, f110, f114;     /* 0x108 */
    char p2[0x130 - 0x118];
    const void *f130;               /* 0x130 */
    char p3[0x154 - 0x134];
    Q5sNmo31GcLink l1;              /* 0x154 */
    Q5sNmo31GcLink l2;              /* 0x160 */
    u8 b16c, b16d; u8 pad[2];       /* 0x16c */
    Q5sNmo31GcId id;                /* 0x170 */
} Q5sNmo31Gc;
extern void fn_887C7C90(Q5sNmo31Gc *s);
extern const char lbl_880EA678[], lbl_880D1F0C[], lbl_880EA6B4[];
extern Q5sNmo31Gc *lbl_88D45A4C;

static void q5s_nmo31_gc_link_init(Q5sNmo31GcLink *l) { l->vt = lbl_880EA6B4; l->owner = 0; l->on = 0; }
static void q5s_nmo31_gc_id_init(Q5sNmo31GcId *d) { d->a = 0; d->c = 0; d->b = 0xFFFFF; }

Q5sNmo31Gc *fn_887C8050(Q5sNmo31Gc *s)
{
    fn_887C7C90(s);
    s->vt = lbl_880EA678;
    s->f130 = lbl_880D1F0C;
    q5s_nmo31_gc_link_init(&s->l1);
    q5s_nmo31_gc_link_init(&s->l2);
    s->b16d = 0;
    q5s_nmo31_gc_id_init(&s->id);
    s->l1.owner = s;
    s->l1.on = 1;
    s->l2.owner = s;
    s->l2.on = 0;
    s->f114 = 0;
    s->b16c = 0;
    s->f10c = 0;
    s->f108 = 0;
    s->b70 = 1;
    s->b71 = 0;
    lbl_88D45A4C = s;
    return s;
}
