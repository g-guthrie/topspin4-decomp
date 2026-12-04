/* Tagged script variant: type word, a word/double payload at +0x8 and per-type members
 * (string +0x10, wide string +0x14, Lua object ref +0x18) (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

extern void ts4_if_call_seq_u32_off0_8819B0C8(void *dst, const void *src);   /* string assign */
extern void ts4_if_call_seq_u32_off0_8819C190(void *dst, const void *src);   /* wide string assign */
extern void ts4_call_seq_fn_881B19A0_888375B8(void *dst, const void *src);   /* Lua object ref assign */

typedef struct Ts4XVariant {
    int type;                                    /* +0x0 1 word, 2/5 string, 3 wstring, 4 double, 6 lua ref */
    u32 pad_04;
    union { u32 w; double d; } v;                /* +0x8 */
    u32 str;                                     /* +0x10 */
    u32 wstr;                                    /* +0x14 */
    char luaref[0x20];                           /* +0x18 */
} Ts4XVariant;

/* 0x881C6168: operator= by type tag; returns dst. */
Ts4XVariant *ts4_xvariant_assign_881C6168(Ts4XVariant *d, const Ts4XVariant *s)
{
    int t = s->type;
    d->type = t;
    switch (t) {
    case 1:
        d->v.w = s->v.w;
        break;
    case 2:
    case 5:
        ts4_if_call_seq_u32_off0_8819B0C8(&d->str, &s->str);
        break;
    case 3:
        ts4_if_call_seq_u32_off0_8819C190(&d->wstr, &s->wstr);
        break;
    case 4:
        d->v.d = s->v.d;
        break;
    case 6:
        ts4_call_seq_fn_881B19A0_888375B8(d->luaref, s->luaref);
        break;
    }
    return d;
}
