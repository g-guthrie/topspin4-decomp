/* nmo5 2026-12-02: still 6 off; tried pointer locals for the three outs, pointer stores in target slot order (0x58,0x54,0x50), block-scoped pointer stores, memcpy zero (lever D) for one/two/all three outs (6 off), memset (32 off, size grows). The addi-before-stw interleave is not reachable from source shape. */
/* nearmiss: 6 off (0x888C6320, LTCG /Oc, --include ts4_entry_node_counts_8886FED0 --context flags(/Ob1):src/xbox360/q5s_rules_entry.c src/xbox360/pp1_pool_primer.c); blocker: scheduler phase only - target emits addi rN,r1,slot before each stw 0 to the three out slots, we emit the stw first; 15 source shapes (init orders, chained, array, struct, inline wrapper, C++) identical */
/* World entry-node index wrap (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldWrap_Self {
    u8 pad00[0x1c];
    char *entries;
} Q5sWorldWrap_Self;

extern u8 ts4_entry_node_counts_8886FED0(char *o, u32 id, u32 *a, u32 *b, u32 *c);
u32 ts4_world_entry_node_wrap_888C6320(Q5sWorldWrap_Self *self, u32 id, u32 index);

/* 0x888C6320: (first + index) % total for an index below the entry's count, else 0 */
u32 ts4_world_entry_node_wrap_888C6320(Q5sWorldWrap_Self *self, u32 id, u32 index)
{
    u32 count = 0;
    u32 first = 0;
    u32 total = 0;
    if (ts4_entry_node_counts_8886FED0(self->entries, id, &count, &first, &total) && index < count)
        return (first + index) % total;
    return 0;
}
