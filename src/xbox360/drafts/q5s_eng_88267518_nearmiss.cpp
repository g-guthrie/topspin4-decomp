/* nearmiss: 66 off; prologue and size close; the two 5-word array copies (EngWords5 operator= loops) are emitted with a strength-reduced (src - dest) offset IV (subf) where the target hoists value+0x44/+0x58 as separate lwzu/stwu pointers; same open blocker as matching-tips "5-word copy kept as lwzu/stwu bdnz loop". */
/* 0x88267518: std::fill over 0x84-byte polymorphic records: assign *value to every element of [first, last).
 * The implicit operator= skips the vtable words (record +0x0, embedded four-float block +0x8). */
typedef unsigned int u32;
typedef unsigned char u8;

struct EngQuad {
    virtual void eng_quad_v0();
    float v[4];
    EngQuad &operator=(const EngQuad &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
        v[2] = o.v[2];
        v[3] = o.v[3];
        return *this;
    }
};

struct EngWord {
    u32 v;
    EngWord &operator=(const EngWord &o)
    {
        v = o.v;
        return *this;
    }
};

struct EngWords5 {
    u32 v[5];
    EngWords5 &operator=(const EngWords5 &o)
    {
        u32 *d = v - 1;
        const u32 *s = o.v - 1;
        for (int i = 5; 0 < i; --i) *++d = *++s;
        return *this;
    }
};

struct EngRec84 {
    virtual void eng_rec84_v0();
    u32 k4;
    EngQuad quad;
    float f1c[5];
    u32 w30[5];
    EngWords5 a44;
    EngWords5 a58;
    u32 k6c;
    float f70;
    u32 k74;
    u32 k78;
    u32 k7c;
    u8 b80;
};

extern "C" void ts4_rec84_fill_88267518(EngRec84 *first, EngRec84 *last, const EngRec84 &value)
{
    for (; first != last; ++first) *first = value;
}
