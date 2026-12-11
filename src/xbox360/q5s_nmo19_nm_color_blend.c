/* Swing_DLL.xex 0x8821CB10 (size 0xc8): weighted blend of two packed colours.
 * Each of the three low bytes (bits 16-23, 8-15, 0-7) of a and b is converted
 * to float, and the byte channel becomes (u8)(a_c * wa + b_c * wb). The result
 * byte above them (bits 24-31) is zero. r3 (self) is not read.
 * Matching notes: convert each channel as a signed or u8 value (`(u8)(x >> s)`
 * or `(float)(int)(...)`). `(float)((x >> s) & 0xFF)` on a u32 gives the same
 * instructions with different register numbers (19 off).
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_color_blend.c
 *        ts4_color_blend_rgb_8821CB10=0x8821CB10 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned char u8;

u32 ts4_color_blend_rgb_8821CB10(void *self, u32 a, float wa, u32 b, float wb)
{
    u8 c2 = (u8)((u8)(a >> 16) * wa + (u8)(b >> 16) * wb);
    u8 c1 = (u8)((u8)(a >> 8) * wa + (u8)(b >> 8) * wb);
    u8 c0 = (u8)((u8)(a) * wa + (u8)(b) * wb);
    (void)self;
    return ((((u32)c2 << 8) | c1) << 8) | c0;
}
