/* nearmiss: 14 off (all register numbering plus one extra mr); blocker: the target loads the bit-field byte
 * straight into r11 (no copy) and keeps period in r9; every form tried loads it into r9 and copies it to r11.
 * Facts found: the 7-bit count is declared BEFORE the 1-bit flag (first bit-field takes the high bits);
 * a `char` period gives the target's `clrlwi r9,r9,24; addi r9,r9,0xff` on the reload path (19 off, size 0x58
 * on /Oc; 8 off on the plain route with /O1). Tried: early returns, nested ifs, result local, inline
 * decrement helper, u32/u16 bit-field containers, C and C++. */
typedef unsigned char u8;
struct Ts4RendRepeat {
    char pad_0000[0xA0];
    u8 period;          /* +0xA0 */
    u8 remaining : 7;   /* +0xA1 bits 1..7 */
    u8 flag : 1;        /* +0xA1 bit 0 */
};
/* 0x886ED6D8: count the repeat counter down; 1 while it runs; on 0 reload it with period-1 and return 0
 * (always 0 for period 1). */
extern "C" int ts4_rend_repeat_tick_886ED6D8(Ts4RendRepeat *self)
{
    if (self->period == 1) return 0;
    if (self->remaining != 0) { self->remaining--; return 1; }
    self->remaining = self->period - 1;
    return 0;
}
