/* q5s_cont r6: vector<bool> bit-iterator range copies (Dinkumware _Copy_opt / _Copy_backward_opt shape;
 * LTCG route, /Oc). The iterators arrive by address and are stepped in place; the result is returned
 * through sret (the class has a ctor). Binding the stepped iterators to reference locals is what gives
 * the target's `or r, word, mask` operand order (stepping through the pointers directly flips it). */
#include "include/ts4/ts4.h"

struct Ts4BitRef {
    unsigned int *word;
    unsigned int mask;
    Ts4BitRef(unsigned int *w, unsigned int m) : word(w), mask(m) {}
    operator bool() const { return (*word & mask) != 0; }
    Ts4BitRef &operator=(bool v)
    {
        if (v) *word |= mask;
        else *word &= ~mask;
        return *this;
    }
    Ts4BitRef &operator=(const Ts4BitRef &o) { return *this = (bool)o; }
};
struct Ts4BitIter : Ts4BitIt {
    Ts4BitIter(const Ts4BitIt &o) { word = o.word; bit = o.bit; }
    Ts4BitIter &operator++()
    {
        if ((unsigned int)bit++ == 31) { bit = 0; ++word; }
        return *this;
    }
    Ts4BitIter &operator--()
    {
        if ((unsigned int)bit-- == 0) { bit = 31; --word; }
        return *this;
    }
    Ts4BitRef operator*() const { return Ts4BitRef(word, 1u << bit); }
};

/* 0x88170FB8: copy_backward(first, last, dest): n = last - first bits, then *--dest = *--last n times;
 * returns dest. */
extern "C" Ts4BitIter ts4_bit_copy_backward_88170FB8(const Ts4BitIter *first, Ts4BitIter *last, Ts4BitIter *dest)
{
    Ts4BitIter &d = *dest;
    Ts4BitIter &l = *last;
    for (int n = (int)(last->word - first->word) * 32 - first->bit + last->bit; 0 < n; --n)
        *--d = *--l;
    return d;
}

/* 0x88171960: copy(first, last, dest): n = last - first bits, then *dest = *first, ++first, ++dest
 * n times; returns dest. */
extern "C" Ts4BitIter ts4_bit_copy_88171960(Ts4BitIter *first, const Ts4BitIter *last, Ts4BitIter *dest)
{
    Ts4BitIter &d = *dest;
    Ts4BitIter &f = *first;
    for (int n = (int)(last->word - first->word) * 32 + last->bit - first->bit; 0 < n; --n, ++f, ++d)
        *d = *f;
    return d;
}
