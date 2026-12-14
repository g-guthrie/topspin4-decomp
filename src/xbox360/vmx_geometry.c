#include "vx1_vector.h"
typedef __vector4 V;
extern const float lbl_88001978;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif

INL V rotate3(const V *m, V v)
{
    V x = __vmulfp(m[0], __vspltw(v, 0));
    V xy = __vmaddfp(m[1], __vspltw(v, 1), x);
    return __vmaddfp(m[2], __vspltw(v, 2), xy);
}

void ts4_transform_point_88420E00(V *out, const V *m, const V *v)
{
    *out = __vaddfp(rotate3(m, *v), m[3]);
}

void ts4_rotate_88420E98(V *out, const V *m, const V *v)
{
    *out = rotate3(m, *v);
}

void ts4_rotate_88420ED0(V *out, const V *m, const V *v)
{
    *out = rotate3(m, *v);
}

INL void subtract_column(V *dest, const V *src)
{
    *dest = __vsubfp(*dest, *src);
}

void ts4_subtract_basis_88425AB0(V *m, const V *rhs)
{
    subtract_column(m, rhs);
    subtract_column(m + 1, rhs + 1);
    subtract_column(m + 2, rhs + 2);
}

void ts4_add_scaled_88475510(V *p, const V *delta)
{
    p[13] = __vmaddfp(*delta, __vspltw(p[12], 3), p[13]);
}

float ts4_distance_sq4_88485910(const V *a, const V *b)
{
    float x;
    V d = __vsubfp(*a, *b);
    __stvewx(__vmsum4fp(d, d), &x, 0);
    return x;
}

void ts4_projection_885344A0(V *out, const V *a, const V *b, const V *axis, V *copy)
{
    V d = __vsubfp(*a, *b);
    V n = *axis;
    *copy = n;
    *out = __vmsum3fp(n, d);
}

INL V midpoint(const V *p)
{
    V sum = __vaddfp(p[2], p[3]);
    return __vmulfp(sum, __vspltw(__lvlx(&lbl_88001978, 0), 0));
}

void ts4_midpoint_8843A590(const V *p, V *out)
{
    *out = midpoint(p);
}

void ts4_midpoint_8843FC68(const V *p, V *out)
{
    *out = midpoint(p);
}

extern const V lbl_8803E660;
void ts4_transform_inverse_88420E48(V *out, const V *m, const V *v)
{
    V d = __vsubfp(*v, m[3]);
    V y = __vmsum3fp(m[1], d);
    V z = __vmsum3fp(m[2], d);
    V x = __vmsum3fp(m[0], d);
    *out = __vmrghw(__vmrghw(x, z), __vmrghw(y, lbl_8803E660));
}

/* Keep the intermediate store. The second add re-reads the fourth
 * vector, which matters when the output aliases it. */
extern const float lbl_88001974;
void ts4_weighted_average_8844BEF8(const V *p, V *out)
{
    *out = __vaddfp(p[2], p[3]);
    *out = __vmulfp(__vaddfp(*out, p[3]), __vspltw(__lvlx(&lbl_88001974, 0), 0));
}

INL void add_column(V *dest, const V *src)
{
    *dest = __vaddfp(*dest, *src);
}

void ts4_add_basis_88425A68(V *m, const V *rhs)
{
    add_column(m, rhs);
    add_column(m + 1, rhs + 1);
    add_column(m + 2, rhs + 2);
}

extern const V lbl_8803E670;
INL void affine_columns(V *out, const V *in)
{
    V zero = __vspltisw(0);
    out[0] = __vrlimi(in[0], zero, 1, 0);
    out[1] = __vrlimi(in[1], zero, 1, 0);
    out[2] = __vrlimi(in[2], zero, 1, 0);
    out[3] = __vrlimi(in[3], lbl_8803E670, 1, 0);
}

void ts4_export_affine_8841C7D8(const V *src, V *out)
{
    affine_columns(out, src);
}

void ts4_import_affine_8841C828(V *out, const V *src)
{
    affine_columns(out, src);
}

INL void accumulate(V *p, float scale, const V *delta)
{
    V step = __vmulfp(*delta, __vspltw(__lvlx(&scale, 0), 0));
    p[13] = __vmaddfp(step, __vspltw(p[12], 3), p[13]);
}

void ts4_scaled_delta_88479330(V *p, float scale, const V *delta)
{
    accumulate(p, scale, delta);
}

void ts4_scaled_delta_8847AC68(V *p, float scale, const V *delta)
{
    accumulate(p, scale, delta);
}

void ts4_scaled_delta_88485C60(V *p, float scale, const V *delta)
{
    accumulate(p, scale, delta);
}

INL void length_sq(const V *v, float *out)
{
    __stvewx(__vmsum3fp(*v, *v), out, 0);
}

float ts4_scaled_length_sq_88496A60(const V *p, float scale)
{
    float a, b;
    length_sq(p + 13, &a);
    length_sq(p + 14, &b);
    return a + (b * scale) * scale;
}
