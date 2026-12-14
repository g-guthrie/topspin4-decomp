#include "host_compat.h"
/* 256-byte inline-buffer string (layout as me_ts4_fixed_string_concat_cstr_88236708.c)
 * (eng subsystem, Q5S round 3). */
typedef struct Ts4FixedStore { char bytes[0x100]; } Ts4FixedStore;
typedef struct Ts4FixedString { char *first; char *last; Ts4FixedStore store; char *end; } Ts4FixedString;

extern void ts4_buffer_view_init_881A5210(Ts4FixedString *self, unsigned int n);
extern char *fn_88562DC0(char *dst, const char *src, unsigned int n);   /* memmove */

static __inline char *ts4_fixed_copy(const char *first, const char *last, char *dest)
{
    unsigned int n;
    if (last == first)
        return dest;
    n = last - first;
    return fn_88562DC0(dest, first, n) + n;
}

/* 0x881A4E18: string(const string &s, pos, count): copy of s.substr(pos, count). */
Ts4FixedString *ts4_fixed_string_substr_881A4E18(Ts4FixedString *r, const Ts4FixedString *s, int pos, int count)
{
    const char *base = s->first;
    int n = (int)(s->last - base) - pos;
    const char *first;
    const char *last;
    Ts4FixedStore store TS4_DEFAULT_STORAGE;                         /* default allocator state, copied uninitialised */
    if (count < n)
        n = count;
    r->first = 0;
    r->last = 0;
    r->store = store;
    r->end = 0;
    first = base + pos;
    last = base + n + pos;
    ts4_buffer_view_init_881A5210(r, (last - first) + 1);
    r->last = ts4_fixed_copy(first, last, r->first);
    *r->last = 0;
    return r;
}
