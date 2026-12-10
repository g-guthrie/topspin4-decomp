/* Swing_DLL.xex 0x88928830: second instance of the key-equal collector (same code shape as 0x88928650 in
 * q5f2d_glue_key_equal_collect.cpp, a separate non-folded copy). Compares two data keys passed by value by the
 * first key's value type (sink virtual slot 17) and, when "equal" == want, adds the 28-byte record
 * {rec (24 bytes), flag = 1} to the span unless ts4_rec28_find already finds it.
 * Type 9: 32-bit hash; 4: crc32 of the string from virtual slot 20 (mode 1), b first; 1: bool; 2: int32; 8: u32.
 *
 * Route: LTCG /Oc. As for the sibling, the sink calls must be real C++ virtual calls and
 * ts4_rec28_find_881717A0 must be visible as an inline definition (see the notes in the q5f2d file). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iKdSink Q5f2iKdSink;
typedef struct Q5f2iKdKey { Q5f2iKdSink *p; u32 limit; int q; } Q5f2iKdKey;
struct Q5f2iKdSink {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual int type(Q5f2iKdKey *k, u32 limit);
    virtual void s18(); virtual void s19();
    virtual const char *str(Q5f2iKdKey *k, u32 limit, int mode);
};
typedef struct Q5f2iKdHash { u32 v; } Q5f2iKdHash;
typedef struct Q5f2iKdRec24 { Q5f2iKdKey a; Q5f2iKdKey b; } Q5f2iKdRec24;
typedef struct Q5f2iKdRec28 { Q5f2iKdRec24 k; u8 flag; } Q5f2iKdRec28;
typedef struct Q5f2iKdSpan28 { Q5f2iKdRec28 *first; Q5f2iKdRec28 *last; Q5f2iKdRec28 *end; } Q5f2iKdSpan28;
extern "C" {
extern u32 ts4_gp0_xdata_get_bool_88163C60(Q5f2iKdKey *k);
extern int ts4_gp0_xdata_get_int32_88163D18(Q5f2iKdKey *k);
extern u32 ts4_if_get_u32_off0_8816CE90(Q5f2iKdKey *k);
extern void ts4_xdata_get_u32_88169350(Q5f2iKdHash *out, Q5f2iKdKey *k);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
static __inline u8 q5f2i_kd_rec_eq(const Q5f2iKdRec28 *x, const Q5f2iKdRec28 *y)
{
    return x->k.a.limit == y->k.a.limit && (u32)x->k.a.q == (u32)y->k.a.q;
}
inline Q5f2iKdRec28 *ts4_rec28_find_881717A0(Q5f2iKdRec28 *first, Q5f2iKdRec28 *last, const Q5f2iKdRec28 *val)
{
    int trip = (int)(last - first) >> 2;
    for (; trip > 0; --trip) {
        if (q5f2i_kd_rec_eq(val, first)) return first;
        ++first;
        if (q5f2i_kd_rec_eq(val, first)) return first;
        ++first;
        if (q5f2i_kd_rec_eq(val, first)) return first;
        ++first;
        if (q5f2i_kd_rec_eq(val, first)) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (q5f2i_kd_rec_eq(val, first)) return first;
        ++first;
    case 2:
        if (q5f2i_kd_rec_eq(val, first)) return first;
        ++first;
    case 1:
        if (q5f2i_kd_rec_eq(val, first)) return first;
    case 0:
    default:
        return last;
    }
}
extern void ts4_span28_append(Q5f2iKdSpan28 *v, const Q5f2iKdRec28 *r);

void ts4_glue_key_equal_collect_88928830(Q5f2iKdKey a, Q5f2iKdKey b, const Q5f2iKdRec24 *key, Q5f2iKdSpan28 *out, u8 want)
{
    u8 eq = 0;
    switch (a.p->type(&a, a.limit)) {
    case 9: {
        Q5f2iKdHash hb, ha;
        ts4_xdata_get_u32_88169350(&hb, &b);
        ts4_xdata_get_u32_88169350(&ha, &a);
        if (ha.v == hb.v) eq = 1;
        break;
    }
    case 4: {
        u32 cb = ts4_crc32_cstr_seed_88608590(0, b.p->str(&b, b.limit, 1));
        if (ts4_crc32_cstr_seed_88608590(0, a.p->str(&a, a.limit, 1)) == cb) eq = 1;
        break;
    }
    case 1: {
        u8 va = (u8)ts4_gp0_xdata_get_bool_88163C60(&a);
        if (va == (u8)ts4_gp0_xdata_get_bool_88163C60(&b)) eq = 1;
        break;
    }
    case 2: {
        int va = ts4_gp0_xdata_get_int32_88163D18(&a);
        if (va == ts4_gp0_xdata_get_int32_88163D18(&b)) eq = 1;
        break;
    }
    case 8: {
        u32 va = ts4_if_get_u32_off0_8816CE90(&a);
        if (va == ts4_if_get_u32_off0_8816CE90(&b)) eq = 1;
        break;
    }
    }
    if (eq == want) {
        Q5f2iKdRec28 r;
        Q5f2iKdRec28 *last;
        r.k.a = key->a;
        r.k.b = key->b;
        r.flag = 1;
        last = out->last;
        if (ts4_rec28_find_881717A0(out->first, last, &r) == last)
            ts4_span28_append(out, &r);
    }
}
}
