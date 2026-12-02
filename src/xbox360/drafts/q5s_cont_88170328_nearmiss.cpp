/* nearmiss: 5 off; blocker: scheduling only - the target issues all three 8-byte iterator loads (*first, v->finish, *last) before the stack stores; ours stores d/l before loading *last. Declaration order, a by-value copy() wrapper and perm_auto (210 candidates) did not change it.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_bitvec_erase_range_88170328=0x88170328 --context src/xbox360/pp1_pool_primer.c --flags /Oc */
/* vector<bool>::erase(first, last): finish = copy(last, finish, first); returns first (cont, r8). */
#include "include/ts4/ts4.h"

struct Ts4BitIter : Ts4BitIt {
    Ts4BitIter(const Ts4BitIt &o) { word = o.word; bit = o.bit; }
};
struct Ts4BitVec {
    Ts4BitIter start;    /* +0x00 */
    Ts4BitIter finish;   /* +0x08 */
};

extern "C" Ts4BitIter ts4_bit_copy_88171960(Ts4BitIter *first, const Ts4BitIter *last, Ts4BitIter *dest);

/* 0x88170328 */
extern "C" Ts4BitIter ts4_bitvec_erase_range_88170328(Ts4BitVec *v, const Ts4BitIter *first, const Ts4BitIter *last)
{
    Ts4BitIter d = *first;
    Ts4BitIter l = v->finish;
    Ts4BitIter f = *last;
    Ts4BitIter r = ts4_bit_copy_88171960(&f, &l, &d);
    v->finish = r;
    return *first;
}
