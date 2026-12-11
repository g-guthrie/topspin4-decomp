/* nmo13 2026-12-02: node allocation wrapper (Swing_DLL.xex 0x88613570).
 * With the node heap lbl_88D45B38 present, allocates through ts4_node_dispatch_with_target_88613268(heap, size,
 * align, tag, mode), where mode is 0 when owner lies in the current thread's stack (fn_88883E80) and 2 otherwise;
 * without a heap it falls back to the aligned allocator at 0x885690E0.
 * Route: LTCG /Oc with the stack-check draft src/xbox360/drafts/q5s_nmo13_88883E80_nearmiss.c (1 off, r13 read) as
 * flags(/Ob0) context: the target keeps tag/size in r7/r8 across that call, which needs its register use. */
typedef unsigned int u32;
typedef unsigned char u8;
extern u8 fn_88883E80(const void *p);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 tag, u32 mode);
extern void *ts4_if_call_seq_fn_88565258_885690E0(u32 size, u32 align);
extern void *lbl_88D45B38;

void *ts4_node_alloc_for_owner_88613570(u32 tag, u32 size, u32 align, const void *owner)
{
    void *h = lbl_88D45B38;
    if (h != 0)
        return ts4_node_dispatch_with_target_88613268(h, size, align, tag, fn_88883E80(owner) ? 0 : 2);
    return ts4_if_call_seq_fn_88565258_885690E0(size, align);
}
