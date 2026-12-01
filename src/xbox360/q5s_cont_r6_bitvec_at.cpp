/* q5s_cont r6: vector<bool> element access (LTCG route, /Oc). */
#include "include/ts4/ts4.h"
struct Ts4BitVec { Ts4BitIt first; Ts4BitIt last; };
struct Ts4BitRef {
    unsigned int *word; unsigned int mask;
    Ts4BitRef(unsigned int *w, unsigned int m) : word(w), mask(m) {}
};
extern "C" Ts4BitIt *ts4_bit_iter_add_8816FE78(Ts4BitIt *out, const Ts4BitIt *src, int n);
extern "C" const char lbl_880DB1EC[];
extern "C" void *fn_88562EF8(const char *msg);
extern "C" void fn_88562E80(void *error);
static __inline unsigned int bv_size(const Ts4BitVec *v)
{
    Ts4BitIt e;
    Ts4BitIt b;
    e = v->last;
    b = v->first;
    return (unsigned int)((e.word - b.word) * 32) - b.bit + e.bit;
}
/* 0x8817E150: vector<bool>::at(n): throws out_of_range ("stl_vector<bool>") when n >= size(),
 * else returns the reference {word, 1 << bit} of begin() + n. */
extern "C" Ts4BitRef ts4_bitvec_at_8817E150(Ts4BitVec *v, unsigned int n)
{
    Ts4BitIt it;
    Ts4BitIt tmp;
    Ts4BitIt *r;
    if (n >= bv_size(v))
        fn_88562E80(fn_88562EF8(lbl_880DB1EC));
    it = v->first;
    r = ts4_bit_iter_add_8816FE78(&tmp, &it, n);
    return Ts4BitRef(r->word, 1u << r->bit);
}
