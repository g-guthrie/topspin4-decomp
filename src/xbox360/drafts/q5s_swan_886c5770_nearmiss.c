/* nearmiss: 6 off (LTCG /Oc, --auto-context); concrete blocker: load order of x->hi/x->lo. The game loads x->hi (+4)
 * before x->lo, which leaves the last fmadds as (xl, k) where ours is (k, xl). Tried: declaration order of xh/xl,
 * a struct temp copy of *x, inline expressions (breaks the pool, __pool@_0), perm_auto (240 s, no gain).
 * Improves the 33-off draft drafts/me_886C5770_nearmiss.c: the abs select is sel(d, d, -d) with __fself on a named
 * static zero, and the denominator select sel(-ad, 1.0f, d). Remaps a range: to = to.lo + (x - from.lo) * (to.hi -
 * to.lo) / (from.hi - from.lo), with the denominator replaced by 1 when from is empty. */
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
void fn_886C5770(const Range2 *from, const Range2 *x, Range2 *to)
{
    float lo = from->lo;
    float d = from->hi - lo;
    float xh = x->hi - lo;
    float xl = x->lo - lo;
    float tl = to->lo;
    float ad = sel(d, d, -d);
    float den = sel(-ad, 1.0f, d);
    float inv = __fres(den); float k;
    inv = ((1.0f - inv*den) + 1.0f) * inv;
    k = inv * (to->hi - tl);
    to->hi = xh * k + tl;
    to->lo = xl * k + tl;
}
