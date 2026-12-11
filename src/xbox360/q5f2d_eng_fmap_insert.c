/* Swing_DLL.xex 0x882705F8: STLport _Rb_tree::_M_insert for a {float key, u32 value} map. Creates the node
 * (member-wise value copy: lfs/stfs + lwz/stw), links it left of `where` (header, forced-left or key < where's
 * key) or right, keeps the header's root/leftmost/rightmost current, rebalances and counts it; the iterator is
 * returned through `out`.
 * Codegen note: the tail is `node->parent = where; node->left = 0; node->right = 0` in the target's store order.
 * Written plainly cl emits left, parent, right. The `{ q = node; node = q; }` round trip after the parent store
 * pins it first (matching-tips "Key store kept in source position"); the two zero stores then come out in
 * reverse source order, so right is written before left. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f2dFKey { float key; u32 value; } Q5f2dFKey;
typedef struct Q5f2dFNode { u32 color; struct Q5f2dFNode *parent; struct Q5f2dFNode *left; struct Q5f2dFNode *right; Q5f2dFKey v; } Q5f2dFNode;
typedef struct Q5f2dFTree { Q5f2dFNode *head; u32 size; } Q5f2dFTree;
extern void *ts4_cw2_alloc_8815C980(u32 size);
extern void ts4_rb_tree_rebalance_8815D7D0(Q5f2dFNode *node, Q5f2dFNode **root);

static __forceinline Q5f2dFNode *q5f2d_fnode_create(const Q5f2dFKey *val)
{
    Q5f2dFNode *n = (Q5f2dFNode *)ts4_cw2_alloc_8815C980(sizeof(Q5f2dFNode));
    Q5f2dFKey *p = &n->v;
    if (p) { p->key = val->key; p->value = val->value; }
    return n;
}
static __forceinline unsigned char q5f2d_fless(const float *a, const float *b) { return *a < *b; }

Q5f2dFNode **ts4_fmap_insert_882705F8(Q5f2dFNode **out, Q5f2dFTree *t, u32 addleft, Q5f2dFNode *where, const Q5f2dFKey *val)
{
    Q5f2dFNode *node;
    if (where == t->head || addleft != 0 || q5f2d_fless(&val->key, &where->v.key)) {
        node = q5f2d_fnode_create(val);
        where->left = node;
        if (where == t->head) {
            t->head->parent = node;
            t->head->right = node;
        } else if (where == t->head->left) {
            t->head->left = node;
        }
    } else {
        node = q5f2d_fnode_create(val);
        where->right = node;
        if (where == t->head->right)
            t->head->right = node;
    }
    node->parent = where;
    { Q5f2dFNode *q; q = node; node = q; }
    node->right = 0;
    node->left = 0;
    {
        u32 n;
        ts4_rb_tree_rebalance_8815D7D0(node, &t->head->parent);
        n = t->size;
        *out = node;
        t->size = n + 1;
    }
    return out;
}
