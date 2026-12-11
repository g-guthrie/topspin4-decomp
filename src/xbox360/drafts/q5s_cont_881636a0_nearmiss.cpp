/* nearmiss: 34 off (LTCG /Oc); the shape is right (recursive right, loop left, value dtor = vector then heap
 * buffer in select form, node freed in branch form). The target jump-threads the no-heap path after freeing the buffer
 * straight into the node's fn_885651F8 call without re-reading lbl_88D45B38, which needs LTCG to see that
 * fn_885651F8 (CRT free, 0x5C) does not write the global. Blocker: fn_885651F8 has no source body (CRT,
 * listed as a missing callee by --auto-context); odds improve once a CRT free body exists as context. */
struct Ts4HeapRoot { char pad_00[0x24]; void *fallback; };
extern "C" Ts4HeapRoot *lbl_88D45B38;
extern "C" void *ts4_find_range_owner_8860D360(Ts4HeapRoot *heap, void *p);
extern "C" void ts4_node_visit_8860DBC8(void *owner, void *p);
extern "C" void fn_885651F8(void *p);
extern "C" void ts4_loop_call_seq_u32_off0_88150378(void *first, void *last);
extern "C" void ts4_destroy_owned_object(void *p);

static inline void heap_free(void *p)
{
    Ts4HeapRoot *h = lbl_88D45B38;
    if (h) {
        void *r = ts4_find_range_owner_8860D360(h, p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(h->fallback, p);
    } else {
        fn_885651F8(p);
    }
}

static inline void heap_release(void *p)
{
    Ts4HeapRoot *h = lbl_88D45B38;
    if (h) {
        void *r = ts4_find_range_owner_8860D360(h, p);
        ts4_node_visit_8860DBC8(r ? r : h->fallback, p);
    } else {
        fn_885651F8(p);
    }
}
struct HeapBuf {
    void *p;
    ~HeapBuf() { if (p) heap_release(p); }
};
struct ElemVec {
    void *first, *last, *end;
    ~ElemVec()
    {
        ts4_loop_call_seq_u32_off0_88150378(first, last);
        if (first)
            ts4_destroy_owned_object(first);
    }
};
struct TreeVal {
    HeapBuf buf;           /* +0x10 */
    unsigned int f14, f18;
    ElemVec items;         /* +0x1C */
};
struct TreeNode {
    TreeNode *parent;      /* +0x00 */
    unsigned int f04;
    TreeNode *left;        /* +0x08 */
    TreeNode *right;       /* +0x0C */
    TreeVal val;           /* +0x10 */
};
struct Tree;

extern "C" void ts4_tree_erase_881636A0(Tree *t, TreeNode *n)
{
    while (n) {
        ts4_tree_erase_881636A0(t, n->right);
        TreeNode *l = n->left;
        n->val.~TreeVal();
        heap_free(n);
        n = l;
    }
}
