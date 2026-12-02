/* nmo5 2026-12-02: still 2 off (same d/lo load tie as 8890E1C8: schedule takes the later-created load first, registers follow creation order); tried d read through a pointer local, v = d copy, lo/hi through a float pointer, hi loaded before lo: all 2. */
/* nearmiss: 2 off; the two loads after the first wrap call (wrapped d from the stack, r->lo) are scheduled in the opposite order. Route: LTCG, --context src/xbox360/pp1_pool_primer.c ONLY (adding the matched q5s_math_angle_wrap.c lets LTCG keep ref in volatile f2 instead of f31). Writing d back after the select (address-taken d) fixes the order but adds a stack store; ?: helpers, __fself helpers, C++ ref helpers, value-returning wrap helper, and perm_auto (213 candidates) do not. Odds improve once the engine angle class (wrap called from its ctor/assignment) is a shared ts4 type. */
typedef struct Q5sAngleRange { float lo; float hi; float ref; } Q5sAngleRange;
extern void ts4_angle_wrap_pi_8817B608(float *angle);
#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
#endif
static const float q5s_zero = 0.0f;
static __inline float q5s_sel(float c, float x, float y) { return __fself(c - q5s_zero, x, y); }
void fn_8890E238(const Q5sAngleRange *r, float *angle)
{
    float ref = r->ref;
    float d = *angle - ref;
    float lo, hi, v;
    ts4_angle_wrap_pi_8817B608(&d);
    lo = r->lo;
    hi = r->hi;
    v = q5s_sel(d - lo, d, lo);
    v = q5s_sel(v - hi, hi, v);
    *angle = v + ref;
    ts4_angle_wrap_pi_8817B608(angle);
}
