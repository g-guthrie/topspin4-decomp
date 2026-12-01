/* nearmiss: 4 off; world[index] = local * world[parent]; blocker: VMX register choice for the vmaddfp destination in rows 0/1 (v29/v30 swapped); 4 source forms, op order pads 0-9, plain and LTCG all give the same allocation. Needs a regalloc lever for forceinline by-value matrix multiply. */
#include "af1_vector.h"
typedef struct Pose { char pad[0x2C]; Af1Mat *world; } Pose;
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
void f1(Pose *self, int index, int parent, const Af1Mat *local)
{
    Af1Mat *world;
    if (index == parent) return;
    world = self->world;
    if (parent == -1) {
        af1_mat_set(&world[index], local);
    } else {
        Af1Mat t = mulvv(*local, world[parent]);
        af1_mat_set(&world[index], &t);
    }
}
