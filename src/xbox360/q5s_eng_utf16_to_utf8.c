/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): UTF-16 (BMP) to UTF-8 conversion into a bounded buffer (eng subsystem,
 * Q5S round 3; caller 0x8899E330 in fk_028.c). Returns 1 when the terminator was written, 0 when the next
 * character does not fit (the output is terminated either way).
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_utf16_to_utf8.json.
 *
 * The lead byte is a u8 local (li 0xC0 / li 0xE0) cast to char when or-ed with the remaining bits: that
 * gives the target's extsb before the or and again after it.
 */
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
/* Swing_DLL.xex 0x88608088 */
u8 ts4_utf16_to_utf8_88608088(const u16 *src, char *dst, u32 cap)
{
    u32 pos = 0;
    for (;;) {
        u16 c = *src++;
        u8 lead = 0;
        u32 len = 1;
        if (c & ~0x7f) {
            lead = 0xc0;
            len = 2;
            if (c & ~0x7ff) {
                lead = 0xe0;
                len = 3;
            }
        }
        if (c == 0) {
            dst[pos] = 0;
            return 1;
        }
        if (pos + len >= cap) {
            dst[pos] = 0;
            return 0;
        }
        {
            int k;
            for (k = len - 1; k > 0; --k) {
                dst[pos + k] = (char)((c & 0x3f) | 0x80);
                c >>= 6;
            }
        }
        dst[pos] = (char)lead | c;
        pos += len;
    }
}
