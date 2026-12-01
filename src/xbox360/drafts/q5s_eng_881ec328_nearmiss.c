/* nearmiss: 1 instruction placement off; concrete blocker: CSE hoists addi r7,r4,0x14 (&parent->first) to the top and the !prev branch loads through it, where the target uses d-form loads and computes addi r10,r4,0x14 only after the second unlink. Check: --include ts4_node_unlink_881F4CC8 --include ts4_node_append_child_881F4C68 --context 'flags(/Ob1):src/xbox360/cw9_core_a.c' --context 'flags(/Ob1):src/xbox360/cw9_ltcg_a.c' --context src/xbox360/pp1_pool_primer.c; perm_auto best 53 vs baseline 54. */
/* Swing_DLL.xex 0x881EC328: re-inserts a node under its owner's root, keeping children sorted by
   the int key at +0xA0 (stable: after the last child with key <= the node's). Empty list goes
   through ts4_node_append_child_881F4C68; no predecessor puts the node first. */
typedef unsigned int u32;
typedef struct EngSNodeT EngSNodeT;
struct EngSNodeT {
    u32 pad0[4];
    EngSNodeT *parent;
    EngSNodeT *first;
    EngSNodeT *next;
    u32 pad1c[0x21];
    int key;
};
typedef struct EngSNodeOwner {
    u32 pad0[0xb];
    EngSNodeT *root;
} EngSNodeOwner;

extern void ts4_node_unlink_881F4CC8(EngSNodeT *n);
extern void ts4_node_append_child_881F4C68(EngSNodeT *n, EngSNodeT *parent);

static __inline void ts4_node_insert_after(EngSNodeT *parent, EngSNodeT *n, EngSNodeT *prev)
{
    EngSNodeT **slot = (EngSNodeT **)((char *)parent + 0x14);
    EngSNodeT *c = *slot;
    if (c) {
        do {
            if (c == prev) break;
            slot = &c->next;
            c = c->next;
        } while (c);
    }
    n->next = c->next;
    (*slot)->next = n;
    n->parent = parent;
}

void ts4_node_sorted_insert_881EC328(EngSNodeOwner *self, EngSNodeT *n)
{
    EngSNodeT *parent = self->root;
    EngSNodeT *prev = 0;
    EngSNodeT *c;
    for (c = parent->first; c; c = c->next) {
        if (c == n)
            continue;
        if (c->key > n->key)
            break;
        prev = c;
    }
    if (!prev) {
        ts4_node_unlink_881F4CC8(n);
        if (parent->first == 0) {
            ts4_node_append_child_881F4C68(n, parent);
            return;
        }
        n->next = parent->first;
        parent->first = n;
        n->parent = parent;
        return;
    }
    ts4_node_unlink_881F4CC8(n);
    ts4_node_insert_after(parent, n, prev);
    return;
}
