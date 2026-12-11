/* Q5S eng r15: wide string assignment from a zero-terminated u16 string (STLport _M_assign for a trivially copyable char type: memcpy the overlap, then erase the tail or append the rest). Plain route. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Q5sEngWscStr { u16 *start; u16 *finish; u16 *end_of_storage; } Q5sEngWscStr;
u16 *ts4_wvec_erase_881AB3A0(Q5sEngWscStr *v, u16 *first, u16 *last);
Q5sEngWscStr *ts4_wstring_append_range_881AC518(Q5sEngWscStr *self, const u16 *from, const u16 *to);
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, u32 n);
#else
#include <string.h>
#endif

static __inline u32 q5s_eng_wsc_len(const u16 *s)
{
    u32 n;
    for (n = 0; s[n] != 0; ++n)
        ;
    return n;
}

static __inline void q5s_eng_wsc_assign(Q5sEngWscStr *self, const u16 *f, const u16 *l)
{
    u32 n = l - f;
    if (n <= (u32)(self->finish - self->start)) {
        if (n != 0)
            memcpy(self->start, f, n * 2);
        ts4_wvec_erase_881AB3A0(self, self->start + n, self->finish);
    } else {
        u32 sz = self->finish - self->start;
        if (sz != 0)
            memcpy(self->start, f, sz * 2);
        f += self->finish - self->start;
        if (f != l)
            ts4_wstring_append_range_881AC518(self, f, l);
    }
}

/* 0x881AAF10 */
Q5sEngWscStr *ts4_wstring_assign_cstr_881AAF10(Q5sEngWscStr *self, const u16 *s)
{
    q5s_eng_wsc_assign(self, s, s + q5s_eng_wsc_len(s));
    return self;
}
