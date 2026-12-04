/* Move-state range lookup (move subsystem). Swing_DLL.xex, LTCG route /Oc + pp1_pool_primer.c.
 * Retires the equivalent-only ts4_range_find_hash_8865D7D8 in eq_q5a_gameplay_small_j.c. */
#include "include/ts4/ts4.h"

/* One 0x30-byte range record; [lo, hi] index window into the hash table at +0x24/+0x28. */
typedef struct Q5sMoveRange {
    char pad_00[0x24];
    int lo;                     /* +0x24 V 8865D7D8 */
    int hi;                     /* +0x28 V 8865D7D8 */
    char pad_2c[4];
} Q5sMoveRange;
typedef struct Q5sMoveRangeSet {
    char pad_00[0x18];
    Ts4RelArray ranges;         /* +0x18 V 8865D7D8: self-relative Q5sMoveRange[count] */
    char pad_20[0x10];
    unsigned char enabled;      /* +0x30 V 8865D7D8 */
} Q5sMoveRangeSet;
typedef struct Q5sMoveHashTable {
    char pad_00[0x24];
    Ts4RelArray hashes;         /* +0x24 V 8865D7D8: self-relative u32 hashes */
} Q5sMoveHashTable;

/* 0x8865D7D8: when the set is enabled, the first index inside any [lo, hi] range whose hash is 0x0F6FB110, else -1.
 * Caller 0x8865D880. The found flag is the index itself (break, then test), which keeps r live in r3 and costs the
 * third saved register (__savegprlr_29 in a leaf); `int hi` read before `i = lo` sets the lo-based stride pointer. */
int ts4_move_range_find_hash_8865D7D8(Q5sMoveHashTable *self, Q5sMoveRangeSet *set)
{
    int r = -1;
    if (set->enabled) {
        int n = set->ranges.count;
        int j;
        for (j = 0; j < n; j++) {
            Q5sMoveRange *g = TS4_REL_AT(Q5sMoveRange, &set->ranges, j);
            int hi = g->hi;
            int i;
            for (i = g->lo; i <= hi; i++) {
                Ts4RelArray *h = &self->hashes;
                if (*(unsigned int *)((char *)h + h->offset + i * 4) == 0x0F6FB110u) {
                    r = i;
                    break;
                }
            }
            if (r != -1)
                break;
        }
    }
    return r;
}
