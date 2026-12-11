/*
 * 0x881D8ED8: extent of a composition entry, returned by value (hidden result pointer in r3). The entry's
 * short index (+8) selects a 0x2c-byte record in the owner's table (+0x2c); the result is the absolute
 * per-axis span |hi - lo| of its x/y/z ranges (+4/+8, +0xc/+0x10, +0x14/+0x18). fn_ name kept: other
 * sources (q5s_nmo28_nm_comp_timeline.c) call fn_881D8ED8.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_comp_entry_extent.c
 *          fn_881D8ED8=0x881D8ED8 --flags /Oc --context src/xbox360/pp1_pool_primer.c   -> MATCH (ltcg)
 * Shape: abs is `__fself(d - kZero, d, -d)` with a named file-scope static zero (the target's
 * g_ts4_event_value reloc is accepted), and the pool primer context places the {+1,-1} table. All three
 * spans and all three selects are computed into locals before the stores; writing each store directly
 * interleaves them (50 off).
 */
#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
#endif
typedef struct Q5sNmo29BxEnt { float f0, x0, x1, y0, y1, z0, z1; float pad[4]; } Q5sNmo29BxEnt;
typedef struct Q5sNmo29BxSet { char pad[0x2c]; Q5sNmo29BxEnt *ents; } Q5sNmo29BxSet;
typedef struct Q5sNmo29BxKey { int pad0, pad4; short idx; } Q5sNmo29BxKey;
typedef struct Q5sNmo29BxSpan { float x, y, z; } Q5sNmo29BxSpan;
static const float q5s_nmo29_bx_zero = 0.0f;
static __inline float q5s_nmo29_bx_abs(float d) { return __fself(d - q5s_nmo29_bx_zero, d, -d); }

Q5sNmo29BxSpan fn_881D8ED8(Q5sNmo29BxSet *s, Q5sNmo29BxKey *k)
{
    Q5sNmo29BxSpan r;
    Q5sNmo29BxEnt *e = &s->ents[k->idx];
    float dx = e->x1 - e->x0, dy = e->y1 - e->y0, dz = e->z1 - e->z0;
    float ax = q5s_nmo29_bx_abs(dx), ay = q5s_nmo29_bx_abs(dy), az = q5s_nmo29_bx_abs(dz);
    r.x = ax; r.y = ay; r.z = az;
    return r;
}
