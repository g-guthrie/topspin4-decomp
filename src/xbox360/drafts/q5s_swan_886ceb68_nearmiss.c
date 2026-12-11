/* nmo 2026-12-02: the outer loop wants index-first, the inner offset-first. Explicit inner byte-offset counter (with and without an `if (m <= 0) return;` guard, the lever that fixed 0x8863A238) lets MSVC fold base+offset as loop-invariant and use lwzx (17-18 off); an address-taken offset copy or address-taken j copy keeps the 1 off; an address-taken `o = j*0x18` also folds (18 off); 9x9 pad grids after `n` and after `m` (with and without (void) uses): 72 at 1 off, none 0. */
/* nearmiss: 1 off; inner range search emits add r10,r9,r8 (j*0x18 + offset) where the target has
 * add r10,r8,r9 (offset + j*0x18); the outer group loop gets the target order. Tried: TS4_REL_AT,
 * inline accessor helpers taking the Ts4RelArray*, byte-offset forms (offset+i*size, i*size+offset),
 * &base[i], ra local, re-read count, unsigned counts, ++j, reused i, inline find helper, do-while,
 * perm_auto --targeted 240 s (best 1). Blocker: commutative add operand order in the strength-reduced
 * inner loop; no source lever found. Check:
 * python3 tools/fn_check_ltcg.py $PWD/<this> ts4_collect_range_indices_886CEB68=0x886CEB68 --flags /Oc
 *   --include ts4_data_condition_eval_886C9F08 --include ts4_vector_realloc_insert_88263908
 *   --context src/xbox360/lg1_condition_eval.c --context src/xbox360/me_ts4_vector_realloc_insert_scalar4_88263908.c
 *   --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"

typedef struct Q5sR8U32Vec { unsigned int *begin; unsigned int *end; unsigned int *cap; } Q5sR8U32Vec;
typedef struct Q5sR8Searcher { char pad_00[0x15C]; char *table_base; /* +0x15C */ } Q5sR8Searcher;
typedef struct Q5sR8Range18 {
    unsigned int key;        /* +0x00 */
    short start;             /* +0x04 first index */
    unsigned short count;    /* +0x06 */
    char pad_08[0x10];
} Q5sR8Range18;
typedef struct Q5sR8Group28 {
    Ts4RelArray ranges;      /* +0x00 Q5sR8Range18[] */
    char pad_08[4];
    unsigned int key;        /* +0x0C */
    char pad_10[0x18];
} Q5sR8Group28;

unsigned char ts4_data_condition_eval_886C9F08(void *table, void *key, unsigned int item);
void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);

/* 0x886CEB68: find the group keyed *group_key, then its range keyed *range_key, and append every index of
 * that range that passes the condition table (or all of them when cond is null) to out. */
void ts4_collect_range_indices_886CEB68(Q5sR8Searcher *self, const unsigned int *group_key,
                                        const unsigned int *range_key, void *cond, Q5sR8U32Vec *out,
                                        Ts4RelArray *groups)
{
    int i;
    int j;
    int n = groups->count;
    for (i = 0; i < n; i++) {
        Q5sR8Group28 *g = TS4_REL_AT(Q5sR8Group28, groups, i);
        if (g->key == *group_key) {
            int m = g->ranges.count;
            for (j = 0; j < m; j++) {
                Q5sR8Range18 *r = TS4_REL_AT(Q5sR8Range18, &g->ranges, j);
                if (r->key == *range_key) {
                    unsigned int count = r->count;
                    unsigned int k;
                    unsigned int end;
                    unsigned int first;
                    if (count == 0)
                        return;
                    first = r->start;
                    end = first + count;
                    for (k = first; k < end; k++) {
                        if (cond == 0 || ts4_data_condition_eval_886C9F08(self->table_base + 0x5AC, cond, k)) {
                            if (out->end != out->cap) {
                                if (out->end)
                                    *out->end = k;
                                out->end = out->end + 1;
                            } else {
                                ts4_vector_realloc_insert_88263908(out, out->end, &k, 1, 1);
                            }
                        }
                    }
                    return;
                }
            }
            return;
        }
    }
}

