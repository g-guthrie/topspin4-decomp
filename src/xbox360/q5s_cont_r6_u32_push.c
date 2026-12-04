typedef struct U32Vec { unsigned int *begin; unsigned int *end; unsigned int *cap; } U32Vec;
unsigned int *ts4_if_call_seq_u32_lbl_88D45B38_88162340(void *alloc, unsigned int n);
void ts4_destroy_owned_object(void *p);
void *fn_88562DC0(void *dst, const void *src, unsigned int n);

static __inline unsigned int *u32_copy(const unsigned int *first, const unsigned int *last, unsigned int *dest)
{
    unsigned int n;
    if (last == first)
        return dest;
    n = (unsigned int)((const char *)last - (const char *)first);
    return (unsigned int *)((char *)fn_88562DC0(dest, first, n) + n);
}

static __inline unsigned int *u32_fill_n(unsigned int *d, unsigned int n, const unsigned int *val)
{
    for (; 0 < n; --n, ++d)
        *d = *val;
    return d;
}

static __inline const unsigned int *u32_max(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? b : a;
}

/* 0x881898E8: push_back on a vector of u32: store in place when there is room, else grow to
 * size + max(size, 1), move the old items with memmove, append, free the old buffer.
 * Codegen: the append must go through a fill_n loop helper (computes d+1 before the store), and max()
 * must be a pointer-returning helper for the commutative add order (add. r28, r10, r11). */
void ts4_u32_vec_push_back_881898E8(U32Vec *v, const unsigned int *val)
{
    if (v->end != v->cap) {
        if (v->end)
            *v->end = *val;
        v->end++;
    } else {
        unsigned int *where = v->end;
        unsigned int n = 1;
        unsigned int size = v->end - v->begin;
        unsigned int newcap = size + *u32_max(&size, &n);
        unsigned int *nb = newcap ? ts4_if_call_seq_u32_lbl_88D45B38_88162340(&v->cap, newcap) : 0;
        unsigned int *d = u32_copy(v->begin, where, nb);
        d = u32_fill_n(d, 1, val);
        ts4_destroy_owned_object(v->begin);
        v->begin = nb;
        v->end = d;
        v->cap = nb + newcap;
    }
}
