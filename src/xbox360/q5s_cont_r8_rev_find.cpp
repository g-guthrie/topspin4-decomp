/* q5s_cont r8: unrolled find over reverse char iterators (std::find, random-access form; LTCG route, /Oc). */
#include "include/ts4/ts4.h"

struct Ts4RevCharIt {
    char *cur;
    Ts4RevCharIt(const Ts4RevCharIt &o) : cur(o.cur) {}
    char &operator*() const { char *t = cur; return *--t; }
    Ts4RevCharIt &operator++() { --cur; return *this; }
};
static __inline int operator-(const Ts4RevCharIt &a, const Ts4RevCharIt &b) { return (int)(b.cur - a.cur); }

/* 0x8816B2C8: find(first, last, c) over a reversed char range: four compares per trip,
 * then the 0-3 leftovers; returns the hit or last. */
extern "C" Ts4RevCharIt ts4_rev_char_find_8816B2C8(Ts4RevCharIt first, Ts4RevCharIt last, char c)
{
    int trip = (last - first) >> 2;
    for (; trip > 0; --trip) {
        if (*first == c) return first;
        ++first;
        if (*first == c) return first;
        ++first;
        if (*first == c) return first;
        ++first;
        if (*first == c) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*first == c) return first;
        ++first;
    case 2:
        if (*first == c) return first;
        ++first;
    case 1:
        if (*first == c) return first;
    case 0:
    default:
        return last;
    }
}
