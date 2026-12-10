/* nearmiss: 2 off (perm best 2); STLport _Rb_tree::_M_insert for a {float key, u32} map. Only the tail differs: target stores node->parent, (mr r3,r31), node->left = 0, node->right = 0; cl emits left, (mr), parent, right for every source order of the three stores (the parent store always lands second), with link helpers, block locals, pads 0-8. Parent store in each arm: 16 off (r29/r30 swap, store through r3). Member-wise value copy (key, value) is needed for lfs/stfs. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f2cFKey { float key; u32 value; } Q5f2cFKey;
typedef struct Q5f2cFNode { u32 color; struct Q5f2cFNode *parent; struct Q5f2cFNode *left; struct Q5f2cFNode *right; Q5f2cFKey v; } Q5f2cFNode;
typedef struct Q5f2cFTree { Q5f2cFNode *head; u32 size; } Q5f2cFTree;
extern void *ts4_cw2_alloc_8815C980(u32 size);
extern void ts4_rb_tree_rebalance_8815D7D0(Q5f2cFNode *node, Q5f2cFNode **root);

static __forceinline Q5f2cFNode *q5f2c_fnode_create(const Q5f2cFKey *val)
{
    Q5f2cFNode *n = (Q5f2cFNode *)ts4_cw2_alloc_8815C980(sizeof(Q5f2cFNode));
    Q5f2cFKey *p = &n->v;
    if (p) { p->key = val->key; p->value = val->value; }
    return n;
}
static __forceinline unsigned char q5f2c_fless(const float *a, const float *b) { return *a < *b; }

Q5f2cFNode **ts4_fmap_insert_882705F8(Q5f2cFNode **out, Q5f2cFTree *t, u32 addleft, Q5f2cFNode *where, const Q5f2cFKey *val)
{
    Q5f2cFNode *node;
    if (where == t->head || addleft != 0 || q5f2c_fless(&val->key, &where->v.key)) {
        node = q5f2c_fnode_create(val);
        where->left = node;
        if (where == t->head) {
            t->head->parent = node;
            t->head->right = node;
        } else if (where == t->head->left) {
            t->head->left = node;
        }
    } else {
        node = q5f2c_fnode_create(val);
        where->right = node;
        if (where == t->head->right)
            t->head->right = node;
    }
    node->parent = where;
    node->left = 0;
    node->right = 0;
    {
        u32 n;
        ts4_rb_tree_rebalance_8815D7D0(node, &t->head->parent);
        n = t->size;
        *out = node;
        t->size = n + 1;
    }
    return out;
}
