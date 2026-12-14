/* The original clears all four lanes by XORing the loaded vector with
 * itself. Use a zero initializer on hosts without the Xbox intrinsic. */
#include "vx1_vector.h"
typedef __vector4 Vec;

#ifdef _MSC_VER
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#define CLEAR(v) ((v) = __vxor((v), (v)))
#else
#define CLEAR(v) ((v) = (Vec){{0}})
#endif

#define CLEAR_RESULT(name)                      \
    void name(const void *unused, Vec *out)      \
    {                                           \
        (void)unused;                           \
        CLEAR(*out);                            \
    }

CLEAR_RESULT(ts4_clear_result_88439BE0)
CLEAR_RESULT(ts4_clear_result_88446B28)
CLEAR_RESULT(ts4_clear_result_88446B38)

void ts4_clear_result_88446AF0(const void *a, const void *b, Vec *out)
{
    (void)a;
    (void)b;
    CLEAR(*out);
}

Vec *ts4_clear_set_w_88446B88(const Vec *src, Vec *out)
{
    CLEAR(*out);
    out->v[3] = src[1].v[0];
    return out;
}

void ts4_clear_pair_884BFFE0(Vec *out)
{
    CLEAR(out[0]);
#ifdef _MSC_VER
    _ReadWriteBarrier();
#endif
    CLEAR(out[1]);
}
