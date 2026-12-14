/* Aligned vector accessors. /QVMXReserve keeps the VMX128 load/store
 * encodings while allocating low-numbered temporary registers. */
#include "vx1_vector.h"
typedef __vector4 Vec;

#define READ_SLOT(name, slot) \
    void name(const Vec *p, Vec *out) { *out = p[slot]; }
#define WRITE_SLOT(name, slot) \
    void name(Vec *p, const Vec *in) { p[slot] = *in; }

READ_SLOT(ts4_read_vec2_88439A98, 2)
READ_SLOT(ts4_read_vec3_8843A5C0, 3)
READ_SLOT(ts4_read_vec3_8843EB78, 3)
READ_SLOT(ts4_read_vec3_8843FC98, 3)
READ_SLOT(ts4_read_vec2_8844BEE8, 2)
WRITE_SLOT(ts4_write_vec2_88440818, 2)
WRITE_SLOT(ts4_write_vec2_88442640, 2)
WRITE_SLOT(ts4_write_vec1_8846A708, 1)
WRITE_SLOT(ts4_write_vec13_884754F0, 13)
WRITE_SLOT(ts4_write_vec14_88475500, 14)

typedef struct VecRef {
    unsigned char pad[0x18];
    const Vec *value;
} VecRef;

void ts4_read_vec_ref_88464DA0(const VecRef *p, Vec *out)
{
    *out = *p->value;
}

void ts4_write_vec_pair_88478A80(Vec *p, const Vec *a, const Vec *b)
{
    p[2] = *a;
    p[3] = *b;
}

void ts4_write_vec_pair_884E2170(Vec *p, const Vec *a, const Vec *b)
{
    p[6] = *a;
    p[7] = *b;
}

void ts4_read_vec_pair_8854D710(const Vec *p, Vec *a, Vec *b)
{
    *a = p[7];
    *b = p[8];
}

void ts4_copy_vec_pair_884779C8(const Vec *p, Vec *out)
{
    const Vec *src = p + 10;
    out[0] = src[0];
    out[1] = src[1];
}

Vec *ts4_copy_return_pair_8843A5D0(const Vec *p, Vec *out)
{
    out[0] = p[2];
    out[1] = p[3];
    return out;
}

#define READ_TRIPLE(name, slot)                         \
    void name(const Vec *p, Vec *out)                   \
    {                                                   \
        const Vec *src = p + slot;                      \
        out[0] = src[0];                                \
        out[1] = src[1];                                \
        out[2] = src[2];                                \
    }

READ_TRIPLE(ts4_read_three_88476128, 2)
READ_TRIPLE(ts4_read_three_88476150, 6)
READ_TRIPLE(ts4_read_three_884761B0, 11)
READ_TRIPLE(ts4_read_three_88482728, 2)
READ_TRIPLE(ts4_read_three_88482750, 5)

void ts4_write_three_88476178(Vec *p, const Vec *in)
{
    Vec *dest = p + 11;
    dest[0] = in[0];
    dest[1] = in[1];
    dest[2] = in[2];
}

void ts4_write_four_8843D2D8(Vec *p, const Vec *in)
{
    Vec *dest = p + 2;
    dest[0] = in[0];
    dest[1] = in[1];
    dest[2] = in[2];
    dest[3] = in[3];
}
