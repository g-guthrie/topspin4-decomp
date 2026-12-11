/* near miss 0x887E2A70: 1 off (cmplw r10,r9 vs target r9,r10 on ver compare). --flags /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoRm_Rec { char pad[4]; u32 ver; u32 id; } NmoRm_Rec;
typedef struct NmoRm_Node { char pad[0x10]; NmoRm_Rec *rec; } NmoRm_Node;
typedef struct NmoRm_Vec { NmoRm_Node **first; NmoRm_Node **last; } NmoRm_Vec;
typedef struct NmoRm_Obj { char pad[8]; NmoRm_Vec nodes; } NmoRm_Obj;
extern void ts4_if_call_seq_u32_off4_887E1B80(NmoRm_Obj *self, NmoRm_Rec *rec);
extern void ts4_tsu_cleanup_end(void *p);
extern void ts4_vec_erase_one_881AAE10(void *v, void *it);
u8 fn_887E2A70(NmoRm_Obj *self, NmoRm_Rec *key)
{
    NmoRm_Vec *v = &self->nodes;
    NmoRm_Node **it;
    NmoRm_Node **end = v->last;
    for (it = v->first; it != end; it++) {
        NmoRm_Rec *r = (*it)->rec;
        if (r->id == key->id) {
            if (key->ver != r->ver) {
            ts4_if_call_seq_u32_off4_887E1B80(self, r);
            if (*it)
                ts4_tsu_cleanup_end(*it);
            ts4_vec_erase_one_881AAE10(v, it);
            break; }
            return 0;
        }
    }
    return 1;
}
