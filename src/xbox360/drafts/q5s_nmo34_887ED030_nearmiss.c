/* DRAFT (nmo34): 0x887ED030 ts4_anlz_node_create_887ED030 -- 15 instructions off (fn_check_ltcg /Oc, b215).
 * Check: work/q5/tmp_nm/nmo34/chk2.sh <this> ts4_anlz_node_create_887ED030=0x887ED030 --flags /Oc
 * Behavior: returns 0 if a node with (desc->key, a, b) is already in self->nodes (+0x4c). Otherwise it creates one
 * (ts4_anlz_node60_create_887EC8C0) and, for each 0x28-byte item of desc's offset array, takes a slot handle
 * (fn_887EC968). It fills slot (self->slots + 0x14 * (h & 0x3fff)) and pushes {0x2CECF817, it->w20} and then the
 * item's own 8-byte pairs onto node+0x14. Finally it pushes the node onto self->nodes.
 * What fixed things: an address-taken copy `tmp = n` right after create (keeps n in r26 and gives the 0x50 home store).
 * The find returns `*p` (so the null test stays). Find gets (nv->first, self->nodes.last). A 0x20 copy uses members.
 * Remaining (pure scheduling): kv.a store before the it->w24 load; s->n/s->w4 store order; and the kv.b / t stores
 * are not sunk below the last/cap loads + cmplw as in the target.
 * Tried without gain: every kv/store order permutation, push by (a,b), by value, C++ const& temp ctor (40), an explicit
 * cap local, cap read through the owner, /O2 /Ox /Ot. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34NcRec2 { u32 a, b; } Q5sNmo34NcRec2;
typedef struct Q5sNmo34NcVec2 { Q5sNmo34NcRec2 *first, *last, *cap; } Q5sNmo34NcVec2;
typedef struct Q5sNmo34NcNode { u32 key; void *a; void *b; u32 c; u8 d; Q5sNmo34NcVec2 v; } Q5sNmo34NcNode;
typedef struct Q5sNmo34NcVecP { Q5sNmo34NcNode **first, **last, **cap; } Q5sNmo34NcVecP;
typedef struct Q5sNmo34NcItem { int off; int cnt; u32 pad8[6]; u32 w20; u32 w24; } Q5sNmo34NcItem;
typedef struct Q5sNmo34NcDesc { int off; int cnt; u32 w8; u32 key; } Q5sNmo34NcDesc;
typedef struct Q5sNmo34NcSlot { u32 w0; u32 w4; Q5sNmo34NcNode *n; u32 c0; u32 c1; } Q5sNmo34NcSlot;
typedef struct Q5sNmo34NcSelf { u8 pad[0x30]; Q5sNmo34NcSlot *slots; u8 pad34[0x18]; Q5sNmo34NcVecP nodes; } Q5sNmo34NcSelf;

extern Q5sNmo34NcNode *ts4_anlz_node60_create_887EC8C0(void *b, void *a, const u32 *key);
extern void *ts4_offset_array_end40_881B8F18(void *h);
extern void *ts4_offset_array_end8_8815E4D0(void *h);
extern u32 fn_887EC968(Q5sNmo34NcSelf *self);
extern void ts4_vector_grow_append_881AB1A0(Q5sNmo34NcVec2 *v, Q5sNmo34NcRec2 *at, Q5sNmo34NcRec2 *rec);
extern void ts4_vector_grow_append_scalar4_88174A38(Q5sNmo34NcVecP *v, Q5sNmo34NcNode **at, Q5sNmo34NcNode **val);

static Q5sNmo34NcNode *q5s_nmo34_nc_find(Q5sNmo34NcNode **p, Q5sNmo34NcNode **e, void *a, void *b, Q5sNmo34NcDesc *d)
{
    for (; p != e; p++) {
        if ((*p)->key == d->key && (*p)->b == a && (*p)->a == b) return *p;
    }
    return 0;
}

static void q5s_nmo34_nc_push2(Q5sNmo34NcVec2 *v, Q5sNmo34NcRec2 *r)
{
    if (v->last != v->cap) {
        if (v->last != 0) *v->last = *r;
        v->last++;
    } else {
        ts4_vector_grow_append_881AB1A0(v, v->last, r);
    }
}

Q5sNmo34NcNode *ts4_anlz_node_create_887ED030(Q5sNmo34NcSelf *self, void *a, void *b, Q5sNmo34NcDesc *d)
{
    Q5sNmo34NcVecP *nv = &self->nodes;
    Q5sNmo34NcNode *n;
    Q5sNmo34NcNode *tmp;
    Q5sNmo34NcItem *it;
    if (q5s_nmo34_nc_find(nv->first, self->nodes.last, a, b, d)) return 0;
    n = ts4_anlz_node60_create_887EC8C0(a, b, &d->key);
    tmp = n;
    if (!n) return 0;
    {
        Q5sNmo34NcVec2 *v = &n->v;
        it = (Q5sNmo34NcItem *)0;
        if (d->off != -1) it = (Q5sNmo34NcItem *)((char *)d + d->off);
        for (; it != ts4_offset_array_end40_881B8F18(d); it++) {
            u32 h = fn_887EC968(self);
            if (h) {
                Q5sNmo34NcSlot *s = &self->slots[h & 0x3fff];
                Q5sNmo34NcRec2 kv;
                Q5sNmo34NcRec2 *q;
                kv.a = 0x2CECF817;
                s->w4 = it->w24;
                s->n = n;
                s->c0 = v->last - v->first;
                kv.b = it->w20;
                q5s_nmo34_nc_push2(v, &kv);
                q = 0;
                if (it->off != -1) q = (Q5sNmo34NcRec2 *)((char *)it + it->off);
                for (; q != ts4_offset_array_end8_8815E4D0(it); q++) {
                    Q5sNmo34NcRec2 t;
                    t.a = q->a;
                    t.b = q->b;
                    q5s_nmo34_nc_push2(v, &t);
                }
                s->c1 = v->last - v->first;
            }
        }
    }
    {
        if (nv->last != nv->cap) {
            if (nv->last != 0) *nv->last = n;
            nv->last++;
        } else {
            ts4_vector_grow_append_scalar4_88174A38(nv, nv->last, &tmp);
        }
    }
    return n;
}
