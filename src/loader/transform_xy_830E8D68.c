#include "../xbox360/ts4_vector.h"
typedef __vector4 Vec;

/* Write the three diagonal scale lanes and the homogeneous column. */
void ts4l_scale_columns_830E5350(Vec *out, Vec scale)
{
    Vec zero = __vspltisw(0);
    Vec unpack = __vupkd3d(zero, 1);
    Vec last = __vpermwi(unpack, 171);
    Vec z = __vrlimi(zero, scale, 2, 0);
    Vec x = __vrlimi(zero, scale, 8, 0);
    Vec y = __vrlimi(zero, scale, 4, 0);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = last;
}

/* The hardware loads aligned blocks. Permute each pair with the mask
 * derived from the low address bits to read unaligned inputs. */
#ifdef _MSC_VER
typedef unsigned long ts4_word;
#define BLOCK(addr) (*(const Vec *)(addr))
#define BLOCK_VOLATILE(addr) (*(const volatile Vec *)(addr))
#else
#include <stdint.h>
#include <string.h>
typedef uintptr_t ts4_word;
static Vec aligned_block(ts4_word address)
{
    Vec block;
    memcpy(&block, (const void *)(address & ~(ts4_word)15), sizeof block);
    return block;
}
#define BLOCK(addr) aligned_block(addr)
#define BLOCK_VOLATILE(addr) aligned_block(addr)
#endif


void ts4l_transform_xy_830E8D68(ts4_word out, ts4_word out_stride,
                                ts4_word input, ts4_word in_stride,
                                ts4_word matrix, ts4_word count)
{
    Vec lo, align, mid, hi, column_x, column_y;
    Vec left, lane, right, xy, y, x, scaled_y, result, rx, ry;
    ts4_word remaining, dst, src, next_dst, next_src;

    lo = BLOCK(matrix);
    align = __lvsl((void *)(matrix), 0);
    hi = BLOCK_VOLATILE(matrix + 32);
    mid = BLOCK(matrix + 16);
    column_x = __vperm(lo, mid, align);
    column_y = __vperm(mid, hi, align);
    if ((ts4_word)count == 0) {
        return;
    }
    remaining = (ts4_word)count;
    dst = (ts4_word)out;
    src = (ts4_word)input;
    do {
        left = BLOCK(src);
        lane = __lvsl((void *)(src), 0);
        right = BLOCK(src + 7);
        xy = __vperm(left, right, lane);
        y = __vspltw(xy, 1);
        x = __vspltw(xy, 0);
        scaled_y = __vmulfp(y, column_y);
        result = __vmaddfp(x, column_x, scaled_y);
        rx = __vspltw(result, 0);
        ry = __vspltw(result, 1);
        __stvewx(rx, (void *)(dst), 0);
        __stvewx(ry, (void *)(dst), 4);
        next_dst = (ts4_word)(dst + out_stride);
        next_src = (ts4_word)(src + in_stride);
        dst = next_dst;
        src = next_src;
    } while (--remaining != 0);
    return;
}
