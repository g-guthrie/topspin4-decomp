/* nmo6 2026-12-02: lever W (cond in a block scope -> bool), t reused as the first copy arg, l/d declared at function scope in every order, a by-value iterator class with copy ctor (hidden-ref copy args, by-value or pointer add) - all stay 3 off: the cond add() output keeps its own slot 0x68 (target 0x60 shared with the first copy arg); by-value add returns are worse (28+). */
/* nearmiss: 3 off; blocker: stack-slot packing only - target gives the condition's add() output t the slot of f (0x60), t2 0x68 and the discarded bit_copy result 0x70; ours allocate one extra slot (0x68/0x70/0x78). Scoping t in a block, an inline helper, reusing t for t2 and decl reorders did not change it.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_bitvec_erase_8817E1F8=0x8817E1F8 --context src/xbox360/pp1_pool_primer.c --flags /Oc */
/* vector<bool>::erase(pos): shift [pos+1, finish) down by one, then --finish; returns pos (cont, r8). */
#include "include/ts4/ts4.h"

struct Ts4BitIter : Ts4BitIt {
    Ts4BitIter() {}
    Ts4BitIter(const Ts4BitIt &o) { word = o.word; bit = o.bit; }
    Ts4BitIter &operator--()
    {
        if ((unsigned int)bit-- == 0) { bit = 31; --word; }
        return *this;
    }
    bool operator!=(const Ts4BitIter &o) const { return !(word == o.word && (unsigned int)bit == (unsigned int)o.bit); }
};
struct Ts4BitVec {
    Ts4BitIt start;      /* +0x00 */
    Ts4BitIter finish;   /* +0x08 */
};

extern "C" Ts4BitIter *ts4_bit_iter_add_8816FE78(Ts4BitIter *out, const Ts4BitIter *src, int n);
extern "C" Ts4BitIter ts4_bit_copy_88171960(Ts4BitIter *first, const Ts4BitIter *last, Ts4BitIter *dest);

/* 0x8817E1F8 */
extern "C" Ts4BitIter ts4_bitvec_erase_8817E1F8(Ts4BitVec *v, const Ts4BitIter *pos)
{
    Ts4BitIter e = v->finish;
    Ts4BitIter t;
    if (e != *ts4_bit_iter_add_8816FE78(&t, pos, 1)) {
        Ts4BitIter t2;
        const Ts4BitIter *n = ts4_bit_iter_add_8816FE78(&t2, pos, 1);
        Ts4BitIter f = *n;
        Ts4BitIter d = *pos;
        Ts4BitIter l = v->finish;
        ts4_bit_copy_88171960(&f, &l, &d);
    }
    --v->finish;
    return *pos;
}
