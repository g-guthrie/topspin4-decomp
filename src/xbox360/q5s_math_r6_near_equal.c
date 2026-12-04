/* 0x88188548: true when |a[i] - b[i]| < eps for all four lanes. */
#ifdef _MSC_VER
float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float a, float b) { return c >= 0.0f ? a : b; }
#endif
static const float kZero = 0.0f;
static __inline float q_absd(float a, float b) { float d = a - b; return __fself(d - kZero, d, -d); }
unsigned char ts4_vec4_near_equal_88188548(const float *a, const float *b, float eps)
{
    return q_absd(a[0], b[0]) < eps && q_absd(a[1], b[1]) < eps && q_absd(a[2], b[2]) < eps &&
           q_absd(a[3], b[3]) < eps;
}
