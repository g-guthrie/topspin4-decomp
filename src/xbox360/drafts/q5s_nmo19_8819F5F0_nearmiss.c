/* nearmiss: 10 off; blocker: target hoists &d (subi r7,r1,0x10) above mtctr and rematerializes the
* Sibling 0x8819F6A0 (lbl_88D459A0, bytes at +0x30) has the identical shape and blocker.
 * src base (addi r5,r9,0x28) inside the loop; ours does the opposite, shifting r5-r7 numbering.
 * nmo19 2026-12-03: lazily builds a double from 8 bytes permuted by an order table (endian-safe constant)
 * and returns it. Needs a do-while (for loops unroll fully to 0xb8). Returning the global matters (f1).
 * Tried: walking src pointer, union/array dst, explicit dst pointer, inline helper with dst/ord/src/n,
 * struct-typed table, unsigned i, reverse i (11-15 off).
 * nmo21 2026-12-03: this is trio_pinf (F650 trio_ninf, F6A0 trio_nan; lib4_trio.c holds the same
 *   unmatched form). Tried original trionan.c shape (volatile result, TRIO_DOUBLE_INDEX(7-i) off a double
 *   magic), dst pointer, src pointer, const table, C++, /O1 /Os /O2 /Ox: all 10 off (14 for /O1,/Os).
 * check: run.sh <this> fn_8819F5F0=0x8819F5F0 --flags /Oc */
typedef unsigned char u8;
typedef struct Q5sNmo19NcConst { char pad[0x58]; double d58; } Q5sNmo19NcConst;
extern Q5sNmo19NcConst g_ts4_script_constants;
extern double lbl_88D45990;
extern u8 lbl_880CDC60[];
double fn_8819F5F0(void)
{
    if (lbl_88D45990 == g_ts4_script_constants.d58) {
        double d;
        const u8 *ord = lbl_880CDC60 + 8;
        int i = 0;
        do { ((u8 *)&d)[*--ord] = lbl_880CDC60[0x28 + i]; i++; } while (i < 8);
        lbl_88D45990 = d;
    }
    return lbl_88D45990;
}
