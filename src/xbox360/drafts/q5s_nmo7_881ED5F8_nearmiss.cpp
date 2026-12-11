/* nearmiss (nmo7 2026-12-02): 27 off (plain /Oc; size 0xf0 vs 0xec). Swing_DLL.xex 0x881ED5F8: vector<bool>::resize(8):
 * erase [begin + 8, end) when size() > 8, else insert(end, 8 - size(), false) via 0x881ED870.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check.py <this> ts4_bitvec_resize8_881ED5F8=0x881ED5F8 --flags /Oc
 * Remaining: in the erase branch the target loads end before begin, so the begin std to 0x58 is not hoisted above the branch;
 *   the erase result slot is 0x68 (target 0x58); lwz order in the first size() staging.
 * Tried without gain: operator- as member / free const& / STLport 32*(a-b)+a.bit-b.bit; named b/e locals (V1, V4-V7); block-scoped
 *   begin+8 temporary (lever W); const-ref erase params; inline member erase/insert/operator+ wrappers; erase returning POD or void;
 *   two different size() forms for the two calls (the lever that helped 0x881700D0; SA/SB grid 0-5: 27-54 off); LTCG with
 *   erase/iter_add context, with and without flags(/Ob0) (plain LTCG inlines erase). 0x88170328 is matched
 *   (src/xbox360/q5s_nmo6_nm_bitvec_erase_range.cpp); 0x881ED870 (insert(pos, n), 0x2f0) is not yet matched. */
#include "include/ts4/ts4.h"

struct Q5sNmo7RsIter : Ts4BitIt {
    Q5sNmo7RsIter() {}
    Q5sNmo7RsIter(const Q5sNmo7RsIter &o) : Ts4BitIt(o) {}
    int operator-(const Q5sNmo7RsIter &b) const { return (int)(word - b.word) * 32 - b.bit + bit; }
};
struct Q5sNmo7RsVec;
extern "C" Q5sNmo7RsIter ts4_bit_iter_add_8816FE78(const Q5sNmo7RsIter *src, int n);
extern "C" Q5sNmo7RsIter ts4_bitvec_erase_range_88170328(Q5sNmo7RsVec *v, Q5sNmo7RsIter first, Q5sNmo7RsIter last);
extern "C" void fn_881ED870(Q5sNmo7RsVec *v, Q5sNmo7RsIter pos, unsigned int n);
struct Q5sNmo7RsVec {
    Q5sNmo7RsIter start;          /* +0x00 */
    Q5sNmo7RsIter finish;         /* +0x08 */
    unsigned int *end_of_storage; /* +0x10 */
    Q5sNmo7RsIter begin() const { return start; }
    Q5sNmo7RsIter end() const { return finish; }
    unsigned int size() const { return end() - begin(); }
};
extern "C" void ts4_bitvec_resize8_881ED5F8(Q5sNmo7RsVec *v);

/* 0x881ED5F8 */
void ts4_bitvec_resize8_881ED5F8(Q5sNmo7RsVec *v)
{
    if (8 < v->size())
#ifdef _MSC_VER
        ts4_bitvec_erase_range_88170328(v, ts4_bit_iter_add_8816FE78(&v->begin(), 8), v->end()); /* address of a temporary (C4238) */
#else
        { Q5sNmo7RsIter b = v->begin(); ts4_bitvec_erase_range_88170328(v, ts4_bit_iter_add_8816FE78(&b, 8), v->end()); }
#endif
    else
        fn_881ED870(v, v->end(), 8 - v->size());
}
