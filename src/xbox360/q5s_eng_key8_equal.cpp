/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): equality of two 8-word keys through their 64-bit fold hash
 * (eng subsystem, Q5S round 3). Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_key8_equal.json (C callers use the cxx alias ts4_key8_equal_882736E8).
 *
 * Only the member form matches: as a free function the two hash chains come out with the other operand
 * order (38-39 instructions off whatever the expression order), as `this` is numbered after the explicit
 * parameter (rule M1). Word 2 is not part of the hash.
 */
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#else
typedef unsigned long long u64;
#endif

struct Ts4Key8 {
    unsigned int w[8];
    u64 hash() const
    {
        u64 h = w[0];
        h = (h << 4) ^ w[1];
        h = (h << 5) ^ w[3];
        h = (h << 5) ^ w[4];
        h = (h << 6) ^ w[5];
        h = (h << 6) ^ w[6];
        h = (h << 10) ^ w[7];
        return h;
    }
    bool equals(const Ts4Key8 &o) const;
};

/* Swing_DLL.xex 0x882736E8 */
bool Ts4Key8::equals(const Ts4Key8 &o) const
{
    return hash() == o.hash();
}
