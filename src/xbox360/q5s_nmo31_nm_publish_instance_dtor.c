/* nmo31: destructor of the published instance (0x88D45A14, ctor 0x887DA1E8): vtable store, global clear, sub-object dtor at +0x58, owned pointer at +0x48, then the four records at +4 in reverse. LTCG route, no context. */
typedef struct Q5sNmo31Pi_Rec { int h; void *obj; int v[2]; } Q5sNmo31Pi_Rec;
typedef struct Q5sNmo31Pi_Self { void *vt; Q5sNmo31Pi_Rec r[4]; int c44; void *f48; int x4c[3]; int sub58[4]; } Q5sNmo31Pi_Self;
extern char lbl_880E7060[];
extern Q5sNmo31Pi_Self *lbl_88D45A14;
extern void fn_887D9B08(void *p);
extern void ts4_destroy_owned_object(void *obj);

static __inline void q5s_nmo31_pi_rec_dtor(Q5sNmo31Pi_Rec *r)
{
    if (r->obj)
        ts4_destroy_owned_object(r->obj);
}

void ts4_dtor_publish_instance_887DA160(Q5sNmo31Pi_Self *s)
{
    Q5sNmo31Pi_Rec *p;
    int i;
    s->vt = lbl_880E7060;
    lbl_88D45A14 = 0;
    fn_887D9B08(s->sub58);
    if (s->f48)
        ts4_destroy_owned_object(s->f48);
    p = &s->r[4];
    for (i = 3; i >= 0; i--) {
        --p;
        q5s_nmo31_pi_rec_dtor(p);
    }
}
