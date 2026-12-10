/* Swing_DLL.xex 0x888D5F50: find the 0x90-byte leaf whose id (+0x24) equals `key`. Walks the root's
   self-relative table of 0x40-byte slots (+0x13a4); each slot holds an object reference at +0xc whose virtual
   slot 19 (which = 0) returns the next level's table: slots again, then the leaves. The last hit of the
   whole walk is returned (the outer loops do not stop).
   The target's slot loops use &slot->ref as the induction variable (addi rX,begin,0xc and subi rX,-0xc at the
   bottom compare): a named pointer to the member sub-struct, read more than once, reproduces that. */
typedef unsigned int u32;
typedef struct Q5f2bRelArr { int rel; int n; } Q5f2bRelArr;
struct Q5f2bNode;
typedef struct Q5f2bNodeVt { void *slots[19]; Q5f2bRelArr *(*items)(struct Q5f2bNode *self, int which); } Q5f2bNodeVt;
typedef struct Q5f2bNode { const Q5f2bNodeVt *vt; } Q5f2bNode;
typedef struct Q5f2bRef { Q5f2bNode *obj; } Q5f2bRef;
typedef struct Q5f2bSlot40 { char pad0[0xc]; Q5f2bRef ref; char pad10[0x30]; } Q5f2bSlot40;
typedef struct Q5f2bLeaf90 { char pad0[0x24]; u32 key; char pad28[0x68]; } Q5f2bLeaf90;
typedef struct Q5f2bRoot { char pad[0x13a4]; Q5f2bRelArr slots; } Q5f2bRoot;
static Q5f2bSlot40 *q5f2b_sbegin(Q5f2bRelArr *o) { Q5f2bSlot40 *e = 0; if (o->rel != -1) e = (Q5f2bSlot40 *)((char *)o + o->rel); return e; }
static Q5f2bSlot40 *q5f2b_send(Q5f2bRelArr *o) { Q5f2bSlot40 *e = 0; if (o->rel != -1) e = (Q5f2bSlot40 *)((char *)o + o->rel) + o->n; return e; }
static Q5f2bLeaf90 *q5f2b_lbegin(Q5f2bRelArr *o) { Q5f2bLeaf90 *e = 0; if (o->rel != -1) e = (Q5f2bLeaf90 *)((char *)o + o->rel); return e; }
static Q5f2bLeaf90 *q5f2b_lend(Q5f2bRelArr *o) { Q5f2bLeaf90 *e = 0; if (o->rel != -1) e = (Q5f2bLeaf90 *)((char *)o + o->rel) + o->n; return e; }
Q5f2bLeaf90 *ts4_world_find_leaf_888D5F50(u32 key, Q5f2bRoot *root)
{
    Q5f2bLeaf90 *result = 0;
    Q5f2bSlot40 *aend = q5f2b_send(&root->slots), *a;
    for (a = q5f2b_sbegin(&root->slots); aend != a; a++) {
        Q5f2bRef *ra = &a->ref;
        if (ra->obj) {
            Q5f2bRelArr *bl = ra->obj->vt->items(ra->obj, 0);
            Q5f2bSlot40 *bend = q5f2b_send(bl), *b;
            for (b = q5f2b_sbegin(bl); bend != b; b++) {
                Q5f2bRef *rb = &b->ref;
                if (rb->obj) {
                    Q5f2bRelArr *cl = rb->obj->vt->items(rb->obj, 0);
                    Q5f2bLeaf90 *cend = q5f2b_lend(cl), *c;
                    for (c = q5f2b_lbegin(cl); cend != c; c++) {
                        if (key == c->key) { result = c; break; }
                    }
                }
            }
        }
    }
    return result;
}
