/* eng r10: 0x881C2470 resize of the small-buffer array of 24-byte ref elements at +0x2D0. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sEngSbElem {
    u32 a, b;
    void *ref;      /* +0x08 */
    u32 c, d, e;
};
struct Q5sEngSb18 {
    u8 buf[0x2d0];
    Q5sEngSbElem *data;   /* +0x2d0 */
    u32 count;            /* +0x2d4 */
    u32 cap;              /* +0x2d8 */
};
extern "C" void ts4_ref_elem24_release_n_881C23E8(Q5sEngSbElem *e, u32 n);
extern "C" void ts4_sb18_grow_881C2660(Q5sEngSb18 *s, u32 n);

static __forceinline void q5s_eng_sb_construct_n(Q5sEngSbElem *e, u32 n)
{
    while (n) {
        Q5sEngSbElem *p = e;
        --n;
        ++e;
        if (p)
            p->ref = 0;
    }
}

extern "C" void ts4_sb18_resize_881C2470(Q5sEngSb18 *s, u32 n)
{
    if (n == 0) {
        ts4_ref_elem24_release_n_881C23E8(s->data, s->count);
        s->count = 0;
        return;
    }
    if (n <= s->cap) {
        if (s->count < n)
            q5s_eng_sb_construct_n(s->data + s->count, n - s->count);
        else if (s->count > n)
            ts4_ref_elem24_release_n_881C23E8(s->data + n, s->count - n);
    } else {
        ts4_sb18_grow_881C2660(s, n);
        q5s_eng_sb_construct_n(s->data + s->count, n - s->count);
    }
    s->count = n;
}
