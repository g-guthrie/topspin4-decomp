/* q5s nmo7: clear bit `idx` of the owner's bit vector at +0x8 when the index is in range
 * (Swing_DLL.xex 0x888C15A0, /Oc). Sibling of 0x888C1368 (test) and 0x888C1400/0x888C14D0 (set/clear all).
 * Match notes (lever Y): size() is end() - begin() with by-value iterator copies and a const member
 * operator- taking const It &; the reference comes from ts4_bitvec_at_8817E150. */
typedef unsigned int u32;

struct Q5sNmo7WbcIt {
    u32 *word;
    u32 bit;
    u32 operator-(const Q5sNmo7WbcIt &o) const { return (u32)((word - o.word) * 32) - o.bit + bit; }
};
struct Q5sNmo7WbcRef {
    u32 *word;
    u32 mask;
};
struct Q5sNmo7WbcVec {
    Q5sNmo7WbcIt first;
    Q5sNmo7WbcIt last;
    Q5sNmo7WbcIt begin() const { return first; }
    Q5sNmo7WbcIt end() const { return last; }
    u32 size() const { return end() - begin(); }
};
struct Q5sNmo7WbcOwner {
    char pad_00[8];
    Q5sNmo7WbcVec bits;  /* +0x08 */
};
extern "C" Q5sNmo7WbcRef *ts4_bitvec_at_8817E150(Q5sNmo7WbcRef *out, Q5sNmo7WbcVec *v, u32 idx);
extern "C" void ts4_world_bits_clear_888C15A0(Q5sNmo7WbcOwner *self, u32 idx);

/* 0x888C15A0 */
void ts4_world_bits_clear_888C15A0(Q5sNmo7WbcOwner *self, u32 idx)
{
    if (idx < self->bits.size()) {
        Q5sNmo7WbcRef t;
        Q5sNmo7WbcRef *r = ts4_bitvec_at_8817E150(&t, &self->bits, idx);
        *r->word &= ~r->mask;
    }
}
