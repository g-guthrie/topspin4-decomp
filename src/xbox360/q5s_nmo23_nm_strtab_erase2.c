/*
 * Chained string hash table erase (node: next +0x08, hash +0x0C; table: buckets +0x14, bucket count
 * +0x1C), the sibling of ts4_string_table_erase_881EDF80 (q5s_eng_strtab_erase.c) that frees the node
 * through ts4_if_call_seq_u32_off0_881F0208. Returns 1 when the key existed.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_strtab_erase2.c
 *          ts4_string_table_erase_881EDD88=0x881EDD88 --context src/xbox360/dg1_string_table_find.c
 *          --context src/xbox360/fk2_001.c --context src/xbox360/pp1_pool_primer.c
 *          --include ts4_string_table_find_881FBA58   -> MATCH size 0xac (ltcg)
 * Shape: the divide keeps its twllei trap (no /Oc). The find callee must be in the LTCG context:
 * without it the `prev = 0` store is scheduled one slot earlier (2 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo23HrNode {
    u32 key, value;
    struct Q5sNmo23HrNode *next;   /* +0x08 */
    u32 hash;                      /* +0x0C */
} Q5sNmo23HrNode;

typedef struct Q5sNmo23HrTbl {
    char pad[0x14];
    Q5sNmo23HrNode **buckets;      /* +0x14 */
    u32 pad18;
    u32 nbuckets;                  /* +0x1C */
} Q5sNmo23HrTbl;

extern Q5sNmo23HrNode *ts4_string_table_find_881FBA58(void *table, void *key, u32 *c, u32 *b,
                                                      Q5sNmo23HrNode **prev);
extern void ts4_if_call_seq_u32_off0_881F0208(Q5sNmo23HrTbl *t, Q5sNmo23HrNode *n);

u8 ts4_string_table_erase_881EDD88(Q5sNmo23HrTbl *self, void *key)
{
    u32 c, b;
    Q5sNmo23HrNode *prev = 0;
    Q5sNmo23HrNode *n = ts4_string_table_find_881FBA58(self, key, &c, &b, &prev);
    if (n == 0)
        return 0;
    if (prev == 0)
        self->buckets[n->hash % self->nbuckets] = n->next;
    else
        prev->next = n->next;
    ts4_if_call_seq_u32_off0_881F0208(self, n);
    return 1;
}
