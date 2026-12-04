/* 0x888C1368: is bit `idx` of the bit vector at +0x8 set (0 when the index is out of range).
 * The size is taken from by-value copies of the two bit iterators, as std::vector<bool>::size()
 * does. Plain route, C++. */
typedef unsigned int u32;

struct Q5sWorldBitTest_It {
    u32 *word;
    u32 bit;
    u32 operator-(const Q5sWorldBitTest_It &o) const { return (u32)((word - o.word) * 32) - o.bit + bit; }
};
struct Q5sWorldBitTest_Ref {
    u32 *word;
    u32 mask;
};
struct Q5sWorldBitTest_Vec {
    Q5sWorldBitTest_It first;
    Q5sWorldBitTest_It last;
    Q5sWorldBitTest_It begin() const { return first; }
    Q5sWorldBitTest_It end() const { return last; }
    u32 size() const { return end() - begin(); }
};
struct Q5sWorldBitTest_Owner {
    char pad_00[8];
    Q5sWorldBitTest_Vec bits;  /* +0x08 */
};
extern "C" Q5sWorldBitTest_Ref *ts4_bitvec_at_8817E150(Q5sWorldBitTest_Ref *out, Q5sWorldBitTest_Vec *v, u32 idx);
extern "C" bool ts4_world_bits_test_888C1368(Q5sWorldBitTest_Owner *self, u32 idx);

bool ts4_world_bits_test_888C1368(Q5sWorldBitTest_Owner *self, u32 idx)
{
    if (idx < self->bits.size()) {
        Q5sWorldBitTest_Ref t;
        Q5sWorldBitTest_Ref *r = ts4_bitvec_at_8817E150(&t, &self->bits, idx);
        return (*r->word & r->mask) != 0;
    }
    return false;
}
