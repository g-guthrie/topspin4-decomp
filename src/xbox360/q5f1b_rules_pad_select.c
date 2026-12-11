/* Match rules: select pad n of the pad manager (Swing_DLL.xex 0x8886BB78, 0x13c bytes).
 * Resets the manager, stores the pad count (+0x1c), reloads the resource of pad n-1 and, when the current
 * entry has a resource owner (+0x4c), copies the 8-byte pairs of the owner's record 0 (a self-relative array)
 * into the pair vector at +0x2c, reserved to the size given by the 0xece067e5 record of the global table,
 * then pokes the manager for the same pad.
 * Match (F1 2026-12-10, LTCG /Oc --auto-context): the null-handle lookup is an inline helper returning the
 * count (returning the record leaves a `mr r5,r3`), and the pair is copied field by field into the local. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F1B_INL static __forceinline
#else
#define Q5F1B_INL static inline
#endif
typedef struct Q5f1bPair { int a, b; } Q5f1bPair;
typedef struct Q5f1bPairVec { Q5f1bPair *begin; Q5f1bPair *end; Q5f1bPair *cap; } Q5f1bPairVec;
typedef struct Q5f1bRes { int offset; int count; } Q5f1bRes;
typedef struct Q5f1bResOwner Q5f1bResOwner;
typedef struct Q5f1bResOwnerVt { char pad[0x4c]; Q5f1bRes *(*get)(Q5f1bResOwner *o, int i); } Q5f1bResOwnerVt;
struct Q5f1bResOwner { Q5f1bResOwnerVt *vt; };
typedef struct Q5f1bPadEnt { char pad[0x4c]; Q5f1bResOwner *current; } Q5f1bPadEnt;
typedef struct Q5f1bPadMgr { char pad[0x1c]; int n; Q5f1bPadEnt **first; Q5f1bPadEnt **last; int pad28; Q5f1bPairVec pairs; } Q5f1bPadMgr;
typedef struct Q5f1bHandle12 { u32 a, b, c; } Q5f1bHandle12;
typedef struct Q5f1bHashRec { int f0; u32 count; } Q5f1bHashRec;

void ts4_own2_reset_88865708(Q5f1bPadMgr *m);
void ts4_rules_pad_resource_reload_8886BA48(Q5f1bPadMgr *m, int pad);
Q5f1bPadEnt *ts4_find_by_index_888650D0(Q5f1bPadMgr *m);
void ts4_mgr_poke_by_id_88867D00(Q5f1bPadMgr *m, int id);
extern void *lbl_88D458F0;
extern Q5f1bHashRec *ts4_hash_find_881AB900(void *table, u32 hash, Q5f1bHandle12 h);
void fn_882642E0(Q5f1bPairVec *v, u32 n);
void ts4_vector_grow_append_881784B0(Q5f1bPairVec *v, Q5f1bPair *at, Q5f1bPair *value);

Q5F1B_INL u32 q5f1b_pair_table_count(void)
{
    Q5f1bHandle12 h;
    h.a = 0;
    h.b = 0xfffff;
    h.c = 0;
    return ts4_hash_find_881AB900(lbl_88D458F0, 0xece067e5, h)->count;
}
Q5F1B_INL Q5f1bPair *q5f1b_res_end(Q5f1bRes *res)
{
    Q5f1bPair *r = 0;
    if (res->offset != -1)
        r = (Q5f1bPair *)((char *)res + (res->count * 8 + res->offset));
    return r;
}
Q5F1B_INL Q5f1bPair *q5f1b_res_begin(Q5f1bRes *res)
{
    Q5f1bPair *r = 0;
    if (res->offset != -1)
        r = (Q5f1bPair *)((char *)res + res->offset);
    return r;
}

void ts4_rules_pad_mgr_select_8886BB78(Q5f1bPadMgr *self, int n)
{
    Q5f1bResOwner *o;
    ts4_own2_reset_88865708(self);
    self->n = n;
    ts4_rules_pad_resource_reload_8886BA48(self, n - 1);
    o = ts4_find_by_index_888650D0(self)->current;
    if (o != 0) {
        Q5f1bRes *res = o->vt->get(o, 0);
        Q5f1bPairVec *v;
        Q5f1bPair *end;
        Q5f1bPair *it;
        u32 count = q5f1b_pair_table_count();
        v = &self->pairs;
        fn_882642E0(v, count);
        end = q5f1b_res_end(res);
        for (it = q5f1b_res_begin(res); it != end; it++) {
            Q5f1bPair p;
            p.a = it->a;
            p.b = it->b;
            if (v->end != v->cap) {
                if (v->end != 0)
                    *v->end = p;
                v->end++;
            } else {
                ts4_vector_grow_append_881784B0(v, v->end, &p);
            }
        }
        ts4_mgr_poke_by_id_88867D00(self, n - 1);
    }
}
