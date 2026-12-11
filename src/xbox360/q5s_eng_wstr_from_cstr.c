/* Engine wide string {first, last, end} (eng subsystem, Q5S round 3). */
typedef unsigned short u16;
typedef unsigned int u32;

#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Ts4WStr { u16 *first; u16 *last; u16 *end; } Ts4WStr;

extern void ts4_if_call_seq_lbl_880D19E0_881AC6A0(Ts4WStr *s, u32 n);    /* reserve n characters */
extern void *fn_88562DC0(void *dst, const void *src, u32 n);            /* memmove */

static __forceinline u16 *ts4_wcopy(const u16 *first, const u16 *last, u16 *dst)
{
    int n = (int)((const char *)last - (const char *)first);
    if (last == first)
        return dst;
    return (u16 *)((char *)fn_88562DC0(dst, first, n) + n);
}

/* 0x881AB4F0: construct from a zero-terminated wide string. */
Ts4WStr *ts4_wstr_ctor_cstr_881AB4F0(Ts4WStr *s, const u16 *text)
{
    const u16 *e;
    u32 n = 0;
    s->first = 0;
    s->last = 0;
    s->end = 0;
    while (text[n])
        ++n;
    e = text + n;
    ts4_if_call_seq_lbl_880D19E0_881AC6A0(s, (u32)(e - text) + 1);
    s->last = ts4_wcopy(text, e, s->first);
    *s->last = 0;
    return s;
}
