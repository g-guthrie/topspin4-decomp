/* Swing_DLL.xex 0x88928650: compare two 12-byte data keys {sink, limit, q} (passed by value) by the first key's
 * value type (sink virtual slot 17) and, when "equal" == want, add the 28-byte record {rec (24 bytes), flag = 1}
 * to the span unless ts4_rec28_find already finds it. Type 9: 32-bit hash (ts4_xdata_get_u32); 4: crc32 of the
 * string from virtual slot 20 (mode 1), b first; 1: bool; 2: signed int32; 8: u32. Other types never compare equal.
 *
 * Codegen notes (LTCG, /Oc):
 * - The sink calls must be real C++ virtual calls: the C form `p->vt->type(p, &a, a.limit)` loads a.p and
 *   a.limit ahead of the home-slot spills (8 off in the prologue).
 * - ts4_rec28_find_881717A0 is an STLport std::find instance, i.e. a COMDAT. It has to be visible as an `inline`
 *   definition: with the ordinary external definition (q5s_cont_r8_rec28_find.c) in the link the caller keeps
 *   `last` in volatile r7 across the call; with no body the record copy is scheduled differently. The inline
 *   copy below gives the target's r31 and store order. So this file is linked without q5s_cont_r8_rec28_find.c.
 * - get_bool is declared u32 here and truncated at each use (clrlwi right after each call). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2dKcSink Q5f2dKcSink;
typedef struct Q5f2dKcKey { Q5f2dKcSink *p; u32 limit; int q; } Q5f2dKcKey;
struct Q5f2dKcSink {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual int type(Q5f2dKcKey *k, u32 limit);
    virtual void s18(); virtual void s19();
    virtual const char *str(Q5f2dKcKey *k, u32 limit, int mode);
};
typedef struct Q5f2dKcHash { u32 v; } Q5f2dKcHash;
typedef struct Q5f2dKcRec24 { Q5f2dKcKey a; Q5f2dKcKey b; } Q5f2dKcRec24;
typedef struct Q5f2dKcRec28 { Q5f2dKcRec24 k; u8 flag; } Q5f2dKcRec28;
typedef struct Q5f2dKcSpan28 { Q5f2dKcRec28 *first; Q5f2dKcRec28 *last; Q5f2dKcRec28 *end; } Q5f2dKcSpan28;
extern "C" {
extern u32 ts4_gp0_xdata_get_bool_88163C60(Q5f2dKcKey *k);
extern int ts4_gp0_xdata_get_int32_88163D18(Q5f2dKcKey *k);
extern u32 ts4_if_get_u32_off0_8816CE90(Q5f2dKcKey *k);
extern void ts4_xdata_get_u32_88169350(Q5f2dKcHash *out, Q5f2dKcKey *k);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
static __inline u8 q5f2d_kc_rec_eq(const Q5f2dKcRec28 *x, const Q5f2dKcRec28 *y)
{
    return x->k.a.limit == y->k.a.limit && (u32)x->k.a.q == (u32)y->k.a.q;
}
inline Q5f2dKcRec28 *ts4_rec28_find_881717A0(Q5f2dKcRec28 *first, Q5f2dKcRec28 *last, const Q5f2dKcRec28 *val)
{
    int trip = (int)(last - first) >> 2;
    for (; trip > 0; --trip) {
        if (q5f2d_kc_rec_eq(val, first)) return first;
        ++first;
        if (q5f2d_kc_rec_eq(val, first)) return first;
        ++first;
        if (q5f2d_kc_rec_eq(val, first)) return first;
        ++first;
        if (q5f2d_kc_rec_eq(val, first)) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (q5f2d_kc_rec_eq(val, first)) return first;
        ++first;
    case 2:
        if (q5f2d_kc_rec_eq(val, first)) return first;
        ++first;
    case 1:
        if (q5f2d_kc_rec_eq(val, first)) return first;
    case 0:
    default:
        return last;
    }
}
extern void ts4_span28_append(Q5f2dKcSpan28 *v, const Q5f2dKcRec28 *r);

void ts4_glue_key_equal_collect_88928650(Q5f2dKcKey a, Q5f2dKcKey b, const Q5f2dKcRec24 *key, Q5f2dKcSpan28 *out, u8 want)
{
    u8 eq = 0;
    switch (a.p->type(&a, a.limit)) {
    case 9: {
        Q5f2dKcHash hb, ha;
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
        Q5f2dKcRec28 r;
        Q5f2dKcRec28 *last;
        r.k.a = key->a;
        r.k.b = key->b;
        r.flag = 1;
        last = out->last;
        if (ts4_rec28_find_881717A0(out->first, last, &r) == last)
            ts4_span28_append(out, &r);
    }
}
}
