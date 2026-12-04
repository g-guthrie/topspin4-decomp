/* q5s_nmo19: lane-0 float read of a vector (lvx128 + stvewx128 to a stack temp + lfs). */
#include "vx1_vector.h"

float ts4_vec_lane_x_881A7620(const __vector4 *v)
{
    float f;
    __stvewx(*v, &f, 0);
    return f;
}
