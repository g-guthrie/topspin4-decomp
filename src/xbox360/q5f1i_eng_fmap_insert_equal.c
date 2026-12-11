/* Swing_DLL.xex 0x8826B3F0: STLport _Rb_tree::insert_equal for a {float key, u32 value} map (eng): walks from
 * the root to the leaf position for val->key (left when key < node key) and links a new node there through
 * _M_insert 0x882705F8; the iterator is returned through `out`. Types as in q5f2d_eng_fmap_insert.c. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1iFKey { float key; u32 value; } Q5f1iFKey;
typedef struct Q5f1iFNode { u32 color; struct Q5f1iFNode *parent; struct Q5f1iFNode *left; struct Q5f1iFNode *right; Q5f1iFKey v; } Q5f1iFNode;
typedef struct Q5f1iFTree { Q5f1iFNode *head; u32 size; } Q5f1iFTree;
#ifdef _MSC_VER
typedef unsigned int q5f1i_uptr;
#else
typedef unsigned long q5f1i_uptr;
#endif
/* third argument: STLport's `x` hint (non-null forces a left insert), typed u32 in the matched callee source */
extern Q5f1iFNode **ts4_fmap_insert_882705F8(Q5f1iFNode **out, Q5f1iFTree *t, u32 addleft, Q5f1iFNode *where, const Q5f1iFKey *val);

static __forceinline unsigned char q5f1i_fless(const float *a, const float *b) { return *a < *b; }

Q5f1iFNode **ts4_fmap_insert_equal_8826B3F0(Q5f1iFNode **out, Q5f1iFTree *t, const Q5f1iFKey *val)
{
    Q5f1iFNode *y = t->head;
    Q5f1iFNode *x = y->parent;
    while (x != 0) {
        y = x;
        x = q5f1i_fless(&val->key, &x->v.key) ? x->left : x->right;
    }
    ts4_fmap_insert_882705F8(out, t, (u32)(q5f1i_uptr)x, y, val);
    return out;
}
