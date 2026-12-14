#include <assert.h>
#include <stdlib.h>
#include "../../src/loader/transform_xy_830E8D68.c"

/* Only the XY transform is exercised here. */
Vec __vspltisw(int imm) { (void)imm; abort(); }
Vec __vupkd3d(Vec a, int imm) { (void)a; (void)imm; abort(); }
Vec __vpermwi(Vec a, int imm) { (void)a; (void)imm; abort(); }
Vec __vrlimi(Vec a, Vec b, int m, int r) { (void)a; (void)b; (void)m; (void)r; abort(); }

Vec __lvsl(const void *base, int off)
{
    Vec mask;
    unsigned char *bytes = (unsigned char *)&mask;
    for (int i = 0; i < 16; ++i)
        bytes[i] = (((uintptr_t)base + off) & 15) + i;
    return mask;
}

Vec __vperm(Vec a, Vec b, Vec mask)
{
    unsigned char bytes[32];
    Vec result;
    memcpy(bytes, &a, 16);
    memcpy(bytes + 16, &b, 16);
    for (int i = 0; i < 16; ++i)
        ((unsigned char *)&result)[i] = bytes[((unsigned char *)&mask)[i] & 31];
    return result;
}

Vec __vspltw(Vec a, int lane)
{
    float x = a.v[lane];
    return (Vec){{x, x, x, x}};
}

Vec __vmulfp(Vec a, Vec b)
{
    for (int i = 0; i < 4; ++i) a.v[i] *= b.v[i];
    return a;
}

Vec __vmaddfp(Vec a, Vec b, Vec c)
{
    for (int i = 0; i < 4; ++i) c.v[i] += a.v[i] * b.v[i];
    return c;
}

void __stvewx(Vec a, void *base, int off)
{
    unsigned char *dst = (unsigned char *)base + off;
    memcpy(dst, &a.v[((uintptr_t)dst >> 2) & 3], 4);
}

int main(void)
{
    const float columns[8] = {2, -1, 0, 0, 3, 4, 0, 0};
    const float pairs[3][2] = {{1, 2}, {-3, 4}, {5, -1}};
    _Alignas(16) unsigned char matrix[48], input[64];
    float output[9];
    for (int m = 0; m < 16; ++m) {
        memset(matrix, 0, sizeof matrix);
        memcpy(matrix + m, columns, sizeof columns);
        for (int offset = 0; offset < 16; ++offset) {
            memset(input, 0, sizeof input);
            for (int i = 0; i < 3; ++i)
                memcpy(input + offset + i * 13, pairs[i], 8);
            for (unsigned n = 0; n <= 3; ++n) {
                for (int j = 0; j < 9; ++j) output[j] = 99;
                ts4l_transform_xy_830E8D68((uintptr_t)output, 12, (uintptr_t)(input + offset),
                                           13, (uintptr_t)(matrix + m), n);
                for (unsigned i = 0; i < 3; ++i) {
                    float x = pairs[i][0], y = pairs[i][1];
                    assert(output[3*i] == (i < n ? 2*x + 3*y : 99));
                    assert(output[3*i+1] == (i < n ? -x + 4*y : 99));
                    assert(output[3*i+2] == 99);
                }
            }
        }
    }
    return 0;
}
