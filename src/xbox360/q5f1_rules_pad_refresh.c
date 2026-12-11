/* Match rules: refresh the last pad of the pad manager (Swing_DLL.xex 0x8886CBA8, 0xcc bytes).
 * Runs the 0x0355373d sequence, empties the 8-byte pair vector at +0x2c (inlined erase(begin, end): the copy
 * loop over [end, end) stays in the code), reloads the resource of pad n-1, zeroes the +4 word of the record
 * returned by slot 0x4c of the current entry's resource owner (entry +0x4c), then pushes the pad label and
 * pokes the manager for the same pad.
 * Match (F1 2026-12-10, LTCG /Oc --auto-context): first try. */
typedef struct Q5f1Pair { int a, b; } Q5f1Pair;
typedef struct Q5f1PairVec { Q5f1Pair *begin; Q5f1Pair *end; } Q5f1PairVec;
typedef struct Q5f1ResOwner Q5f1ResOwner;
typedef struct Q5f1Res { int f0; int f4; } Q5f1Res;
typedef struct Q5f1ResOwnerVt { char pad[0x4c]; Q5f1Res *(*get)(Q5f1ResOwner *o, int i); } Q5f1ResOwnerVt;
struct Q5f1ResOwner { Q5f1ResOwnerVt *vt; };
typedef struct Q5f1PadEnt { char pad[0x4c]; Q5f1ResOwner *current; } Q5f1PadEnt;
typedef struct Q5f1PadMgr { char pad[0x1c]; int n; Q5f1PadEnt **first; Q5f1PadEnt **last; int pad28; Q5f1PairVec pairs; } Q5f1PadMgr;

void ts4_loop_call_seq_u32_off30_8886B150(Q5f1PadMgr *m, unsigned int key, int flag);
void ts4_rules_pad_resource_reload_8886BA48(Q5f1PadMgr *m, int pad);
Q5f1PadEnt *ts4_find_by_index_888650D0(Q5f1PadMgr *m);
void ts4_rules_pad_label_push_8886B970(Q5f1PadMgr *m, int pad);
void ts4_mgr_poke_by_id_88867D00(Q5f1PadMgr *m, int id);

static __inline Q5f1Pair *q5f1_pair_copy(Q5f1Pair *first, Q5f1Pair *last, Q5f1Pair *dest)
{
    int n;
    for (n = (int)(last - first); n > 0; --n) {
        dest->a = first->a;
        dest->b = first->b;
        ++dest;
        ++first;
    }
    return dest;
}
static __inline void q5f1_pairs_clear(Q5f1PairVec *v) { v->end = q5f1_pair_copy(v->end, v->end, v->begin); }

void ts4_rules_pad_mgr_refresh_last_8886CBA8(Q5f1PadMgr *self)
{
    Q5f1ResOwner *o;
    ts4_loop_call_seq_u32_off30_8886B150(self, 0x0355373d, 1);
    q5f1_pairs_clear(&self->pairs);
    ts4_rules_pad_resource_reload_8886BA48(self, self->n - 1);
    o = ts4_find_by_index_888650D0(self)->current;
    o->vt->get(o, 0)->f4 = 0;
    ts4_rules_pad_label_push_8886B970(self, self->n - 1);
    ts4_mgr_poke_by_id_88867D00(self, self->n - 1);
}
