/*
 * 0x887C44E8: destructor body of an object holding a vector of 0x40-byte records at +0xb8: sets the
 * vtable lbl_880EF8A8, clears the vector (ts4_vec40_clear_88213C08), runs each remaining record's
 * destructor (fn_887BA228), frees the storage, then runs the base destructor fn_881FDAC8 and returns
 * its result. fn_ name kept: fc_dtor_then_conditional_delete.c calls fn_887C44E8.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_vec40_owner_dtor.c
 *          fn_887C44E8=0x887C44E8 --flags /Oc   -> MATCH (ltcg)
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CvElem { u8 body[0x40]; } Q5sNmo29CvElem;
typedef struct Q5sNmo29CvVec { Q5sNmo29CvElem *begin; Q5sNmo29CvElem *end; } Q5sNmo29CvVec;
typedef struct Q5sNmo29CvSelf { const void *vt; u8 pad[0xb8 - 4]; Q5sNmo29CvVec items; } Q5sNmo29CvSelf;
extern const void *lbl_880EF8A8[];
extern void ts4_vec40_clear_88213C08(Q5sNmo29CvVec *v);
extern void fn_887BA228(void *p);
extern void ts4_destroy_owned_object(void *p);
extern void *fn_881FDAC8(void *);

void *fn_887C44E8(Q5sNmo29CvSelf *self)
{
    Q5sNmo29CvVec *v = &self->items;
    Q5sNmo29CvElem *e, *p;
    self->vt = lbl_880EF8A8;
    ts4_vec40_clear_88213C08(v);
    e = v->end;
    for (p = v->begin; p != e; p++)
        fn_887BA228(p);
    if (v->begin != 0)
        ts4_destroy_owned_object(v->begin);
    return fn_881FDAC8(self);
}
