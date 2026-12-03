/*
 * 0x887BA228: destructor of the 0x40-byte record held in the vectors of 0x887C44E8: erases the
 * 0x38-byte item vector at +8, destroys the 12-byte vector at +0x30 and frees it, drops the counted
 * reference at +0x2c, frees the owned blocks at +0x20 and +0x14, then destroys and frees the item
 * vector. fn_ name kept: cx27_core_c.c, fam6_w_000.c and q5s_nmo29_nm_vec40_owner_dtor.c call
 * fn_887BA228.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_vec40_record_dtor.c
 *          fn_887BA228=0x887BA228 --flags /Oc   -> MATCH (ltcg)
 * Shape: the erase call takes its range through the vector pointer local (`erase(v, v->begin,
 * v->end)`); reading the range through the record swaps the two loads and the r29/r30 pair (9 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CkE38 { u8 body[0x38]; } Q5sNmo29CkE38;
typedef struct Q5sNmo29CkV38 { Q5sNmo29CkE38 *begin; Q5sNmo29CkE38 *end; u32 cap; } Q5sNmo29CkV38;
typedef struct Q5sNmo29CkV12 { void *begin; void *end; u32 cap; } Q5sNmo29CkV12;
typedef struct Q5sNmo29CkRec {
    u32 f00, f04;
    Q5sNmo29CkV38 items;    /* 0x08 */
    void *f14;              /* 0x14 */
    u32 f18, f1c;
    void *f20;              /* 0x20 */
    u32 f24, f28;
    void *ref;              /* 0x2c */
    Q5sNmo29CkV12 v30;      /* 0x30 */
    u32 f3c;
} Q5sNmo29CkRec;
extern void ts4_vec38_erase_882140F0(Q5sNmo29CkV38 *v, Q5sNmo29CkE38 *first, Q5sNmo29CkE38 *last);
extern void ts4_vec12_move_tail_88161620(Q5sNmo29CkV12 *v);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *p);
extern void ts4_call_seq_fn_881B19A0_881C6008(void *p);
extern void ts4_destroy_owned_object(void *p);

void fn_887BA228(Q5sNmo29CkRec *r)
{
    Q5sNmo29CkV38 *v = &r->items;
    Q5sNmo29CkE38 *p, *e;
    ts4_vec38_erase_882140F0(v, v->begin, v->end);
    ts4_vec12_move_tail_88161620(&r->v30);
    if (r->v30.begin != 0)
        ts4_destroy_owned_object(r->v30.begin);
    if (r->ref != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(r->ref);
        r->ref = 0;
    }
    ts4_destroy_owned_object(r->f20);
    ts4_destroy_owned_object(r->f14);
    e = v->end;
    for (p = v->begin; p != e; p++)
        ts4_call_seq_fn_881B19A0_881C6008(p);
    if (v->begin != 0)
        ts4_destroy_owned_object(v->begin);
}
