/* nearmiss: 51 off (no context) on 0x881AED20; nmo19 2026-12-02. std::list<T>::sort (64 bins, node 0x14) without size field.
 * Check: tools/fn_check_ltcg.py <this> fn_881AED20=0x881AED20 --flags /Oc
 * Solved parts: size check needs the inline accessor re-read (clrrwi); temp list head as a register local th synced to
 * temp.head; swap as t=th; th=bin; bin=t; bin-alloc loop with a loop-carried heap local (reload after the calls).
 * Blocker: the target keeps the tag in r6 across fn_88883E80 (callee-aware LTCG), which needs
 * flags(/Ob0):src/xbox360/drafts/q5s_nmo13_88883E80_nearmiss.c as context; with it MSVC jump-threads the null-heap
 * path (hp=0 known) and drops the tag=0 move; without hp=0 it threads anyway (else tag=0 dead). Tried: tag via helper,
 * ternary + unconditional reload, tag=0 first, contexts for 885690E0/88613268/8860D250/merge/clear (all worse).
 * Sibling 0x881AEFB8 (node 0x24, merge fn_881AFE60, temp alloc 0x88162A18) has the same shape. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo19LsHeap { char pad[0x24]; void *f24; } Q5sNmo19LsHeap;
extern Q5sNmo19LsHeap *lbl_88D45B38;
extern void *ts4_find_range_owner_8860D360(Q5sNmo19LsHeap *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *owner, void *p);
extern void fn_885651F8(void *p);
extern u32 ts4_if_call_seq_fn_88883CD0_8860D250(Q5sNmo19LsHeap *heap);
extern u8 fn_88883E80(const void *p);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 tag, u32 mode);
extern void *ts4_if_call_seq_fn_88565258_885690E0(u32 size, u32 align);
typedef struct Q5sNmo19LsNode { struct Q5sNmo19LsNode *next, *prev; } Q5sNmo19LsNode;
typedef struct Q5sNmo19LsList { Q5sNmo19LsNode *head; } Q5sNmo19LsList;
extern Q5sNmo19LsNode *ts4_if_call_seq_u32_lbl_88D45B38_8817F480(Q5sNmo19LsList *l, u32 n);
extern void ts4_clear_intrusive_list(Q5sNmo19LsList *l);
extern void ts4_destroy_owned_object(void *p);
extern void fn_881AFD98(Q5sNmo19LsList *self, Q5sNmo19LsList *right);

static __inline void q5s_nmo19_ls_splice(Q5sNmo19LsNode *where, Q5sNmo19LsNode *first, Q5sNmo19LsNode *last)
{
    Q5sNmo19LsNode *p;
    last->prev->next = where;
    first->prev->next = last;
    where->prev->next = first;
    p = where->prev;
    where->prev = last->prev;
    last->prev = first->prev;
    first->prev = p;
}

static __inline Q5sNmo19LsNode *q5s_nmo19_ls_begin(Q5sNmo19LsList *l) { return l->head->next; }
static __inline Q5sNmo19LsList *q5s_nmo19_ls_get(Q5sNmo19LsList *l) { return l; }
static __inline void *q5s_nmo19_ls_alloc(u32 tag, u32 size, u32 align, const void *owner)
{
    Q5sNmo19LsHeap *h = lbl_88D45B38;
    if (h != 0)
        return ts4_node_dispatch_with_target_88613268(h, size, align, tag, fn_88883E80(owner) ? 0 : 2);
    return ts4_if_call_seq_fn_88565258_885690E0(size, align);
}

static __inline void q5s_nmo19_ls_free(void *n)
{
    Q5sNmo19LsHeap *h = lbl_88D45B38;
    if (h) {
        void *r = ts4_find_range_owner_8860D360(h, n);
        if (r) ts4_node_visit_8860DBC8(r, n);
        else ts4_node_visit_8860DBC8(h->f24, n);
    } else
        fn_885651F8(n);
}

static __inline u32 q5s_nmo19_ls_tag(Q5sNmo19LsHeap **ph)
{
    u32 t = 0;
    if (*ph) { t = ts4_if_call_seq_fn_88883CD0_8860D250(*ph); *ph = lbl_88D45B38; }
    return t;
}
void fn_881AED20(Q5sNmo19LsList *self)
{
    if (self->head->next != self->head && q5s_nmo19_ls_get(self)->head->next->next != self->head) {
        Q5sNmo19LsList temp;
        Q5sNmo19LsList bins[64];
        Q5sNmo19LsNode *n, *th;
        Q5sNmo19LsList *p;
        int i, maxbin, bin;
        Q5sNmo19LsHeap *hp;
        temp.head = 0;
        th = ts4_if_call_seq_u32_lbl_88D45B38_8817F480(&temp, 1);
        th->next = th;
        th->prev = th;
        temp.head = th;
        p = bins;
        hp = lbl_88D45B38;
        for (i = 63; i >= 0; i--, p++) {
            u32 tag;
            p->head = 0;
            if (hp) { tag = ts4_if_call_seq_fn_88883CD0_8860D250(hp); hp = lbl_88D45B38; }
            else { tag = 0; hp = 0; }
            if (hp) { n = (Q5sNmo19LsNode *)ts4_node_dispatch_with_target_88613268(hp, 0x14, 4, tag, fn_88883E80(p) ? 0 : 2); hp = lbl_88D45B38; }
            else n = (Q5sNmo19LsNode *)ts4_if_call_seq_fn_88565258_885690E0(0x14, 4);
            p->head = n;
            n->next = n;
            n->prev = n;
        }
        maxbin = 0;
        while (self->head->next != self->head) {
            Q5sNmo19LsNode *where = th->next;
            Q5sNmo19LsNode *first = self->head->next;
            Q5sNmo19LsNode *last = first->next;
            if (where != first && where != last)
                q5s_nmo19_ls_splice(where, first, last);
            for (bin = 0; bin < maxbin && bins[bin].head->next != bins[bin].head; ++bin) {
                Q5sNmo19LsNode *t;
                fn_881AFD98(&bins[bin], &temp);
                t = th; th = bins[bin].head; bins[bin].head = t; temp.head = th;
            }
            {
                Q5sNmo19LsNode *t = th; th = bins[bin].head; bins[bin].head = t; temp.head = th;
            }
            if (bin == maxbin) ++maxbin;
        }
        for (bin = 1; bin < maxbin; ++bin)
            fn_881AFD98(&bins[bin], &bins[bin - 1]);
        {
            Q5sNmo19LsNode *t = self->head; self->head = bins[maxbin - 1].head; bins[maxbin - 1].head = t;
        }
        p = &bins[64];
        for (i = 63; i >= 0; i--) {
            --p;
            ts4_clear_intrusive_list(p);
            n = p->head;
            if (n) q5s_nmo19_ls_free(n);
        }
        ts4_clear_intrusive_list(&temp);
        ts4_destroy_owned_object(th);
    }
}
