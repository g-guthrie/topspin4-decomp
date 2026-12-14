/* Scalar models for the lanes consumed in these tests. Integer-valued
 * cases avoid dependence on target floating-point rounding modes. */
#include <assert.h>
#include "../../src/xbox360/vmx_geometry.c"
#include "../../src/xbox360/vmx_impulse.c"

const float lbl_88001978 = 0.5f;
const float lbl_88001974 = 1.0f / 3.0f;
const V lbl_8803E660 = {{0}};
const V lbl_8803E670 = {{1, 1, 1, 1}};

V __vspltisw(int value)
{
    assert(value == 0);
    return (V){{0}};
}

V __vrlimi(V a, V b, int mask, int rot)
{
    assert(mask == 1 && rot == 0);
    a.v[3] = b.v[3];
    return a;
}

#define BINARY(name, op)                    \
    V name(V a, V b)                        \
    {                                       \
        for (int i = 0; i < 4; ++i)         \
            a.v[i] = a.v[i] op b.v[i];      \
        return a;                           \
    }

BINARY(__vaddfp, +)
BINARY(__vsubfp, -)
BINARY(__vmulfp, *)

V __vmaddfp(V a, V b, V c) { return __vaddfp(__vmulfp(a, b), c); }
V __vspltw(V a, int lane)
{
    float x = a.v[lane];
    return (V){{x, x, x, x}};
}
V __vpermwi(V a, int imm)
{
    V result;
    for (unsigned i = 0; i < 4; ++i)
        result.v[i] = a.v[(imm >> (6 - 2 * i)) & 3];
    return result;
}

V __vmrghw(V a, V b) { return (V){{a.v[0], b.v[0], a.v[1], b.v[1]}}; }
V __lvlx(const void *p, int off)
{
    assert(off == 0);
    return (V){{*(const float *)p, 0, 0, 0}};
}
void __stvewx(V a, void *p, int off)
{
    assert(off == 0);
    *(float *)p = a.v[0];
}
static V dot(V a, V b, int lanes)
{
    V s = {{0}};
    for (int i = 0; i < lanes; ++i)
        s.v[0] += a.v[i] * b.v[i];
    return __vspltw(s, 0);
}
V __vmsum3fp(V a, V b) { return dot(a, b, 3); }
V __vmsum4fp(V a, V b) { return dot(a, b, 4); }

static void check(V a, float x, float y, float z, float w)
{
    assert(a.v[0] == x && a.v[1] == y && a.v[2] == z && a.v[3] == w);
}

static void check_impulses(void)
{
    V body[15] = {0};
    V impulse = {{0, 2, 0, 0}}, point = {{5, 2, 3, 0}};
    body[6] = (V){{1, 2, 3, 0}};
    body[12] = (V){{2, 3, 5, 0.5f}};
    ts4_point_impulse_8847ABE0(body, &impulse, &point);
    check(body[13], 0, 1, 0, 0);
    check(body[14], 0, 0, 40, 0);

    /* The first store changes the aliased impulse from 1 to 1.5. */
    ts4_point_impulse_88485BD8(body, body + 13, &point);
    check(body[13], 0, 1.5f, 0, 0);
    check(body[14], 0, 0, 70, 0);

    body[1] = (V){{0, 1, 0, 0}};
    body[2] = (V){{-1, 0, 0, 0}};
    body[3] = (V){{0, 0, 1, 0}};
    impulse = (V){{1, 2, 3, 7}};
    ts4_angular_impulse_884794E0(body, &impulse);
    check(body[14], 3, 4, 85, 0);
    check(body[13], 0, 1.5f, 0, 0);
}

int main(void)
{
    V m[4] = {{{0, 1, 0, 0}}, {{-1, 0, 0, 0}}, {{0, 0, 1, 0}}, {{7, 8, 9, 1}}};
    V p = {{2, 3, 4, 7}}, t, r;
    ts4_transform_point_88420E00(&t, m, &p);
    check(t, 4, 10, 13, 1);
    ts4_transform_inverse_88420E48(&r, m, &t);
    check(r, 2, 3, 4, 0);
    ts4_rotate_88420E98(&r, m, &p);
    check(r, -3, 2, 4, 0);
    ts4_rotate_88420ED0(&r, m, &r);
    check(r, -2, -3, 4, 0);
    assert(ts4_distance_sq4_88485910(&p, &r) == 101);
    ts4_projection_885344A0(&t, &p, &r, &p, &r);
    check(t, 26, 26, 26, 26);
    check(r, 2, 3, 4, 7);

    V data[15] = {0};
    data[12].v[3] = 2;
    data[13] = p;
    ts4_add_scaled_88475510(data, &p);
    check(data[13], 6, 9, 12, 21);
    data[2] = (V){{0, 3, 6, 9}};
    data[3] = (V){{3, 6, 9, 12}};
    ts4_midpoint_8843A590(data, &t);
    ts4_midpoint_8843FC68(data, &r);
    check(t, 1.5f, 4.5f, 7.5f, 10.5f);
    check(r, 1.5f, 4.5f, 7.5f, 10.5f);
    ts4_weighted_average_8844BEF8(data, &t);
    check(t, 2, 5, 8, 11);
    ts4_weighted_average_8844BEF8(data, data + 3);
    check(data[3], 2, 6, 10, 14);
    ts4_subtract_basis_88425AB0(m, data);
    check(m[2], 0, -3, -5, -9);
    check(m[3], 7, 8, 9, 1);
    ts4_add_basis_88425A68(m, data);
    check(m[2], 0, 0, 1, 0);
    check(m[3], 7, 8, 9, 1);

    V affine[4];
    for (int i = 0; i < 4; ++i) m[i].v[3] = 9;
    ts4_export_affine_8841C7D8(m, affine);
    ts4_import_affine_8841C828(m, m);
    for (int i = 0; i < 4; ++i) {
        check(affine[i], m[i].v[0], m[i].v[1], m[i].v[2], i == 3);
        assert(m[i].v[3] == (i == 3));
    }

    ts4_scaled_delta_88479330(data, 0.5f, &p);
    check(data[13], 8, 12, 16, 28);
    ts4_scaled_delta_8847AC68(data, -1, &p);
    check(data[13], 4, 6, 8, 14);
    ts4_scaled_delta_88485C60(data, -0.5f, &p);
    check(data[13], 2, 3, 4, 7);
    data[14] = (V){{3, 0, 4, 12}};
    assert(ts4_scaled_length_sq_88496A60(data, -2) == 129);
    check_impulses();
    return 0;
}
