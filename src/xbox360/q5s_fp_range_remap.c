/* 0x886C5770: remaps x from range `from` into range `to`:
 * to = to.lo + (x - from.lo) * (to.hi - to.lo) / (from.hi - from.lo), with the denominator replaced by 1 when
 * from is empty (__fself abs + select, then __fres with one Newton step).
 * Operand order (docs/agents/fp-operand-order.md rules B/C): xl is defined after k so the last fmadds is (xl,k);
 * storing to->lo before to->hi in source makes the scheduler load x->hi first as the game does. */
#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
extern float __fres(float);
#pragma intrinsic(__fres)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
static float __fres(float x) { return 1.0f / x; }
#endif
static const float kZero = 0.0f;
typedef struct Range2 { float lo, hi; } Range2;
static __inline float sel(float c, float x, float y) { return __fself(c - kZero, x, y); }
void ts4_range_remap_886C5770(const Range2 *from, const Range2 *x, Range2 *to)
{
    float lo = from->lo;
    float d = from->hi - lo;
    float xh, xl;
    float tl = to->lo;
    float ad = sel(d, d, -d);
    float den = sel(-ad, 1.0f, d);
    float inv = __fres(den); float k;
    inv = ((1.0f - inv*den) + 1.0f) * inv;
    k = inv * (to->hi - tl);
    xl = x->lo - lo;
    xh = x->hi - lo;
    { float nh = xh * k + tl; float nl = xl * k + tl; to->lo = nl; to->hi = nh; }
}
