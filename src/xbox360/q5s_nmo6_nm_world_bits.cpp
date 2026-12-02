/* nmo6 2026-12-02: from drafts/q5s_world_888c1400_nearmiss.cpp (5 off each). Matched with an iterator class that has a
 * user copy constructor copying its base (one ld/std per copy), begin()/end() returning by value and a const member
 * operator-(const It &): size() { return end() - begin(); } stages last at 0x50 and first at 0x58 in both the loop
 * head and the rotated loop tail as the target does.
 * World bit set: set / clear every bit of the bit vector at +0x8 (Swing_DLL.xex). */
typedef unsigned int u32;

struct Q5sNmo6WbBase {
    u32 *word;
    u32 bit;
};
struct Q5sNmo6WbIt : Q5sNmo6WbBase {
    Q5sNmo6WbIt() {}
    Q5sNmo6WbIt(const Q5sNmo6WbIt &o) : Q5sNmo6WbBase(o) {}
    int operator-(const Q5sNmo6WbIt &b) const { return (int)(word - b.word) * 32 - b.bit + bit; }
};
/* Proxy reference to one bit: the word holding it and the bit mask. */
struct Q5sNmo6WbRef {
    u32 *word;
    u32 mask;
};
struct Q5sNmo6WbVec {
    Q5sNmo6WbIt first;
    Q5sNmo6WbIt last;
    Q5sNmo6WbIt begin() const { return first; }
    Q5sNmo6WbIt end() const { return last; }
    u32 size() const { return end() - begin(); }
};
struct Q5sNmo6WbOwner {
    char pad00[8];
    Q5sNmo6WbVec bits; /* +0x08 */
};

extern "C" {
Q5sNmo6WbRef *ts4_bitvec_at_8817E150(Q5sNmo6WbRef *out, Q5sNmo6WbVec *v, u32 idx);
void ts4_world_bits_set_all_888C1400(Q5sNmo6WbOwner *self);
void ts4_world_bits_clear_all_888C14D0(Q5sNmo6WbOwner *self);
}

/* 0x888C1400 */
void ts4_world_bits_set_all_888C1400(Q5sNmo6WbOwner *self)
{
    for (u32 i = 0; i < self->bits.size(); i++) {
        Q5sNmo6WbRef t;
        Q5sNmo6WbRef *r = ts4_bitvec_at_8817E150(&t, &self->bits, i);
        *r->word |= r->mask;
    }
}

/* 0x888C14D0 */
void ts4_world_bits_clear_all_888C14D0(Q5sNmo6WbOwner *self)
{
    for (u32 i = 0; i < self->bits.size(); i++) {
        Q5sNmo6WbRef t;
        Q5sNmo6WbRef *r = ts4_bitvec_at_8817E150(&t, &self->bits, i);
        *r->word &= ~r->mask;
    }
}
