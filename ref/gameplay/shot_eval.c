#include "shot_eval.h"

#include <math.h>

/* The analyser precomputes the slope when binding each curve, then
 * evaluates 8817A688 with a single fused multiply-add. */
static float ramp(Ts4Range r, float x)
{
    float width = r.in_stop - r.in_start;
    float slope = width == 0 ? 0 : (r.out_stop - r.out_start) / width;
    return fmaf(fmaxf(0, fminf(width, x - r.in_start)), slope, r.out_start);
}

/* Expressions graph 24: two speed responses blended by distance. */
float ts4_shot_difficulty(float ball, Ts4ReachDemand demand, const Ts4Range curves[6])
{
    float base = ramp(curves[0], ball);
    float near_speed = ramp(curves[1], demand.metres_per_second);
    float weight = ramp(curves[2], demand.metres);
    float far_speed = ramp(curves[3], demand.metres_per_second);
    float blend = fmaf(fminf(1, fmaxf(0, weight)), far_speed - near_speed, near_speed);
    return ramp(curves[5], base + ramp(curves[4], blend));
}

int ts4_evaluate_shot(Ts4EvalOutput *out, const Ts4EvalInput *in,
                      ball_rng *player, ball_rng *match)
{
    int index = ts4_contact_inputs(&out->contact, &in->contact, in->samples,
                                   in->sample_values, in->count);
    if (index >= 0) {
        out->stick = ts4_stick_flags(in->stick_x, in->stick_y, in->stick_side,
                                     in->arcs, in->dead_zone);
        float sign = in->contact.court_side == 0xA2EDA1E7u ? -1 : 1;
        float world[] = {sign * in->local_position[0], in->local_position[1],
                         sign * in->local_position[2]};
        float launch[] = {in->contact.launch_x, in->launch_y, in->launch_z};
        out->demand = ts4_reach_demand(launch, world, in->frame, in->launch_frame);
        if (in->difficulty_curves)
            out->difficulty = ts4_shot_difficulty(out->contact.callback_value, out->demand,
                                                  in->difficulty_curves);
    }

    /* 88695AC8 is also reached on serves and missing predictions. */
    out->poisoned = ts4_poisoned_slices(in->mode, in->phase, in->shot, in->skills, in->skill_count);
    /* Stores descend from shot block +0x124 to +0x114. */
    for (int i = 2; i >= 0; --i) {
        out->noise[i][0] = ball_rng_range(player, -0.3f, 0.3f);
        out->noise[i][1] = 1500;
    }
    out->copied_a00 = in->state_a00;
    for (int i = 0; i < 6; ++i)
        out->scratch[i] = 0;
    out->shortfall = 0;
    out->deviation = ball_rng_range(match, 0, 1);
    out->d94 = out->d98 = 0;
    return index;
}
