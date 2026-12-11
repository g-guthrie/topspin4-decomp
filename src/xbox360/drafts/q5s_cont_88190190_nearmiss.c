/* nmo21 2026-12-03: now 2 off (v6, plain LTCG, contexts optional): recomputing the index in the head arm,
 *   `t->buckets[node->hash % t->bucket_count] = node->next;`, fixes the load order, the twllei position and the
 *   second slwi (only the remainder is CSE'd). Remaining blocker is block layout only: target puts the shared tail
 *   call right after the loop arm and the head arm after it ending in `b` back; ours puts the tail call last.
 *   Tried: if/else swap (14), early return in the loop arm (1 off: the tail calls are no longer merged), early
 *   return in the head arm (14), goto layouts (14 / 2), macro index (15), inline index helper (2), /Oc (27).
 *   Body of the 2-off form: idx = node->hash % t->bucket_count; if (node != t->buckets[idx]) { prev = t->buckets[idx];
 *   while ((cur = prev->next) != node) prev = cur; prev->next = node->next; } else t->buckets[<recomputed>] = node->next;
 *   Calling the tail in both arms gives the target layout (1 off) but the head arm keeps its own `b callee` where the
 *   target cross-jumps (`b -0x10` to the shared one). /Oy- same; /Os,/O1 22 off. */
/* nearmiss: 15 off (LTCG, no /Oc); blocker: MSVC schedules bucket_count before node->hash, keeps idx live in r9
 * and moves the head-store arm out of line after the tail call. perm_auto (84 candidates; a later hu_s5 run tried 389, best 15) cannot pass --include,
 * so it scores against a different baseline (27): retry once perm_auto supports --include.
 * Check: python3 tools/fn_check_ltcg.py <this> ts4_hash_unlink_88190190=0x88190190
 *   --include ts4_if_call_seq_fn_88190770_881906E8 --context 'flags(/Ob1):src/xbox360/fk2_000.c'
 *   --context src/xbox360/pp1_pool_primer.c */
#include "../include/ts4/ts4.h"

void ts4_if_call_seq_fn_88190770_881906E8(Ts4HashTable *t, Ts4HashNode *node);

void ts4_hash_unlink_88190190(Ts4HashTable *t, Ts4HashNode *node)
{
    unsigned int idx = node->hash % t->bucket_count;
    if (node != t->buckets[idx]) {
        Ts4HashNode *prev = t->buckets[idx];
        Ts4HashNode *cur;
        while ((cur = prev->next) != node)
            prev = cur;
        prev->next = node->next;
    } else {
        t->buckets[idx] = node->next;
    }
    ts4_if_call_seq_fn_88190770_881906E8(t, node);
}
