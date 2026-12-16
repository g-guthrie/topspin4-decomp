/* Swing_DLL.xex 0x881C8E18. Insert a pooled node at the head of a
   bucket. The caller requires a usable pool before linking the node. */
typedef unsigned long ts4_word;

ts4_word fn_881C6D48();
ts4_word fn_881F0388();
ts4_word ts4_hashtable_rehash_881EFE08();
ts4_word ts4_node_pool_alloc_8818F1D8();
ts4_word ts4_ratio_counts_reset_881C5AA8();

/* Swing_DLL.xex 0x881C8E18: if_call_seq u32@0x14, u32@0x1c, ts4_ratio_counts_reset_881C5AA8, ts4_node_pool_alloc_8818F1D8, u32@0x0, u32@0x0 */
ts4_word fn_881C8E18(ts4_word table, ts4_word key, ts4_word bucket, ts4_word value)
{
    ts4_word storage;
    ts4_word node;
    ts4_word entry;
    ts4_word shared;
    ts4_word flags;
    ts4_word count;
    ts4_word buckets;
    ts4_word updated;
    ts4_word threshold;
    ts4_word capacity;

    storage = *(ts4_word *)((char *)(ts4_word)(table) + 20);
    if ((ts4_word)storage == 0) {
        ts4_ratio_counts_reset_881C5AA8((ts4_word)table, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(table) + 28)), (ts4_word)1);
    }
    node = ts4_node_pool_alloc_8818F1D8((ts4_word)table);
    if ((ts4_word)node != 0) {
        entry = *(ts4_word *)((char *)(ts4_word)(key) + 0);
        *(ts4_word *)((char *)(ts4_word)(node) + 0) = (ts4_word)entry;
        *(unsigned short *)((char *)(ts4_word)(entry) + 14) = (unsigned short)((*(ts4_word *)((char *)(ts4_word)(entry) + 12)) + 1);
        shared = fn_881C6D48();
        *(ts4_word *)((char *)(ts4_word)(node) + 4) = (ts4_word)shared;
        flags = *(ts4_word *)((char *)(ts4_word)(shared) + 8);
        *(ts4_word *)((char *)(ts4_word)(shared) + 8) = (ts4_word)((flags & 0xff000001) | (((flags & 0xfffffffe) + 2) & 0xfffffe));
        *(ts4_word *)((char *)(ts4_word)(node) + 12) = (ts4_word)value;
    }
    count = *(ts4_word *)((char *)(ts4_word)(table) + 24);
    buckets = *(ts4_word *)((char *)(ts4_word)(table) + 20);
    *(ts4_word *)((char *)(ts4_word)(table) + 24) = (ts4_word)(count + 1);
    *(ts4_word *)((char *)(ts4_word)(node) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((bucket << 2)) + buckets));
    *(ts4_word *)((char *)(ts4_word)((bucket << 2)) + (*(ts4_word *)((char *)(ts4_word)(table) + 20))) = (ts4_word)node;
    updated = *(ts4_word *)((char *)(ts4_word)(table) + 24);
    threshold = *(ts4_word *)((char *)(ts4_word)(table) + 44);
    if ((ts4_word)updated > (ts4_word)threshold && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(table) + 52)) == 0) {
        capacity = fn_881F0388((ts4_word)table, (ts4_word)updated);
        ts4_hashtable_rehash_881EFE08((ts4_word)table, (ts4_word)capacity);
    }
    return node;
}
