/*
 * Top Spin 4 (Swing_DLL.xex): swing-animation range helpers (q5s round 7, subsystem swan).
 * LTCG route (fn_check_ltcg.py, /Oc, pool primer context).
 */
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
typedef struct Ts4SwanRange2 { float lo, hi; } Ts4SwanRange2;
static __inline float ts4_swan_sel(float c, float x, float y) { return __fself(c - kZero, x, y); }

/* 0x886C5820: map the point p into the unit range of r, out = (p - lo) / (hi - lo); an empty range divides
 * by 1 (__fself abs + select, then __fres with one Newton step). Sister of 0x886C5770. */
void ts4_swan_range_normalize_886C5820(const Ts4SwanRange2 *r, const Ts4SwanRange2 *p, Ts4SwanRange2 *out)
{
    float lo = r->lo;
    float d = r->hi - lo;
    float ad = ts4_swan_sel(d, d, -d);
    float den = ts4_swan_sel(-ad, 1.0f, d);
    float inv = __fres(den);
    inv = ((1.0f - inv * den) + 1.0f) * inv;
    {
        float xh = p->hi - lo;
        float xl = p->lo - lo;
        float nh = xh * inv;
        float nl = xl * inv;
        out->lo = nl;
        out->hi = nh;
    }
}
