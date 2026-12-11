/* vector<E24>::erase for a 24-byte element {float x, y, z; vector<40-byte> list} (eng subsystem, Q5S round 3). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Ts4Vec40 { void *first; void *last; void *end; } Ts4Vec40;
typedef struct Ts4Elem24 { float x, y, z; Ts4Vec40 list; } Ts4Elem24;
typedef struct Ts4Elem24Vec { Ts4Elem24 *first; Ts4Elem24 *last; } Ts4Elem24Vec;
extern Ts4Vec40 *fn_881AA1A8(Ts4Vec40 *dst, const Ts4Vec40 *src);
extern void ts4_destroy_owned_range_881A8D28(Ts4Elem24 *first, Ts4Elem24 *last);

static __forceinline Ts4Elem24 *elem24_copy(const Ts4Elem24 *first, const Ts4Elem24 *last, Ts4Elem24 *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first) {
        dest->x = first->x;
        dest->y = first->y;
        dest->z = first->z;
        fn_881AA1A8(&dest->list, &first->list);
    }
    return dest;
}

/* 0x881A7998: copy [src, last) down to dst, destroy the leftover tail, last = new end; returns dst. */
Ts4Elem24 *ts4_elem24_vec_erase_881A7998(Ts4Elem24Vec *v, Ts4Elem24 *dst, Ts4Elem24 *src)
{
    Ts4Elem24 *d = elem24_copy(src, v->last, dst);
    ts4_destroy_owned_range_881A8D28(d, v->last);
    v->last = d;
    return dst;
}
