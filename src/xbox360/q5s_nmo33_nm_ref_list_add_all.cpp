/* q5s nmo33 0x887E37A8 (0xe4): for every key in the vector at +0x18..+0x1c, add it to the node list of
 * the global lbl_88D45A20 (the inlined body of ts4_ref_list_add_887E2B18, q5s_nmo32_nm_ref_list_add.cpp):
 * when fn_887E2A70 accepts it, a 0x14-byte node from the engine heap is constructed, marked live with
 * the key and pushed.
 * LTCG route, /Oc, no context.
 * Codegen: compared with the out-of-line 887E2B18, the loop copy needs `if (p) m = new ...; else m = 0;`
 * (non-null path first) and `m->live = 1;` before the pushed copy `n = m`. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5s_nmo33_ra_size;
#else
typedef __SIZE_TYPE__ q5s_nmo33_ra_size;
#define __forceinline inline
#endif

struct Q5sNmo33Ra_Ref {
    u32 node; u32 off; u32 extra;
    Q5sNmo33Ra_Ref() { node = 0; extra = 0; off = 0xfffff; }
    Q5sNmo33Ra_Ref *Reset() { node = 0; extra = 0; off = 0xfffff; return this; }
};
struct Q5sNmo33Ra_Node {
    u8 b0, b1, b2, live; Q5sNmo33Ra_Ref ref; void *key;
    Q5sNmo33Ra_Node() { b0 = 0; b1 = 0; b2 = 0; ref.Reset(); key = 0; live = 0; }
};
inline void *operator new(q5s_nmo33_ra_size, void *p, int) { return p; }
struct Q5sNmo33Ra_Obj { char pad[8]; char vec[0xc]; };
struct Q5sNmo33Ra_Self { char pad[0x18]; void **b; void **e; };

extern "C" Q5sNmo33Ra_Obj *lbl_88D45A20;
extern "C" void *lbl_88D45B38;
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);
extern "C" u8 fn_887E2A70(Q5sNmo33Ra_Obj *self, void *key);
extern "C" void ts4_u32_vec_push_back_881898E8(void *vec, void *val);

static __forceinline void q5s_nmo33_ra_add(Q5sNmo33Ra_Obj *self, void *key)
{
    if (fn_887E2A70(self, key)) {
        Q5sNmo33Ra_Node *m;
        Q5sNmo33Ra_Node *n;
        void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x14, 4, 0, 2);
        if (p) m = new (p, 0) Q5sNmo33Ra_Node; else m = 0;
        m->live = 1;
        n = m;
        { void **pk = &m->key; *pk = key; }
        ts4_u32_vec_push_back_881898E8(self->vec, &n);
    }
}

extern "C" void ts4_ref_list_add_all_887E37A8(Q5sNmo33Ra_Self *self)
{
    for (void **it = self->b; it != self->e; ++it)
        q5s_nmo33_ra_add(lbl_88D45A20, *it);
}
