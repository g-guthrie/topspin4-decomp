#include "shot_eval.h"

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
