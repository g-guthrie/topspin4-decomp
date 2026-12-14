#include <cassert>
#include <initializer_list>
#include "../../src/xbox360/vmx_scaled_dispatch.cpp"

V __lvlx(const void *p, int offset)
{
    assert(offset == 0);
    return V{{*static_cast<const float *>(p), 0, 0, 0}};
}

V __vspltw(V a, int index)
{
    const float s = a.v[index];
    return V{{s, s, s, s}};
}

V __vmulfp(V a, V b)
{
    for (int i = 0; i < 4; ++i) a.v[i] *= b.v[i];
    return a;
}

struct Recorder : Body {
#define UNUSED_SLOT(i) void slot##i() override { assert(false); }
    UNUSED_SLOT(0) UNUSED_SLOT(1) UNUSED_SLOT(2) UNUSED_SLOT(3) UNUSED_SLOT(4)
    UNUSED_SLOT(5) UNUSED_SLOT(6) UNUSED_SLOT(7) UNUSED_SLOT(8) UNUSED_SLOT(9)
    UNUSED_SLOT(10) UNUSED_SLOT(11) UNUSED_SLOT(12) UNUSED_SLOT(13) UNUSED_SLOT(14)
    UNUSED_SLOT(15) UNUSED_SLOT(16) UNUSED_SLOT(17) UNUSED_SLOT(18)
#undef UNUSED_SLOT
    unsigned calls = 0;
    const V *where = nullptr;
    V value = {};

    void at_point(const V &v, const V *p) override
    {
        ++calls;
        where = p;
        value = v;
    }
    void angular(const V &v) override
    {
        ++calls;
        where = nullptr;
        value = v;
    }
};

int main()
{
    const V input = {{1, -2, 3, 4}}, point = {{2, 3, 4, 1}};
    for (auto apply : {ts4_scaled_at_point_88479368, ts4_scaled_at_point_8847ACA0,
                       ts4_scaled_at_point_88485C98}) {
        Recorder r;
        apply(&r, -2, &input, &point);
        assert(r.calls == 1 && r.where == &point);
        for (int i = 0; i < 4; ++i) assert(r.value.v[i] == -2 * input.v[i]);
    }
    for (auto apply : {ts4_scaled_angular_884793C0, ts4_scaled_angular_8847ACF8,
                       ts4_scaled_angular_88485CF0}) {
        Recorder r;
        r.where = &point;
        apply(&r, 0.5f, &input);
        assert(r.calls == 1 && !r.where);
        for (int i = 0; i < 4; ++i) assert(r.value.v[i] == input.v[i] / 2);
    }
}
