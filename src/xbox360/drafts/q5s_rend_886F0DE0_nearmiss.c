/* nearmiss: 13 off; saturation matrix multiply in place; blocker: the three luminance weights (0.3086, 0.6094, 0.082) are addressed relative to lbl_880C8FBC (-8/-4/0) in the target; the extern-array stand-in changes FPR allocation and evaluation order (ours r,b,g; target r,g,b). Needs a pool context that places these three literals consecutively. */
#include "af1_vector.h"
#define ROWV(a, b, i)                                                                        \
    __vmaddfp(__vspltw((a).r[i], 3), (b).r[3],                                                     \
              __vmaddfp(__vspltw((a).r[i], 2), (b).r[2],                                           \
                        __vmaddfp(__vspltw((a).r[i], 1), (b).r[1],                                 \
                                  __vmulfp(__vspltw((a).r[i], 0), (b).r[0]))))
AF1_FORCEINLINE Af1Mat mulvv(Af1Mat a, Af1Mat b)
{
    Af1Mat x;
    x.r[0] = ROWV(a, b, 0);
    x.r[1] = ROWV(a, b, 1);
    x.r[2] = ROWV(a, b, 2);
    x.r[3] = ROWV(a, b, 3);
    return x;
}
extern const __vector4 lbl_88001A00;
extern const float lbl_880C8FBC[];
extern const float lbl_8814B440;
void f1(Af1Mat *m, float sat)
{
    Af1Mat s, t;
    float k = 1.0f - sat;
    float r = k * lbl_880C8FBC[-2], g = k * lbl_880C8FBC[-1], b = k * lbl_880C8FBC[0];
    s.r[0].v[0] = r + sat; s.r[0].v[1] = g; s.r[0].v[2] = b; s.r[0].v[3] = lbl_8814B440;
    s.r[1].v[0] = r; s.r[1].v[1] = g + sat; s.r[1].v[2] = b; s.r[1].v[3] = lbl_8814B440;
    s.r[2].v[0] = r; s.r[2].v[1] = g; s.r[2].v[2] = b + sat; s.r[2].v[3] = lbl_8814B440;
    s.r[3] = lbl_88001A00;
    t = mulvv(*m, s);
    af1_mat_set(m, &t);
}
