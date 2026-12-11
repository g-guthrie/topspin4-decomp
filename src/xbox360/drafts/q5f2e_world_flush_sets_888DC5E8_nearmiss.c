/* nearmiss: 123 off, mostly register renumbering (no perm run: not an ordering problem); 0x888DC5E8. LTCG /Oc, context flags(/Ob1):fk4_000.c + pp1_pool_primer.c, include ts4_loop_get_u32_off12c_888D4E80. Shape and the inner collect loop match. Blocker: all 18 nonvolatile registers are in use; the target keeps the set-vector end in r15 and re-materialises zero per iteration as `li r30,0` (i) with `mr r28,r30 / mr r27,r30` copies, ours hoists zero into r20 and spills the set-vector end to the stack (frame 0x110 vs 0x100, one extra store). Tried: i hoisted to the iteration top, (u32*)i initialisers, store orders, for/do loop forms, u32 index, inline vector init. */
/* 0x888DC5E8: flush the pending slot sets: per set, collect the selected slot's object, then post the owner
 * (and the collected objects) to the hashed entries 0x07A31A36 / 0xD0F0F29D / 0x85A857E1. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5F2E_FI static __forceinline
#else
#define Q5F2E_FI static inline
#endif
typedef struct Q5f2eSlot { u32 obj; u32 a; u32 b; int pad; int on; } Q5f2eSlot;
typedef struct Q5f2eSlotVec { Q5f2eSlot *first; Q5f2eSlot *last; } Q5f2eSlotVec;
typedef struct Q5f2eSet { u32 owner; Q5f2eSlotVec v; int cap; } Q5f2eSet;
typedef struct Q5f2eSetVec { Q5f2eSet *first; Q5f2eSet *last; Q5f2eSet *cap; } Q5f2eSetVec;
typedef struct Q5f2eInfo { Q5f2eSetVec sets; char pc[0x34 - 0xc]; int sel; } Q5f2eInfo;
typedef struct Q5f2eEnt { char p0[0x48]; int arg; u32 value; char p50[0x16c - 0x50]; int state; } Q5f2eEnt;
typedef struct Q5f2eEnts Q5f2eEnts;
typedef struct Q5f2eIdVec { u32 *first; u32 *last; u32 *end; } Q5f2eIdVec;
typedef struct Q5f2eHeapRoot { char pad[0x24]; void *fallback; } Q5f2eHeapRoot;
extern Q5f2eHeapRoot *lbl_88D45B38;
extern u8 ts4_slotset_has_pending_888CA680(Q5f2eSet *o);
extern Q5f2eEnt *ts4_loop_get_u32_off12c_888D4E80(Q5f2eEnts *self, const u32 *key);
extern void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);
extern void *ts4_find_range_owner_8860D360(Q5f2eHeapRoot *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *owner, void *p);
extern void fn_885651F8(void *p);

Q5F2E_FI Q5f2eHeapRoot *q5f2e_heap(void) { return lbl_88D45B38; }
Q5F2E_FI void q5f2e_free(void *p)
{
    if (q5f2e_heap()) {
        void *r = ts4_find_range_owner_8860D360(q5f2e_heap(), p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(q5f2e_heap()->fallback, p);
    } else {
        fn_885651F8(p);
    }
}
Q5F2E_FI void q5f2e_push(Q5f2eIdVec *v, u32 *val)
{
    u32 *p = v->last;
    if (p != v->end) {
        if (p) *p = *val;
        v->last = p + 1;
    } else
        ts4_vector_realloc_insert_88263908(v, p, val, 1, 1);
}

void ts4_world_flush_sets_888DC5E8(Q5f2eEnts *self, Q5f2eInfo *info, u8 flag, int arg)
{
    Q5f2eSet *last = info->sets.last;
    Q5f2eSet *it = info->sets.first;
    int sel = info->sel;
    if (last == it)
        return;
    do {
        u32 owner = it->owner;
        Q5f2eIdVec ids;
        Q5f2eEnt *e;
        int i = 0;
        u32 *first = 0;
        u32 *lastid = 0;
        ids.end = 0;
        ids.first = 0;
        ids.last = 0;
        if (ts4_slotset_has_pending_888CA680(it)) {
            Q5f2eSlot *pend = it->v.last;
            Q5f2eSlot *p = it->v.first;
            if (pend - p > sel) {
                for (; p != pend; p++, i++) {
                    u32 obj = p->obj;
                    if (i == sel) {
                        if (lastid != ids.end) {
                            if (lastid) *lastid = obj;
                            lastid++;
                            ids.last = lastid;
                        } else {
                            ts4_vector_realloc_insert_88263908(&ids, lastid, &obj, 1, 1);
                            lastid = ids.last;
                        }
                    }
                }
                first = ids.first;
            }
        }
        if (sel != -1) {
            if (flag) {
                u32 k = 0x07a31a36;
                e = ts4_loop_get_u32_off12c_888D4E80(self, &k);
                if (e) {
                    e->value = owner;
                    e->state = 1;
                }
            }
            if (arg >= 0) {
                u32 *q;
                {
                    u32 k = 0xd0f0f29d;
                    e = ts4_loop_get_u32_off12c_888D4E80(self, &k);
                    if (e) {
                        e->value = owner;
                        e->arg = arg;
                        e->state = 5;
                    }
                }
                for (q = first; q != lastid; q++) {
                    u32 k = 0x85a857e1;
                    u32 v = *q;
                    e = ts4_loop_get_u32_off12c_888D4E80(self, &k);
                    if (e) {
                        e->value = v;
                        e->arg = arg;
                        e->state = 1;
                    }
                }
            }
        }
        if (first)
            q5f2e_free(first);
        it++;
    } while (it != last);
}
