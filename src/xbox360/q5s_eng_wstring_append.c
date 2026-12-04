/* STLport basic_string<u16>::append(first, last) (eng, solver eng8; from the cont r8 byte-string template). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct EngWString { u16 *first; u16 *last; u16 *capacity; } EngWString;

#ifndef _MSC_VER
#define __forceinline inline
#endif

extern char lbl_880D19E0[];                               /* length-error message */
void *fn_88562DC0(void *dst, const void *src, u32 size);  /* memmove */
void *fn_88562EF8(const char *msg);                       /* build length_error */
void fn_88562E80(void *error);                            /* throw */
u16 *ts4_if_call_seq_u32_lbl_88D45B38_8815C920(void *alloc, u32 n);
void ts4_destroy_owned_object(void *p);

static __forceinline const u32 *ts4_u32_max_ref(const u32 *a, const u32 *b)
{
    return (*a < *b) ? b : a;
}

static __forceinline u16 *eng_wchar_copy_range(const u16 *from, const u16 *to, u16 *dst)
{
    if (to == from)
        return dst;
    {
        u32 n = (u32)((const char *)to - (const char *)from);
        return (u16 *)((char *)fn_88562DC0(dst, from, n) + n);
    }
}

/* 0x881AC518 */
EngWString *ts4_wstring_append_range_881AC518(EngWString *self, const u16 *from, const u16 *to)
{
    u32 size = (u32)(self->last - self->first);
    u32 n = (u32)(to - from);
    if (n > 0x7ffffffeu || size > 0x7ffffffeu - n)
        fn_88562E80(fn_88562EF8(lbl_880D19E0));
    if (n + size > (u32)(self->capacity - self->first) - 1) {
        u32 grow = n;
        u32 cap;
        u16 *nb;
        u16 *ne;
        {
            const u32 *larger = ts4_u32_max_ref(&size, &grow);
            cap = *larger + size + 1;
        }
        nb = cap ? ts4_if_call_seq_u32_lbl_88D45B38_8815C920(&self->capacity, cap) : 0;
        ne = eng_wchar_copy_range(self->first, self->last, nb);
        ne = eng_wchar_copy_range(from, to, ne);
        *ne = 0;
        ts4_destroy_owned_object(self->first);
        self->first = nb;
        self->last = ne;
        self->capacity = nb + cap;
    } else {
        const u16 *rest = from + 1;
        if (to != rest)
            fn_88562DC0(self->last + 1, rest, (u32)((const char *)to - (const char *)rest));
        self->last[n] = 0;
        *self->last = *from;
        self->last += n;
    }
    return self;
}
