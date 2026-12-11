/* cont r10: 0x8816F920 std::vector<16-byte item>::insert(pos, value) (STLport): in-place when
   there is room (construct the new last element, copy_backward, assign), otherwise the
   insert-overflow path; returns the iterator of the inserted element. Plain route; the item is a
   plain struct copied with the compiler's own struct copies (C++). */
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int size_t;
#else
#include <stddef.h>
#endif

#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sContI16Item {
    u32 a, b, c, d;
};
struct Q5sContI16Vec { Q5sContI16Item *first; Q5sContI16Item *last; Q5sContI16Item *cap; };

extern "C" void ts4_span16_grow_and_append(Q5sContI16Vec *v, Q5sContI16Item *where, const Q5sContI16Item *val, unsigned char at_end);

inline void *operator new(size_t, Q5sContI16Item *p) { return p; }

static __forceinline void q5s_cont_i16_construct(Q5sContI16Item *dst, const Q5sContI16Item &src)
{
    new (dst) Q5sContI16Item(src);
}

static __forceinline Q5sContI16Item *q5s_cont_i16_copy_backward(Q5sContI16Item *first, Q5sContI16Item *last, Q5sContI16Item *result)
{
    for (int n = (int)(last - first); n > 0; --n)
        *--result = *--last;
    return result;
}

extern "C" Q5sContI16Item *ts4_item16_vec_insert_8816F920(Q5sContI16Vec *v, Q5sContI16Item *pos, const Q5sContI16Item &value)
{
    u32 n = (u32)(pos - v->first);
    if (v->last != v->cap) {
        if (pos == v->last) {
            q5s_cont_i16_construct(v->last, value);
            ++v->last;
        } else {
            q5s_cont_i16_construct(v->last, *(v->last - 1));
            ++v->last;
            Q5sContI16Item copy = value;
            q5s_cont_i16_copy_backward(pos, v->last - 2, v->last - 1);
            *pos = copy;
        }
    } else {
        ts4_span16_grow_and_append(v, pos, &value, 0);
    }
    return v->first + n;
}
