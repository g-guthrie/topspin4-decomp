#include <assert.h>
#include <string.h>
#include "../../src/xbox360/vmx_slot_access.c"
#include "../../src/xbox360/vmx_clear.c"
#include "../../src/xbox360/vmx_parameters.c"

int main(void)
{
    static const struct {
        void (*read)(const Vec *, Vec *);
        unsigned start, count;
    } reads[] = {
        {ts4_read_vec2_88439A98, 2, 1}, {ts4_read_vec3_8843A5C0, 3, 1},
        {ts4_read_vec3_8843EB78, 3, 1}, {ts4_read_vec3_8843FC98, 3, 1},
        {ts4_read_vec2_8844BEE8, 2, 1}, {ts4_copy_vec_pair_884779C8, 10, 2},
        {ts4_read_three_88476128, 2, 3}, {ts4_read_three_88476150, 6, 3},
        {ts4_read_three_884761B0, 11, 3}, {ts4_read_three_88482728, 2, 3},
        {ts4_read_three_88482750, 5, 3}
    };
    static const struct {
        void (*write)(Vec *, const Vec *);
        unsigned start, count;
    } writes[] = {
        {ts4_write_vec2_88440818, 2, 1}, {ts4_write_vec2_88442640, 2, 1},
        {ts4_write_vec1_8846A708, 1, 1}, {ts4_write_vec13_884754F0, 13, 1},
        {ts4_write_vec14_88475500, 14, 1}, {ts4_write_three_88476178, 11, 3},
        {ts4_write_four_8843D2D8, 2, 4}
    };
    Vec src[16], out[16], expected[16];
    VecRef ref = {{0}, src + 5};
    _Static_assert(sizeof(Vec) == 16, "vector stride");
    for (unsigned i = 0; i < 16; ++i)
        for (unsigned j = 0; j < 4; ++j)
            src[i].v[j] = (float)(i * 4 + j + 1);
    for (unsigned i = 0; i < sizeof reads / sizeof reads[0]; ++i) {
        memset(out, 0, sizeof out);
        memset(expected, 0, sizeof expected);
        memcpy(expected, src + reads[i].start, reads[i].count * sizeof(Vec));
        reads[i].read(src, out);
        assert(memcmp(out, expected, sizeof out) == 0);
    }
    for (unsigned i = 0; i < sizeof writes / sizeof writes[0]; ++i) {
        memset(out, 0, sizeof out);
        memset(expected, 0, sizeof expected);
        memcpy(expected + writes[i].start, src, writes[i].count * sizeof(Vec));
        writes[i].write(out, src);
        assert(memcmp(out, expected, sizeof out) == 0);
    }
    ts4_read_vec_ref_88464DA0(&ref, out);
    assert(!memcmp(out, src + 5, sizeof(Vec)));
    ts4_write_vec_pair_88478A80(out, src, src + 1);
    ts4_write_vec_pair_884E2170(out, src + 3, src + 4);
    assert(!memcmp(out + 2, src, 2 * sizeof(Vec)));
    assert(!memcmp(out + 6, src + 3, 2 * sizeof(Vec)));
    ts4_read_vec_pair_8854D710(src, out, out + 1);
    assert(!memcmp(out, src + 7, 2 * sizeof(Vec)));
    assert(ts4_copy_return_pair_8843A5D0(src, out) == out);
    assert(!memcmp(out, src + 2, 2 * sizeof(Vec)));

    memcpy(out, src, sizeof out);
    memcpy(expected, src, sizeof expected);
    ts4_clear_result_88439BE0(NULL, out);
    ts4_clear_result_88446B28(NULL, out + 1);
    ts4_clear_result_88446B38(NULL, out + 2);
    ts4_clear_result_88446AF0(NULL, NULL, out + 3);
    ts4_clear_pair_884BFFE0(out + 4);
    assert(ts4_clear_set_w_88446B88(src, out + 6) == out + 6);
    memset(expected, 0, 7 * sizeof(Vec));
    expected[6].v[3] = src[1].v[0];
    assert(memcmp(out, expected, sizeof out) == 0);
    Params2 pair = {0};
    Params3 triple = {0};
    ts4_set_params_884E5828(&pair, 1, 2, 77, src + 1, src);
    assert(pair.tag == 77 && pair.x == 1 && pair.y == 2);
    assert(!memcmp(pair.data + 6, src, 2 * sizeof(Vec)));
    ts4_set_params_884E4B98(&triple, 3, 1, 2, 99, src + 2, src, src + 1);
    assert(triple.tag == 99 && triple.x == 1 && triple.y == 2 && triple.z == 3);
    assert(!memcmp(triple.data + 6, src, 3 * sizeof(Vec)));
    ts4_pack_columns_884E5248(out, src, src + 2, src + 1, src + 3);
    assert(!memcmp(out + 6, src, 4 * sizeof(Vec)));
    ts4_set_transform_884E4038(out, src + 7, src);
    assert(!memcmp(out + 1, src, 4 * sizeof(Vec)));
    assert(!memcmp(out + 6, src + 7, sizeof(Vec)));
    return 0;
}
