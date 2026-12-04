/* 0x881ADA38: std::vector<16-byte item {u32,u32,u8,u32}>::insert(pos, value) (STLport), the u8-field twin of
   ts4_item16_vec_insert_8816F920 (q5s_cont_r10_item16_insert.cpp): in-place when there is room (construct the new
   last element, copy_backward, assign), otherwise ts4_span16_grow_and_append; returns the inserted iterator.
   LTCG route, /Oc. The copy ctor is the implicit bitwise one (word copies); operator= is memberwise (the target
   copies the u8 field with lbz/stb in copy_backward and the final assignment). */
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int size_t;
#else
#include <stddef.h>
#endif

#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sNmo17I16bItem {
    u32 a, b;
    unsigned char c;
    u32 d;
    Q5sNmo17I16bItem &operator=(const Q5sNmo17I16bItem &o)
    {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        return *this;
    }
};
struct Q5sNmo17I16bVec { Q5sNmo17I16bItem *first; Q5sNmo17I16bItem *last; Q5sNmo17I16bItem *cap; };

extern "C" void ts4_span16_grow_and_append(Q5sNmo17I16bVec *v, Q5sNmo17I16bItem *where, const Q5sNmo17I16bItem *val, unsigned char at_end);

inline void *operator new(size_t, Q5sNmo17I16bItem *p) { return p; }

static __forceinline void q5s_nmo17_i16b_construct(Q5sNmo17I16bItem *dst, const Q5sNmo17I16bItem &src)
{
    new (dst) Q5sNmo17I16bItem(src);
}

static __forceinline Q5sNmo17I16bItem *q5s_nmo17_i16b_copy_backward(Q5sNmo17I16bItem *first, Q5sNmo17I16bItem *last, Q5sNmo17I16bItem *result)
{
    for (int n = (int)(last - first); n > 0; --n)
        *--result = *--last;
    return result;
}

extern "C" Q5sNmo17I16bItem *ts4_item16b_vec_insert_881ADA38(Q5sNmo17I16bVec *v, Q5sNmo17I16bItem *pos, const Q5sNmo17I16bItem &value)
{
    u32 n = (u32)(pos - v->first);
    if (v->last != v->cap) {
        if (pos == v->last) {
            q5s_nmo17_i16b_construct(v->last, value);
            ++v->last;
        } else {
            q5s_nmo17_i16b_construct(v->last, *(v->last - 1));
            ++v->last;
            Q5sNmo17I16bItem copy = value;
            q5s_nmo17_i16b_copy_backward(pos, v->last - 2, v->last - 1);
            *pos = copy;
        }
    } else {
        ts4_span16_grow_and_append(v, pos, &value, 0);
    }
    return v->first + n;
}
