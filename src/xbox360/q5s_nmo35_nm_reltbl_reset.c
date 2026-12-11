/* Swing_DLL.xex 0x88800DD0 (0x6c, LTCG /Oc): reset every 16-byte entry of the self-relative table at the header
 * (offset -1 = empty) to {0, 0, -1, -1}, then clear header +0xc. end is read before begin; `end != it` loop.
 * Swing_DLL.xex 0x88800D40 (0x8c): trim the used count +0xc down to +0x14 when +0x14 < used <= +0x10, resetting the
 * dropped entries the same way; the loop must be written `end != it` (`it != end` swaps one cmplw). */
typedef unsigned int u32;
typedef struct Q5sNmo35ClrHdr { int off; u32 count; u32 f8; u32 fc; u32 f10; u32 f14; } Q5sNmo35ClrHdr;
typedef struct Q5sNmo35ClrEnt { u32 a, b; int c, d; } Q5sNmo35ClrEnt;

static __inline char *q5s_nmo35_clr_begin(Q5sNmo35ClrHdr *h)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off;
    return p;
}

static __inline char *q5s_nmo35_clr_end(Q5sNmo35ClrHdr *h, u32 stride)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off + h->count * stride;
    return p;
}

void ts4_reltbl_reset_e10_88800DD0(Q5sNmo35ClrHdr *h)
{
    Q5sNmo35ClrEnt *end = (Q5sNmo35ClrEnt *)q5s_nmo35_clr_end(h, 0x10);
    Q5sNmo35ClrEnt *it = (Q5sNmo35ClrEnt *)q5s_nmo35_clr_begin(h);
    for (; end != it; it++) {
        it->a = 0;
        it->b = 0;
        it->c = -1;
        it->d = -1;
    }
    h->fc = 0;
}

void ts4_reltbl_trim_e10_88800D40(Q5sNmo35ClrHdr *h)
{
    if (h->fc > h->f14 && h->f10 >= h->fc) {
        Q5sNmo35ClrEnt *it = (Q5sNmo35ClrEnt *)q5s_nmo35_clr_begin(h) + h->f14;
        Q5sNmo35ClrEnt *end = (Q5sNmo35ClrEnt *)q5s_nmo35_clr_end(h, 0x10);
        for (; end != it; it++) {
            it->a = 0;
            it->b = 0;
            it->c = -1;
            it->d = -1;
        }
    }
    h->fc = h->f14;
}
