#ifndef TS4_SHOT_EVAL_H
#define TS4_SHOT_EVAL_H

#include "aim.h"
#include "timing.h"

/* Resolved inputs to Swing 88695640. Stick orientation reads the state
 * side tag. Contact and world position use the team side tag. */
typedef struct {
    Ts4ContactInput contact;
    const ball_sample *samples;
    const float *sample_values;
    int count;
    float stick_x, stick_y, dead_zone;
    uint32_t stick_side;
    Ts4StickArc arcs[4];
    float launch_y, launch_z, local_position[3];
    int32_t frame, launch_frame;
    int mode;
    uint32_t phase, shot;
    const Ts4AimSkill *skills;
    int skill_count;
    float state_a00;
    const Ts4Range *difficulty_curves; /* six graph 24 ranges, or NULL if unbound */
} Ts4EvalInput;

typedef struct {
    Ts4ContactOutput contact;
    Ts4StickFlags stick;
    Ts4ReachDemand demand;
    float poisoned, noise[3][2], copied_a00, scratch[6];
    float shortfall, deviation, d94, d98;
    float difficulty;
} Ts4EvalOutput;

float ts4_shot_difficulty(float ball, Ts4ReachDemand demand, const Ts4Range curves[6]);

/* Preserves fields skipped by the original. Supplies the contact
 * callback value through input and evaluates graph 24 when bound. */
int ts4_evaluate_shot(Ts4EvalOutput *out, const Ts4EvalInput *in,
                      ball_rng *player, ball_rng *match);
#endif
