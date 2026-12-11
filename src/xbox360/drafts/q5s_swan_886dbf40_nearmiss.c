/* nearmiss: 68 off, size 0x154 vs 0x14c (LTCG /Oc, context ga6_q.c + pp1_pool_primer.c, include ga6_apply_index_set_886DBE90 ga6_apply_hold_886D9698); saved-register numbering is shifted by one from +0xc and the candidate is two instructions longer. Unreviewed solver draft, measured at b246. */
/* Swing animation engine: walk of a clip-selection tree, applying holds at its leaves. */

/* Tree node: self-relative link to the node body and a kind hash. */
typedef struct Q5sR8TreeNode {
    int rel;                     /* +0x00 self-relative -> body */
    unsigned int kind;           /* +0x04 */
} Q5sR8TreeNode;
/* Leaf body: hold index at +0xC. */
typedef struct Q5sR8TreeLeaf {
    char pad_00[0xC];
    short hold;                  /* +0x0C */
} Q5sR8TreeLeaf;

/* Sequence bodies: two child nodes, 8 or 12 bytes apart. */
typedef struct Q5sR8TreePair { Q5sR8TreeNode first; Q5sR8TreeNode second; } Q5sR8TreePair;
typedef struct Q5sR8TreePairW { Q5sR8TreeNode first; int pad_08; Q5sR8TreeNode second; } Q5sR8TreePairW;

struct Ga6IndexSet;
void ga6_apply_index_set_886DBE90(struct Ga6IndexSet *self, int *table, void *ctx, unsigned int arg);
void ga6_apply_hold_886D9698(void *ctx, void *rec, int arg);

#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline char *q5s_r8_tree_rel(int *p) { return (char *)p + *p; }
static __forceinline Q5sR8TreeNode *q5s_r8_tree_kid8(int *a, int i) { return (Q5sR8TreeNode *)((char *)a + (i * 8 + *a)); }
static __forceinline Q5sR8TreeNode *q5s_r8_tree_kid12(int *a, int i) { return (Q5sR8TreeNode *)((char *)a + (i * 12 + *a)); }

/* 0x886DBF40: apply the hold entries named by a selection tree. Sequence nodes (two kinds, children 8
 * and 12 bytes apart) walk both children; a hold leaf applies its entry from the table; an index-set
 * node applies its whole set; a switch node picks child `index` and applies its leaf. */
void ts4_swan_tree_apply_886DBF40(void *root, Q5sR8TreeNode *n, int *table, void *ctx, int arg, int index)
{
    unsigned int kind = n->kind;
    if (kind == 0x8361F2CAu) {
        int *kids = (int *)q5s_r8_tree_rel(&n->rel);
        ts4_swan_tree_apply_886DBF40(root, q5s_r8_tree_kid8(kids, 0), table, ctx, arg, index);
        ts4_swan_tree_apply_886DBF40(root, q5s_r8_tree_kid8(kids, 1), table, ctx, arg, index);
    } else if (kind == 0xA0B2A282u) {
        Q5sR8TreeLeaf *leaf = (Q5sR8TreeLeaf *)q5s_r8_tree_rel(&n->rel);
        ga6_apply_hold_886D9698(ctx, (char *)table + (*table + leaf->hold * 0x1C), arg);
    } else if (kind == 0x1F84BB8Du) {
        int *kids = (int *)q5s_r8_tree_rel(&n->rel);
        ts4_swan_tree_apply_886DBF40(root, q5s_r8_tree_kid12(kids, 0), table, ctx, arg, index);
        ts4_swan_tree_apply_886DBF40(root, q5s_r8_tree_kid12(kids, 1), table, ctx, arg, index);
    } else if (kind == 0x2DB2D90Fu) {
        ga6_apply_index_set_886DBE90((struct Ga6IndexSet *)q5s_r8_tree_rel(&n->rel), table, ctx, (unsigned int)arg);
    } else if (kind == 0xC4BAA666u) {
        int *sw = (int *)q5s_r8_tree_rel(&n->rel);
        Q5sR8TreeNode *c = (Q5sR8TreeNode *)((char *)sw + (index * 8 + *sw));
        Q5sR8TreeLeaf *leaf = (Q5sR8TreeLeaf *)q5s_r8_tree_rel(&c->rel);
        ga6_apply_hold_886D9698(ctx, (char *)table + (*table + leaf->hold * 0x1C), arg);
    }
}
