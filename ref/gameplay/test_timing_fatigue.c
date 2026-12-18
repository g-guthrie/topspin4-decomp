/* Self tests for timing.c and fatigue.c:
 *   cc -std=c11 -Wall -Wextra -Werror ref/gameplay/test_timing_fatigue.c ref/gameplay/timing.c \
 *      ref/gameplay/fatigue.c -lm -o $SCRATCH/ttf && $SCRATCH/ttf                         */
#include "fatigue.h"
#include "timing.h"

#include <math.h>
#include <stdio.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)
static int near(float a, float b) { return fabsf(a - b) < 1e-4f; }

static void test_contact_inputs(void)
{
    ball_sample samples[] = {
        {.tick = 50, .pos_cm = {-899, 25, 8}},
        {.tick = 51, .pos_cm = {900, 31, 17}, .vel = {6, -9, 18}}
    };
    float values[] = {2, 3};
    Ts4ContactInput in = {.contact_tick = 50, .launch_x = -599, .baseline = 1,
                          .smash = 1, .prediction_tick = 90, .clip_tick = 89};
    Ts4ContactOutput out = {.elapsed = 44};
    CHECK(ts4_contact_inputs(&out, &in, samples, values, 2) == 0);
    CHECK(!out.flag_57d && out.elapsed == 44 && out.speed_kmh == 0);
    in.contact_tick = 51;
    in.court_side = 0xA2EDA1E7u;
    in.playing = 1;
    CHECK(ts4_contact_inputs(&out, &in, samples, values, 2) == 1);
    CHECK(out.flag_57d && out.elapsed == 1000 && near(out.speed_kmh, 75.6f));
    CHECK(out.from[0] == 900 && out.sample_value == 3);
    in.clip_tick = 91;
    in.contact_tick = 50;
    CHECK(ts4_contact_inputs(&out, &in, samples, values, 2) == 0);
    CHECK(out.flag_57d && out.elapsed == 1);
    in.serving = 1;
    in.contact_tick = 51;
    CHECK(ts4_contact_inputs(&out, &in, samples, values, 2) == -1);
    CHECK(out.from[0] == -899 && out.elapsed == 1);
}

static void test_receiver(void)
{
    ball_sample samples[] = {
        {.tick = 10, .pos_cm = {-2, 0, 5}},
        {.tick = 11, .pos_cm = {0, 0, 1}},
        {.tick = 12, .pos_cm = {2, 0, -3}, .vel = {2, -3, 6}},
        {.tick = 13, .pos_cm = {4, 0, -5}}
    };
    Ts4ReceiverTiming t = {.ability = 1, .autoswing_good = 1};
    CHECK(ts4_receiver_timing(&t, samples, 4, 0, 7, 0, 9) == 2);
    CHECK(t.frames_left == 3 && t.lateral_gap_cm == 10 && near(t.speed_kmh, 25.2f));
    CHECK(!t.autoswing_good && t.ability == 0 && t.lower == -1000 && t.upper == 1000);
    CHECK(ts4_receiver_timing(&t, samples, 4, 1, 7, 0xA2EDA1E7u, 12) == 1);
    CHECK(t.frames_left == -1 && t.lateral_gap_cm == 8 && t.speed_kmh == 0);
    CHECK(ts4_receiver_timing(&t, samples, 4, 8, 0, 0, 9) == 3);
    for (int i = 0; i < 4; ++i)
        samples[i].pos_cm[0] = -samples[i].pos_cm[0];
    /* Mirroring +0 produces -0. The Xbox sign-bit test treats -0 as past X. */
    CHECK(ts4_receiver_timing(&t, samples, 4, 0, 0, 0, 10) == 1);
    samples[1].pos_cm[0] = 0.0f;
    CHECK(ts4_receiver_timing(&t, samples, 4, 0, 0, 0, 10) == 2);
    CHECK(ts4_receiver_timing(&t, NULL, 0, 0, 0, 0, 10) == -1);
    CHECK(t.frames_left == 0 && t.lateral_gap_cm == 0 && t.speed_kmh == 0);
}

int main(void)
{
    test_receiver();
    test_contact_inputs();
    const Ts4Range *b = ts4_timing_baseline, *v = ts4_timing_volley;
    Ts4Fatigue f;
    /* timing curve: perfect at 20 frames, clamps outside 10..40 */
    CHECK(near(ts4_timing_value(b, 6, b, 6, 1, 20.0f, 0.5f), 0.0f));
    CHECK(near(ts4_timing_value(b, 6, b, 6, 1, 12.0f, 0.0f), 0.5f));
    CHECK(near(ts4_timing_value(b, 6, b, 6, 1, 5.0f, 0.0f), 1.0f));
    CHECK(near(ts4_timing_value(b, 6, b, 6, 1, 600.0f, 0.0f), -1.0f));
    CHECK(near(ts4_timing_value(b, 6, b, 6, 1, 35.0f, 0.0f), -0.75f));
    CHECK(near(ts4_timing_value(v, 6, v, 6, 1, 13.5f, 0.0f), 0.45f));
    CHECK(near(ts4_timing_value(b, 6, b, 6, 0, 20.0f, 0.0f), -1.0f));
    /* ability blends two different curves */
    CHECK(near(ts4_timing_value(b, 6, v, 6, 1, 12.0f, 0.5f), 0.55f));
    /* the |t| < 0.3 window of a groundstroke spans 14.4 .. 26 frames */
    CHECK(near(ts4_range_curve(b, 6, 14.4f), 0.3f) && near(ts4_range_curve(b, 6, 26.0f), -0.3f));

    /* vigor */
    ts4_fatigue_init(&f);
    CHECK(f.vigor == 1.0f && f.vigor_max == 1.0f);
    ts4_fatigue_add_acceleration(&f, 10.0f);      /* 0.001 < 0.02: ignored */
    CHECK(f.sum_acceleration == 0.0f);
    ts4_fatigue_add_acceleration(&f, 50.0f);      /* 0.005: ignored */
    ts4_fatigue_add_acceleration(&f, 300.0f);     /* 0.03 */
    CHECK(near(f.sum_acceleration, 0.03f));
    f.capacity = 50.0f;
    f.cost = 20.0f;
    ts4_fatigue_update_vigor(&f);
    CHECK(near(f.vigor, 0.8f));
    f.recovery_rate = 0.05f;
    f.recovery_scale = 100.0f;
    f.vigor_max = 0.9f;
    ts4_fatigue_point_end(&f, 0.0f, 1.0f);
    CHECK(near(f.total, 20.0f) && near(f.recovery, 0.9f));
    CHECK(near(f.vigor, 0.85f) && near(f.carried, 15.0f) && f.sum_acceleration == 0.0f);
    /* next point: the carried fatigue lowers vigor from the first frame */
    f.cost = 0.0f;
    ts4_fatigue_update_vigor(&f);
    CHECK(near(f.vigor, 0.85f));
    /* a set break (rest 3) recovers to the VigorMax ceiling */
    ts4_fatigue_point_end(&f, 0.0f, 3.0f);
    CHECK(near(f.vigor, 0.9f));
    /* rest 0 means 1; the bonus cannot drive the total negative */
    ts4_fatigue_point_end(&f, 1000.0f, 0.0f);
    CHECK(f.total == 0.0f && near(f.recovery, 1.0f));
    /* retail: FatigueConst sets #09ff7c93 = 1.0, so an ordinary point (rest 1) already restores VigorMax
     * and the rest multipliers 2 / 3 are inert (runtime-answers-d R11) */
    f.recovery_rate = 1.0f;
    f.vigor_max = 0.6f;
    f.vigor = 0.1f;
    ts4_fatigue_point_end(&f, 0.0f, 1.0f);
    CHECK(near(f.vigor, 0.6f));
    if (fails) return 1;
    printf("timing/fatigue ok\n");
    return 0;
}
