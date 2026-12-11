/* nearmiss: 10 off (perm best 17 on a flattened variant, hand best 8); only the scheduling of the inlined
 * action constructor differs (stores +0x4/+0x8/+0xC/+0x10 and the lis/ori of the two vtables and the hash).
 * Route: LTCG /Oc, --auto-context (cx40_f.c and cx40_ltcg_d.c as flags(/Ob1), cx40_c.c, cx40_ctx_e.c,
 * cx13_core_a.c, q5s_nmo32_nm_action_queue_add.c, flags(/Ob1):q5s_cont_r6_u32_push.c, pp1_pool_primer.c).
 * The plain route cannot match: the original keeps r4 (&lbl_88C6BECC) live across ts4_find_entry_887EA1E0.
 * Swing_DLL.xex 0x88865AB0 (glue): find the 0x5C-byte entry with +0x0 == id; if busy (+0x1D) or missing,
 * *done = 0, return 1. If the entry's pad already has a queued action of kind lbl_88C6BECC: report whether
 * its +0x2C is 0, remove it, return 1. Else, unless one is pending, allocate a 0x30 action (vtables
 * lbl_880E4BA0 -> lbl_880E076C, hash 0xDFA2AFF1, +0x2C = 7), fill flag/+0xC value/id and queue it; return 0.
 * Solved parts: result local `r = 0` shared with the zero stores (r28); end loaded before begin; kind store
 * kept in place by a one-word key class with operator= (C gives 14 off, the +0x14 store sinks to the end).
 * Tried without effect on the store order: all 48 statement orders of the base ctor, a node sub-struct at
 * +4, real C++ classes with real vtables and placement new, literal hash in the mid ctor, kind by value. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f2iQaQueue Q5f2iQaQueue;
struct Q5f2iQaKind { u32 v; Q5f2iQaKind &operator=(const Q5f2iQaKind &o) { v = o.v; return *this; } };
typedef struct Q5f2iQaAct {
    const void *vt;
    u32 f4, queued;
    u8 fc; char pd[3];
    int pad_index;
    Q5f2iQaKind kind;
    u32 hash;
    u32 key;
    u8 flag; char p21[3];
    u32 f24;
    u32 f28;
    u32 f2c;
} Q5f2iQaAct;
typedef struct Q5f2iQaEntry { u32 id; int pad_index; u32 f8; u32 fc; char p10[0x4c]; } Q5f2iQaEntry;
typedef struct Q5f2iQaSelf { char p0[0x1d]; u8 busy; char p1e[0x3e]; Q5f2iQaEntry *first; Q5f2iQaEntry *last; } Q5f2iQaSelf;
extern "C" Q5f2iQaQueue *lbl_88D45A0C;
extern "C" void *lbl_88D45B38;
extern "C" Q5f2iQaKind lbl_88C6BECC;
extern "C" const char lbl_880E4BA0[], lbl_880E076C[];
extern "C" u8 ts4_range_has_887E97E8(Q5f2iQaQueue *q, Q5f2iQaKind *kind, int pad, u32 key);
extern "C" u8 ts4_range_has_either_887E9860(Q5f2iQaQueue *q, Q5f2iQaKind *kind, int pad, u32 key);
extern "C" u32 ts4_range_remove_887E98F0(Q5f2iQaQueue *q, Q5f2iQaKind *kind, int pad, u32 key);
extern "C" Q5f2iQaAct *ts4_find_entry_887EA1E0(Q5f2iQaQueue *q, Q5f2iQaKind *kind, int pad);
extern "C" u8 ts4_action_queue_add_887EA280(Q5f2iQaQueue *q, Q5f2iQaAct *act, u32 key);
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern "C" int ts4_glue_queue_entry_action_88865AB0(Q5f2iQaSelf *self, u8 flag, u32 id, u8 *done);
static __forceinline void q5f2i_qa_base(Q5f2iQaAct *a, int pad)
{
    a->f4 = 0;
    a->queued = 0;
    a->fc = 0;
    a->pad_index = pad;
    a->vt = lbl_880E4BA0;
}
static __forceinline void q5f2i_qa_mid(Q5f2iQaAct *a, int pad, const Q5f2iQaKind *kind, u32 hash)
{
    q5f2i_qa_base(a, pad);
    a->kind = *kind;
    a->hash = hash;
    a->key = 0;
}
static __forceinline Q5f2iQaAct *q5f2i_qa_ctor(Q5f2iQaAct *a, int pad)
{
    q5f2i_qa_mid(a, pad, &lbl_88C6BECC, 0xDFA2AFF1);
    a->vt = lbl_880E076C;
    a->f2c = 7;
    return a;
}
static __forceinline Q5f2iQaAct *q5f2i_qa_new(int pad)
{
    Q5f2iQaAct *a = (Q5f2iQaAct *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x30, 4, 0, 2);
    if (a) return q5f2i_qa_ctor(a, pad);
    return 0;
}
int ts4_glue_queue_entry_action_88865AB0(Q5f2iQaSelf *self, u8 flag, u32 id, u8 *done)
{
    Q5f2iQaEntry *end = self->last;
    Q5f2iQaEntry *it = self->first;
    for (; it != end; ++it)
        if (it->id == id) break;
    if (!self->busy && it != end) {
        Q5f2iQaQueue *q = lbl_88D45A0C;
        int r = 0;
        if (ts4_range_has_887E97E8(q, &lbl_88C6BECC, it->pad_index, 0) == 1) {
            *done = 0 == ts4_find_entry_887EA1E0(q, &lbl_88C6BECC, it->pad_index)->f2c;
            ts4_range_remove_887E98F0(q, &lbl_88C6BECC, it->pad_index, 0);
            r = 1;
        } else if (!ts4_range_has_either_887E9860(q, &lbl_88C6BECC, it->pad_index, 0)) {
            Q5f2iQaAct *a = q5f2i_qa_new(it->pad_index);
            a->flag = flag;
            a->f24 = it->fc;
            a->f28 = id;
            ts4_action_queue_add_887EA280(q, a, 0);
        }
        return r;
    }
    *done = 0;
    return 1;
}
