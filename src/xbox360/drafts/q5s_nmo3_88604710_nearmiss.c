/* nearmiss (nmo3 2026-12-02): 0x88604710 ring-buffer read (Ring: +4 buf, +8 rd, +0xc wr, +0x10 size, +0x14 used).
 * n = min(want, used); copy up to the wrap then from buf (dst && mode != 2), mode 1 = peek, else advance rd and used -= n.
 * Everything after the min matches; the residue is the min itself: target loads used into r11, compares want > r11,
 * then mr r29,r11 and on not-greater mr r29,r5 (default used, conditional want, used NOT coalesced into n).
 * ?:, if/else, used-first/want-first if forms (want-first: 14 off, arms reversed), param write-back (15), inline
 * value and pointer min helpers in 4 spellings, an inline used() accessor, lever A on n: all 14-53 off. /O1 /Os /O2 no better.
 * 0x88604860 (grow) from the same struct matched (q5s_nmo3_nm_xdata_ring.c).
 * Check: fn_check_ltcg.py <abs> fn_88604710=0x88604710 --flags /Oc --include ts4_msg_buffer_alloc_88278620
 * --include ts4_msg_pool_service_get_8864DFF0 --include ts4_registry_dispatch_888860A0 --context src/xbox360/fam3_msg_dtor.cpp
 * --context src/xbox360/d2e_registry_dispatch_888860A0.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
extern void *memcpy(void *, const void *, unsigned int);
extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);
extern char *ts4_msg_buffer_alloc_88278620(u32 size);
typedef struct Ring { u32 pad0; char *buf; char *rd; char *wr; u32 size; u32 used; u8 locked; } Ring;
u32 fn_88604710(Ring *r, void *dst, u32 want, int mode)
{
    u32 n = want > r->used ? r->used : want;
    u32 tail;
    if (n == 0)
        return 0;
    tail = r->size - (r->rd - r->buf);
    if (tail >= n) {
        if (dst != 0 && mode != 2)
            memcpy(dst, r->rd, n);
        if (mode == 1)
            return n;
        r->rd = n + r->rd;
    } else {
        u32 rest = n - tail;
        if (dst != 0 && mode != 2) {
            memcpy(dst, r->rd, tail);
            memcpy((char *)dst + tail, r->buf, rest);
        }
        if (mode == 1)
            return n;
        r->rd = rest + r->buf;
    }
    r->used -= n;
    return n;
}
