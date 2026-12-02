/* nearmiss (nmo8 2026-12-02): 6 off on plain /Oc (same on LTCG /Oc and as C++).
 * Swing_DLL.xex 0x881C56C0 (0xE4): find the key in the string table (0x881FBA58). When it is absent, allocate a
 * node (0x8818F1D8), copy the key into it, set value 0 and the hash, push it on bucket idx, and grow the table
 * past the high mark (0x881EFE08 with 0x881F0388(t, count)). Returns &node->value.
 * Remaining blockers:
 *   1. the target loads the hash (lwz r11,0x50) before `li r10,0` and stores value then hash; we emit li, the
 *      value store, then the load;
 *   2. the target's lwzx/stwx put the index (idx*4) first and the bucket base second; ours are base first.
 * Tried: init order swapped (the load moves first but registers swap), a temporary node, an inline init helper
 * taking the hash by pointer, `volatile Node *` init (cw9 style), volatile idx/hash out-params (AH), i[buckets],
 * char and integer address arithmetic, a bucket struct, a u32 bucket array, a slot pointer, an inline insert
 * helper with by-value idx/hash (30 off), C++, LTCG. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8HiStr { char *p; } Q5sNmo8HiStr;
typedef struct Q5sNmo8HiNode { Q5sNmo8HiStr key; u32 value; struct Q5sNmo8HiNode *next; u32 hash; } Q5sNmo8HiNode;
typedef struct Q5sNmo8HiTab { u8 pad[0x14]; Q5sNmo8HiNode **buckets; u32 count; u32 f1c; u8 pad20[0xc]; u32 limit; u8 pad30[4]; u32 locked; } Q5sNmo8HiTab;
extern Q5sNmo8HiNode *fn_881FBA58(Q5sNmo8HiTab *t, const Q5sNmo8HiStr *key, u32 *idx, u32 *hash, u32 *x);
extern void fn_881C5AA8(Q5sNmo8HiTab *t, u32 n, int f);
extern Q5sNmo8HiNode *fn_8818F1D8(Q5sNmo8HiTab *t);
extern void fn_8818EB10(Q5sNmo8HiStr *out, const Q5sNmo8HiStr *src);
extern u32 fn_881F0388(Q5sNmo8HiTab *t, u32 n);
extern void fn_881EFE08(Q5sNmo8HiTab *t, u32 n);

u32 *ts4_string_table_find_or_insert_881C56C0(Q5sNmo8HiTab *t, const Q5sNmo8HiStr *key)
{
    u32 idx, hash, x;
    Q5sNmo8HiNode *n = fn_881FBA58(t, key, &idx, &hash, &x);
    if (n == 0) {
        u32 i;
        if (t->buckets == 0) fn_881C5AA8(t, t->f1c, 1);
        n = fn_8818F1D8(t);
        if (n) {
            fn_8818EB10(&n->key, key);
            n->value = 0;
            n->hash = hash;
        }
        i = idx;
        t->count++;
        n->next = t->buckets[i];
        t->buckets[i] = n;
        if (t->count > t->limit && t->locked == 0) fn_881EFE08(t, fn_881F0388(t, t->count));
    }
    return &n->value;
}
