/* STLport string::insert(pos, first, last) on a heap-backed byte string (cont, r13). */
typedef unsigned int u32;
typedef struct ContString { char *first; char *last; char *capacity; } ContString;

#ifndef _MSC_VER
#define __forceinline inline
#endif

void *fn_88562DC0(void *dst, const void *src, u32 size);  /* memmove */
char *ts4_if_call_seq_u32_lbl_88D45B38_88150878(void *alloc, u32 n);
void ts4_destroy_owned_object(void *p);

static __forceinline const u32 *ts4_u32_max_ref(const u32 *a, const u32 *b)
{
    return (*a < *b) ? b : a;
}

static __forceinline char *ts4_char_copy_range(const char *from, const char *to, char *dst)
{
    if (to == from)
        return dst;
    {
        u32 n = (u32)(to - from);
        return (char *)fn_88562DC0(dst, from, n) + n;
    }
}

static __forceinline void ts4_char_move(char *dst, const char *src, u32 n)
{
    if (n != 0)
        fn_88562DC0(dst, src, n);
}

static __forceinline void ts4_char_assign_range(const char *from, const char *to, char *dst)
{
    for (; from != to; ++from, ++dst)
        *dst = *from;
}

/* 0x88174008: insert [from, to) before pos; in place when capacity allows (two overlap cases), else into a new
 * buffer of size + max(size, n) + 1 bytes. The caller has already rejected an empty range. */
void ts4_string_insert_range_88174008(ContString *self, char *pos, const char *from, const char *to)
{
    int n = (int)(to - from);
    if ((int)(self->capacity - self->last) >= n + 1) {
        int after = (int)(self->last - pos);
        char *old_last = self->last;
        if (after >= n) {
            ts4_char_copy_range(self->last - n + 1, self->last + 1, self->last + 1);
            self->last += n;
            ts4_char_move(pos + n, pos, (u32)(after - n + 1));
            ts4_char_assign_range(from, to, pos);
        } else {
            const char *mid = from + after + 1;
            ts4_char_copy_range(mid, to, self->last + 1);
            self->last += n - after;
            ts4_char_copy_range(pos, old_last + 1, self->last);
            self->last += after;
            ts4_char_assign_range(from, mid, pos);
        }
    } else {
        u32 size = (u32)(self->last - self->first);
        u32 grow = (u32)n;
        u32 cap;
        char *nb;
        char *ne;
        {
            const u32 *larger = ts4_u32_max_ref(&size, &grow);
            cap = *larger + size + 1;
        }
        nb = cap ? ts4_if_call_seq_u32_lbl_88D45B38_88150878(&self->capacity, cap) : 0;
        ne = ts4_char_copy_range(self->first, pos, nb);
        ne = ts4_char_copy_range(from, to, ne);
        ne = ts4_char_copy_range(pos, self->last, ne);
        *ne = 0;
        ts4_destroy_owned_object(self->first);
        self->first = nb;
        self->last = ne;
        self->capacity = nb + cap;
    }
}
