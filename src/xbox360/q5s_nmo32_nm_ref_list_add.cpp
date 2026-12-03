/* nmo32: 0x887E2B18 adds a key to the object's node list (vector at +8) when fn_887E2A70 says
 * it is not already present with the same version: a 0x14-byte node is taken from the engine
 * heap (lbl_88D45B38, mode 2), constructed (three flag bytes cleared, xdata ref reset to
 * {0, 0xfffff, 0}, key and live byte cleared), then marked live with the key and pushed.
 * Levers: the node and ref constructors as C++ (the inline Reset() returning `this` leaves the
 * dead `addi r10,r3,4`), `if (!p) m = 0; else m = new ...` (zero register shared with the
 * constructor stores), a separate pushed copy `n`, and lever N on the key store.
 * LTCG route, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5s_nmo32_rl_size;
#else
typedef __SIZE_TYPE__ q5s_nmo32_rl_size;
#endif

struct Q5sNmo32Rl_Ref {
    u32 node; u32 off; u32 extra;
    Q5sNmo32Rl_Ref() { node = 0; extra = 0; off = 0xfffff; }
    Q5sNmo32Rl_Ref *Reset() { node = 0; extra = 0; off = 0xfffff; return this; }
};
struct Q5sNmo32Rl_Node {
    u8 b0, b1, b2, live; Q5sNmo32Rl_Ref ref; void *key;
    Q5sNmo32Rl_Node() { b0 = 0; b1 = 0; b2 = 0; ref.Reset(); key = 0; live = 0; }
};
inline void *operator new(q5s_nmo32_rl_size, void *p, int) { return p; }
struct Q5sNmo32Rl_Obj { char pad[8]; char vec[0xc]; };

extern "C" void *lbl_88D45B38;
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);
extern "C" u8 fn_887E2A70(Q5sNmo32Rl_Obj *self, void *key);
extern "C" void ts4_u32_vec_push_back_881898E8(void *vec, void *val);

extern "C" void ts4_ref_list_add_887E2B18(Q5sNmo32Rl_Obj *self, void *key)
{
    if (fn_887E2A70(self, key)) {
        Q5sNmo32Rl_Node *m;
        Q5sNmo32Rl_Node *n;
        void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x14, 4, 0, 2);
        if (!p) m = 0; else m = new (p, 0) Q5sNmo32Rl_Node;
        n = m;
        m->live = 1;
        { void **pk = &m->key; *pk = key; }
        ts4_u32_vec_push_back_881898E8(self->vec, &n);
    }
}
