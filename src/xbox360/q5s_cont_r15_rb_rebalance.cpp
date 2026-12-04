/* STLport red-black tree insert rebalance (_Rb_global<bool>::_Rebalance), cont r15. Node: +0 color (0 red,
 * 1 black), +4 parent, +8 left, +0xC right. The out-of-line rotates are 0x8815E0F8 (left) and 0x8815E168 (right);
 * the second rotate of each arm is inlined. */
typedef unsigned char u8;

#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sContRbNode {
    u8 color;
    Q5sContRbNode *parent;
    Q5sContRbNode *left;
    Q5sContRbNode *right;
};

extern "C" void ts4_if_get_u32_offc_8815E0F8(Q5sContRbNode *x, Q5sContRbNode *&root);
extern "C" void ts4_if_get_u32_off8_8815E168(Q5sContRbNode *x, Q5sContRbNode *&root);

static __forceinline void q5s_cont_rb_rotate_left(Q5sContRbNode *x, Q5sContRbNode *&root)
{
    Q5sContRbNode *y = x->right;
    x->right = y->left;
    if (y->left != 0)
        y->left->parent = x;
    y->parent = x->parent;
    if (x == root)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}

static __forceinline void q5s_cont_rb_rotate_right(Q5sContRbNode *x, Q5sContRbNode *&root)
{
    Q5sContRbNode *y = x->left;
    x->left = y->right;
    if (y->right != 0)
        y->right->parent = x;
    y->parent = x->parent;
    if (x == root)
        root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
}

/* Swing_DLL.xex 0x8815D7D0 */
extern "C" void ts4_rb_tree_rebalance_8815D7D0(Q5sContRbNode *x, Q5sContRbNode *&root)
{
    x->color = 0;
    while (x != root && x->parent->color == 0) {
        if (x->parent == x->parent->parent->left) {
            Q5sContRbNode *y = x->parent->parent->right;
            if (y && y->color == 0) {
                x->parent->color = 1;
                y->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == x->parent->right) {
                    x = x->parent;
                    ts4_if_get_u32_offc_8815E0F8(x, root);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                q5s_cont_rb_rotate_right(x->parent->parent, root);
            }
        } else {
            Q5sContRbNode *y = x->parent->parent->left;
            if (y && y->color == 0) {
                x->parent->color = 1;
                y->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == x->parent->left) {
                    x = x->parent;
                    ts4_if_get_u32_off8_8815E168(x, root);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                q5s_cont_rb_rotate_left(x->parent->parent, root);
            }
        }
    }
    root->color = 1;
}
