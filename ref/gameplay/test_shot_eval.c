#include "shot_eval.h"

#include <assert.h>

int main(void)
{
    const ball_sample sample = {.tick = 20, .pos_cm = {-900, 50, 7}, .vel = {3, 4, 0}};
    const float value = 2;
    Ts4AimSkill skill = {0x55568E39u, 0.75f};
    Ts4EvalInput in = {
        .contact = {.contact_tick = 20, .launch_x = -500, .baseline = 1, .smash = 1},
        .samples = &sample, .sample_values = &value, .count = 1,
        .stick_y = 1, .arcs = {{0, 90}}, .dead_zone = 0.1f,
        .local_position = {-200, 0, 400}, .frame = 60, .launch_frame = 30,
        .mode = 2, .shot = 0xFC6F57A1u, .skills = &skill, .skill_count = 1,
        .state_a00 = 9
    };
    Ts4EvalOutput out = {0};
    ball_rng player = {0x12345678, 0x9abcdef1}, match = {31, 73};
    ball_rng p = player, m = match;
    assert(ts4_evaluate_shot(&out, &in, &player, &match) == 0);
    assert(out.contact.flag_57d && out.contact.speed_kmh == 18);
    assert(out.stick.long_shot && out.demand.metres == 5 && out.demand.metres_per_second == 10);
    assert(out.poisoned && out.copied_a00 == 9);
    for (int i = 2; i >= 0; --i) {
        assert(out.noise[i][0] == ball_rng_range(&p, -0.3f, 0.3f));
        assert(out.noise[i][1] == 1500);
    }
    assert(out.deviation == ball_rng_range(&m, 0, 1));
    assert(p.s1 == player.s1 && p.s2 == player.s2 && m.s1 == match.s1 && m.s2 == match.s2);

    in.contact.serving = 1;
    in.phase = 0x029EAAF4u;
    in.stick_y = 0;
    in.frame = 30;
    out.shortfall = out.d94 = out.d98 = 17;
    assert(ts4_evaluate_shot(&out, &in, &player, &player) == -1);
    assert(out.stick.long_shot && out.demand.metres_per_second == 10);
    assert(!out.poisoned && !out.shortfall && !out.d94 && !out.d98);
    for (int i = 0; i < 3; ++i)
        ball_rng_range(&p, -0.3f, 0.3f);
    assert(out.deviation == ball_rng_range(&p, 0, 1));
    assert(p.s1 == player.s1 && p.s2 == player.s2);
    return 0;
}
