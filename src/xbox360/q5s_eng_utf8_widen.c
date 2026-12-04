/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): UTF-8 to UTF-16 conversion (eng subsystem, Q5S round 3, solver eng8).
 * Route: LTCG (/Oc), context pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_utf8_widen.json.
 * Codegen notes: `0 == bad` gives the target's clrlwi/addi 0/cntlzw; the lead-byte chain ends in `len = 0`, the
 * decode sits in `if (len != 0) { ...; continue; }` and the invalid case is a separate `if (len == 0)` block: that
 * gives the target's block order and keeps the invalid-path `li r3,0` ahead of its store (no tail merge with n == 0).
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifndef _MSC_VER
typedef unsigned long long u64;
#else
typedef unsigned __int64 u64;
#endif

/* 0x88608150: decode UTF-8 src into at most n UTF-16 units at dst. Code points above 0xFFFF become '_' and mark
 * the result lossy. Returns 1 when the terminator was reached losslessly, 0 when it was lossy, when the input had an
 * invalid lead byte (dst terminated there) or when n units filled up (dst[n-1] = 0). */
u8 ts4_utf8_to_wide_88608150(const u8 *src, u16 *dst, u32 n)
{
    u32 i, j;
    u8 bad;
    if (n != 0) {
    bad = 0;
    i = 0;
    j = 0;
    do {
        u8 c = src[i++];
        u32 len;
        u8 mask;
        u64 cp;
        if ((c & 0x80) == 0) { len = 1; mask = 0x7f; }
        else if ((c & 0xe0) == 0xc0) { len = 2; mask = 0x1f; }
        else if ((c & 0xf0) == 0xe0) { len = 3; mask = 0x0f; }
        else if ((c & 0xf8) == 0xf0) { len = 4; mask = 0x07; }
        else if ((c & 0xfc) == 0xf8) { len = 5; mask = 0x03; }
        else if ((c & 0xfe) == 0xfc) { len = 6; mask = 0x01; }
        else len = 0;
        if (len != 0) {
            cp = (u64)mask & (u64)c;
            for (; len > 1; --len)
                cp = (cp << 6) | (src[i++] & 0x3f);
            if (cp > 0xffff) { cp = '_'; bad = 1; }
            dst[j++] = (u16)cp;
            if (cp == 0)
                return 0 == bad;
            continue;
        }
        if (len == 0) {
            dst[j] = 0;
            return 0;
        }
    } while (n > j);
    dst[n - 1] = 0;
    }
    return 0;
}
