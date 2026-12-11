/* NEAR-MISS draft: fn_887E17A8 (0x17c), ts4_filter_by_key_887E17A8 -- 20 instructions off.
 * Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py \
 *   src/xbox360/drafts/q5s_nmo33_887E17A8_nearmiss.cpp ts4_filter_by_key_887E17A8=fn_887E17A8 --flags /Oc
 * Behaviour: collect pointers to entries of self->tbl (+0x44) relative array (+0x50 rel, +0x54 count,
 *   0x8c-byte entries, key at +0x1c) whose key == *key into a local u32 vector (reserve exact count via
 *   ts4_if_call_seq_u32_lbl_88D45B38_88162340), pass it to ts4_glue_filter_make_881BBD68, free buffer.
 * Done: size, frame 0xc0, loops, early-out layout all match (if-block + trailing return 0; at() on a
 *   sub-struct at +0x50 as `(char*)this + (rel + i*0x8c)`; explicit `first` local reloaded once after the
 *   push loop inside `if (n > 0)`).
 * Blocker: register allocation (target key r27/first r29/count r28; ours key r28/first r27/count r29),
 *   zero-store order (target 5c,60,58 after the count load), add operand order in loop 2, and
 *   `mr r4,first` before the owner-null branch.  Target never reloads v.first after the filter call,
 *   so the original likely used a vector dtor with LTCG mod/ref knowledge of the filter.
 * Tried: dtor-based vector (0x170, 87 off, also with the full nmo18 filter context list), early return,
 *   single exit r=0, init order permutations, `if (!o) o = h->f24`, loop-2 j/unsigned index, at2 with
 *   swapped add order, first declared at top, key copied to local.
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo33FkEntry { char pad[0x1c]; u32 key; char p20[0x8c - 0x20]; };
struct Q5sNmo33FkArr {
    int rel;    /* self-relative entry array */
    int count;
    __forceinline Q5sNmo33FkEntry *at(int i) { return (Q5sNmo33FkEntry *)((char *)this + (rel + i * (int)sizeof(Q5sNmo33FkEntry))); }
};
struct Q5sNmo33FkTbl {
    char pad[0x50];
    Q5sNmo33FkArr arr; /* +0x50 */
};
struct Q5sNmo33FkSelf { char pad[0x44]; Q5sNmo33FkTbl *tbl; };
struct Q5sNmo33FkHeap { char pad[0x24]; void *f24; };
extern "C" {
void **ts4_if_call_seq_u32_lbl_88D45B38_88162340(void ***owner, u32 n);
void ts4_u32_vec_push_back_881898E8(void *v, void *val);
int ts4_glue_filter_make_881BBD68(Q5sNmo33FkSelf *self, void *out, void *items, void *conds, void *extra);
extern Q5sNmo33FkHeap *lbl_88D45B38;
void *ts4_find_range_owner_8860D360(void *heap, void *p);
void ts4_node_visit_8860DBC8(void *a, void *p);
void fn_885651F8(void *p);
}
struct Q5sNmo33FkVec {
    void **first; void **last; void **end;
    __forceinline void reserve(u32 n)
    {
        void **p = ts4_if_call_seq_u32_lbl_88D45B38_88162340(&end, n);
        last = p;
        first = p;
        end = p + n;
    }
};

extern "C" int ts4_filter_by_key_887E17A8(Q5sNmo33FkSelf *self, void *out, const u32 *key, void *conds, void *extra)
{
    if (self->tbl) {
    Q5sNmo33FkVec v;
    int n = self->tbl->arr.count;
    void **first = 0;
    v.last = 0;
    v.end = 0;
    u32 c = 0;
    v.first = 0;
    int i;
    for (i = 0; i < n; i++) {
        if (self->tbl->arr.at(i)->key == *key)
            c++;
    }
    if (c != 0) {
        void **p = ts4_if_call_seq_u32_lbl_88D45B38_88162340(&v.end, c);
        v.last = p;
        first = p;
        v.first = p;
        v.end = p + c;
    }
    if (n > 0) {
        for (i = 0; i < n; i++) {
            Q5sNmo33FkEntry *e = self->tbl->arr.at(i);
            if (e->key == *key)
                ts4_u32_vec_push_back_881898E8(&v, &e);
        }
        first = v.first;
    }
    int r = ts4_glue_filter_make_881BBD68(self, out, &v, conds, extra);
    if (first) {
        Q5sNmo33FkHeap *h = lbl_88D45B38;
        if (h) {
            void *o = ts4_find_range_owner_8860D360(h, first);
            if (!o)
                o = h->f24;
            ts4_node_visit_8860DBC8(o, first);
        } else {
            fn_885651F8(first);
        }
    }
    return r;
    }
    return 0;
}
