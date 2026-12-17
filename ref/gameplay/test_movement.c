/* Self-test for movement.c / ai_driver.c (synthetic data only). */
#include <stdio.h>
#include <string.h>
#include "movement.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

static float table(const struct mv_mode_cfg *m, float d, float slack, void *u)
{
    (void)m; (void)u;
    return slack > d * 0.01f ? 1.0f : 0.0f;
}

static float score(const struct ai_candidate *c, int human, void *u)
{
    (void)u;
    return 1.0f / (1.0f + c->reach_speed) + (human ? c->input_notation : 0.0f);
}

static void test_miss_space(void)
{
    const uint32_t mirror = 0xa2eda1e7u;
    const PlKey16 keys[] = {{0, 10, 20, 40}, {10, 30, 40, 50}};
    const PlCurve16 ramp = {keys, 2};
    struct mv_miss_input x = {.state = MV_SWING, .sample_index = 0,
                              .frames_left = -1, .rally_active = 1};
    int counter = 0;
    struct mv_v2 player = {90, 15}, origin = {80, 5}, slope = {1, 2};
    float depth = mv_probe_depth(player, origin, slope, 0);
    CHECK(depth == 10 && mv_probe_depth(player, origin, slope, mirror) == -10);
    CHECK(mv_probe_depth(player, origin, (struct mv_v2){0, 1}, 0) == -10);
    mv_miss_space(&x, 90, 50, 0, 0, 199, depth, &ramp);
    CHECK(x.near_mirrored_x && x.reach_within_range && mv_swing_miss(&x, &counter));
    mv_miss_space(&x, 90, -50, 0, mirror, 199, -depth, &ramp);
    CHECK(!x.near_mirrored_x && x.reach_within_range);
    mv_miss_space(&x, 90, -50, mirror, 0, 199, depth, &ramp);
    CHECK(x.near_mirrored_x && !x.reach_within_range && !mv_swing_miss(&x, &counter));
    mv_miss_space(&x, 150, 50, 0, 0, 199, depth, &ramp);
    CHECK(!x.near_mirrored_x); /* 100 cm is outside */
    mv_miss_space(&x, 90, 50, 0, 0, 200, 11, &ramp);
    CHECK(!x.near_mirrored_x && !x.reach_within_range);
    mv_miss_space(&x, 40, 0, 0, 0, 199, depth, &ramp);
    CHECK(x.reach_within_range); /* zero counts as same side */
    mv_miss_space(&x, -150, 50, 0, 0, 199, depth, &ramp);
    CHECK(x.near_mirrored_x); /* signed, not absolute, separation */
}

static void test_miss(void)
{
    int count = 0;
    struct mv_miss_input x = {.state = MV_WAIT, .rally_active = 1, .sample_index = 0};
    CHECK(!mv_swing_miss(&x, &count));
    x.frames_left = -1;
    CHECK(mv_swing_miss(&x, &count));
    x.state = MV_SWING;
    CHECK(!mv_swing_miss(&x, &count));
    x.reach_within_range = 1;
    CHECK(mv_swing_miss(&x, &count));
    x.state = MV_ALT_SWING;
    x.frames_left = -20;
    CHECK(!mv_swing_miss(&x, &count));
    x.frames_left = -21;
    CHECK(mv_swing_miss(&x, &count));
    x.sample_index = -1;
    CHECK(!mv_swing_miss(&x, &count));
    x.state = MV_BALL_WINDOW;
    x.receiver_present = 1;
    x.receiver_count = 10;
    CHECK(!mv_swing_miss(&x, &count));
    x.receiver_count = 11;
    CHECK(mv_swing_miss(&x, &count));

    x = (struct mv_miss_input){.state = MV_RUSH, .human = 1, .low_input_limit = 2};
    CHECK(!mv_swing_miss(&x, &count) && count == 1);
    CHECK(!mv_swing_miss(&x, &count) && count == 2); /* rally gate is last */
    x.rally_active = 1;
    CHECK(mv_swing_miss(&x, &count) && count == 3);
    x.stick_value = 0.25f;
    CHECK(!mv_swing_miss(&x, &count) && count == 0);
    x.distance = 80;
    x.allowance = 20;
    x.frames_left = 6;
    x.elapsed = 1;
    x.speed_limit = 6;
    CHECK(!mv_swing_miss(&x, &count)); /* exact speed tie */
    x.speed_limit = 5;
    CHECK(mv_swing_miss(&x, &count));
    x.elapsed = 0;
    x.mode = 2;
    x.last_hitter_tag = 0x2c59faeau;
    x.near_mirrored_x = 1;
    x.since_launch = 20;
    CHECK(!mv_swing_miss(&x, &count));
    x.since_launch = 21;
    CHECK(mv_swing_miss(&x, &count)); /* rush ignores proximity */
    x.state = MV_WAIT;
    CHECK(!mv_swing_miss(&x, &count));
    x.near_mirrored_x = 0;
    CHECK(mv_swing_miss(&x, &count));
}

static void test_receiver_space(void)
{
    struct mv_receiver_space out = {.nearest_frames = 777};
    const struct mv_v2 local = {1, 3}, point = {0, 4}, ball = {5, 0};
    const struct mv_v2 along = {1, 0}, across = {0, 1};
    const ball_sample samples[] = {{.tick = 10, .pos_cm = {0, 0, 0}},
                                   {.tick = 11, .pos_cm = {2, 0, 0}}};
    mv_receiver_update(&out, local, 0x317C51B7u, point, across, 20, ball, NULL, 0, 12);
    CHECK(out.nearest_frames == 777 && out.distance == 1 && out.shifted == 19);
    CHECK(out.lateral == 1 && out.shifted_sq == 361);
    mv_receiver_update(&out, local, 0, point, across, 20, ball, samples, 2, 12);
    CHECK(out.nearest_frames == -2 && out.shifted == 21);
    mv_receiver_update(&out, local, 0xA2EDA1E7u, point, along, 20, ball, samples, 2, 10);
    CHECK(out.distance_sq == 49 && out.lateral == -7);
    CHECK(out.signed_distance < -7 && out.signed_distance > -8);
    struct mv_v2 start, dir;
    CHECK(mv_receiver_line(samples, 2, 0, point, ball, &start, &dir));
    CHECK(start.x == 0 && dir.x == 1 && dir.z == 0);
    CHECK(mv_receiver_line(samples, 2, 1, point, ball, &start, &dir));
    CHECK(start.x == 2 && dir.x == 0 && dir.z == 0);
    CHECK(!mv_receiver_line(samples, 2, 2, point, ball, &start, &dir));
    CHECK(mv_receiver_line(NULL, 0, 0, point, local, &start, &dir));
    CHECK(start.z == 4 && dir.z < 0 && dir.x > 0);
}

int main(void)
{
    test_receiver_space();
    struct mv_cfg cfg;
    struct mv_planner p;
    struct mv_world w;
    struct mv_out out;
    struct ai_candidate c[4];
    int flags;

    test_miss_space();
    test_miss();
    memset(&cfg, 0, sizeof cfg);
    cfg.reaction_frames = 12.0f;
    cfg.validity_threshold = 0.5f;
    cfg.rush_guard = 1.0f;
    cfg.rush.min_distance = 300.0f;
    cfg.jogjog.min_distance = 150.0f;
    cfg.jog.min_distance = 50.0f;
    cfg.max_hops = 8;

    /* reaction delay */
    memset(&p, 0, sizeof p);
    memset(&w, 0, sizeof w);
    w.frames_since_opp_hit = 5;
    w.sel_from_anticipate = MV_ANTICIPATE_A;
    CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_WAIT);
    w.frames_since_opp_hit = 12;
    CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_ANTICIPATE_A);

    /* speed regime selection order */
    CHECK(mv_select_move_state(&cfg, 0, 0, 0, 2.0f, 400.0f, 10.0f, table, 0,
                               &flags) == MV_RUSH && flags == 1);
    CHECK(mv_select_move_state(&cfg, 0, 0, 0, 0.5f, 400.0f, 10.0f, table, 0,
                               &flags) == MV_JOGJOG);
    CHECK(mv_select_move_state(&cfg, 0, 0, 0, 0.5f, 100.0f, 10.0f, table, 0,
                               &flags) == MV_JOG);
    CHECK(mv_select_move_state(&cfg, 0, 0, 0, 0.5f, 10.0f, 10.0f, table, 0,
                               &flags) == MV_APPROACH);
    CHECK(mv_select_move_state(&cfg, 0, 0, 1, 2.0f, 400.0f, 10.0f, table, 0,
                               &flags) == MV_VOLLEY);

    /* fixed-point update with replan resume */
    memset(&p, 0, sizeof p);
    p.state = MV_APPROACH_NEAR;
    memset(&w, 0, sizeof w);
    w.replan = 1;
    w.candidate_stable_window = 0;
    CHECK(mv_update(&p, &cfg, &w, &out) == MV_APPROACH_NEAR); /* 6 -> 9 -> 6 */
    CHECK(p.saved_state == MV_APPROACH_NEAR);

    /* AI argmax truth table and human/AI scoring */
    memset(c, 0, sizeof c);
    c[0].reach_speed = 5; c[1].reach_speed = 2; c[1].is_volley = 1;
    c[2].reach_speed = 1; c[3].reach_speed = 80;
    c[0].input_notation = c[1].input_notation = 0.5f;
    ai_score_all(c, 4, 0, 50.0f, score, 0);
    CHECK(c[3].score == -1.0f);
    CHECK(ai_argmax(c, 4, 0, 0, -0.5f) == 2);
    CHECK(ai_argmax(c, 4, 0, 1, -0.5f) == 1);
    CHECK(ai_argmax(c, 4, 1, 0, -0.5f) == 2);
    {
        struct ai_stick raw = {0.7f, -0.3f}, z = ai_effective_stick(0, raw);
        CHECK(z.x == 0.0f && z.y == 0.0f);
        z = ai_effective_stick(1, raw);
        CHECK(z.x == 0.7f);
    }
    CHECK(mv_ball_window(-600.0f, 45.0f, 0.0f) && !mv_ball_window(-900.0f, 45.0f, 0.0f));
    CHECK(!mv_ball_window(600.0f, 30.0f, 100.0f) && mv_ball_window(600.0f, 30.0f, -450.0f));
    CHECK(mv_shot_window(-1000.0f, 0, 20.0f) && !mv_shot_window(-1000.0f, 0, 80.0f));
    CHECK(mv_shot_window(-1000.0f, 1, 80.0f) && !mv_shot_window(-700.0f, 1, 0.0f));
    CHECK(mv_alt_swing_ok(1, 2.0f, 0.5f, 5, 0) && !mv_alt_swing_ok(1, 1.0f, 0.5f, 5, 0));
    CHECK(!mv_alt_swing_ok(1, 2.0f, 0.1f, 5, 0) && !mv_alt_swing_ok(0, 0.0f, 0.0f, 10, 0));
    CHECK(mv_alt_swing_ok(0, 0.0f, 0.0f, 9, 0) && !mv_alt_swing_ok(0, 0.0f, 0.0f, 9, 1));
    CHECK(strcmp(mv_state_name(MV_RUSH), "Rush") == 0);
    /* GE2: planner geometry and repositioning */
    {
        struct mv_v2 a = {0, 100}, q = {0, 0}, pos = {0, -100}, pred = {0, -10}, pt;
        float t1, t2;
        CHECK(mv_replan_check(a, q, pos, pred, 8) == 1);
        CHECK(mv_replan_check(a, q, pos, pred, 30) == -1);
        pred.z = -50.0f;                       /* 50 cm short of the stand point */
        CHECK(mv_replan_check(a, q, pos, pred, 8) == 0);
        pred.z = -10.0f; pred.x = 45.0f;       /* 45 cm off the line */
        CHECK(mv_replan_check(a, q, pos, pred, 8) == 0);
        {
            struct mv_v2 p1 = {0, 0}, d1 = {1, 0}, p2 = {50, -20}, d2 = {0, 1};
            CHECK(mv_line_intersect(p1, d1, p2, d2, &pt, &t1, &t2));
            CHECK(pt.x == 50.0f && t1 == 50.0f && t2 == 20.0f);
            CHECK(!mv_line_intersect(p1, d1, p2, d1, &pt, &t1, &t2));
        }
        {
            struct mv_v2 tq = {500, 0}, tp = {0, 0}, v0 = {0, 0}, tb = {-500, 1};
            CHECK(mv_run_angle(tq, tp, v0) < 0.01f && mv_run_angle(tb, tp, v0) > 3.1f);
            CHECK(mv_mode_slack(60, 10.0f, 15.0f) == 35.0f);
        }
        {
            float sum = 0.0f, mean = 0.0f; int i;
            for (i = 0; i < 60; i++) mv_mover_step(&sum, &mean, 6.0f, 3.0f);
            CHECK(mean > 5.99f && mean < 6.01f);
        }
        CHECK(mv_volley_or_bounce(0, 1) && !mv_volley_or_bounce(1, 1) && !mv_volley_or_bounce(0, 0));
        CHECK(mv_human_reach_input(2.0f, 1.0f, 2.8f) == 1.0f && mv_human_reach_input(4.0f, 1.0f, 2.8f) == 100.0f);
        {
            /* runtime-answers-c R10: near court, cross-court track; run-around = side changed since launch */
            struct mv_v2 b0 = {1100, 300}, b1 = {-1000, -300}, launch = {-1100, -100};
            struct mv_v2 ran = {-1100, -450}, stayed = {-1100, -150};
            CHECK(mv_inside_out(ran, launch, b0, b1, 0) && !mv_inside_out(stayed, launch, b0, b1, 0));
        }
        {
            /* far court: down the line works, cross-court run-around reads 0 as coded (R10 table) */
            struct mv_v2 dl0 = {-1100, 300}, dl1 = {1000, 300}, cc0 = {-1100, -300}, cc1 = {1000, 300};
            struct mv_v2 l_dl = {1100, 200}, n_dl = {1100, 400}, l_cc = {1100, 200}, n_cc = {1100, 450};
            CHECK(mv_inside_out(n_dl, l_dl, dl0, dl1, 1));
            CHECK(!mv_inside_out(n_cc, l_cc, cc0, cc1, 1));
            CHECK(!mv_inside_out(l_dl, l_dl, dl0, dl1, 1));
        }
        {
            struct mv_v2 net, base;
            rp_singles_points(600.0f, &net, &base);
            CHECK(net.x == 300.0f && net.z == 100.0f && base.x == 1300.0f && base.z == -50.0f);
            rp_singles_points(-900.0f, &net, &base);
            CHECK(net.z == -100.0f && base.z == 50.0f);
        }
        CHECK(rp_human_mode(-900.0f, 0.0f, 0.5f, 0.2f, 600.0f, 0, 0, 0, 0, 0) == 2);  /* baseline box */
        CHECK(rp_human_mode(-600.0f, 0.0f, 0.5f, 0.2f, 600.0f, 0, 0, 0, 0, 0) == 0);  /* outside: needs RB */
        CHECK(rp_human_mode(-600.0f, 0.0f, 0.5f, 0.2f, 600.0f, 1, 0, 0, 0, 0) == 2);
        CHECK(rp_human_mode(-400.0f, 0.0f, 0.5f, 0.2f, 600.0f, 1, 0, 0, 0, 0) == 0);  /* already at the net */
        CHECK(rp_human_mode(-900.0f, 0.0f, 0.5f, 0.8f, 600.0f, 1, 0, 0, 0, 0) == 0);  /* stick 46 deg off */
        CHECK(rp_human_mode(-900.0f, 0.0f, 0.5f, 0.2f, 600.0f, 1, 0, 1, 10, 0) == 0); /* event in 10 frames */
        CHECK(rp_ai_singles_mode(0.3f, 0.5f, 0.5f, 0) == 2 && rp_ai_singles_mode(0.7f, 0.5f, 0.5f, 0) == 1);
        CHECK(rp_doubles_nearest(1, 2, 3, 4, 0) == 4 && rp_doubles_nearest(4, 3, 2, 1, 0) == 5);
        CHECK(rp_doubles_nearest(1, 1, 3, 4, 7) == 7);
        CHECK(rp_doubles_ai_swap(3, 100.0f, 0.0f) == 5 && rp_doubles_ai_swap(6, -100.0f, 0.0f) == 4);
        CHECK(rp_doubles_ai_swap(0, -1.0f, -1000.0f) == 3 && rp_doubles_ai_swap(0, 1.0f, -500.0f) == 6);
        CHECK(!rp_ai_stop(1.0f, 0.0f, 0.0f, 30.0f) && rp_ai_stop(0.0f, 0.0f, 40.0f, 30.0f));
        {
            int stamp = -1;
            CHECK(rp_ai_post_swing_hold(20, 1, &stamp, 100) == 1 && stamp == -1);
            CHECK(rp_ai_post_swing_hold(20, 0, &stamp, 110) == 1 && stamp == 110);
            CHECK(rp_ai_post_swing_hold(20, 0, &stamp, 130) == 1 && rp_ai_post_swing_hold(20, 0, &stamp, 131) == 0);
        }
    }
    /* GE2: planner states 14-18 (fn_886B8468) */
    {
        memset(&p, 0, sizeof p);
        memset(&w, 0, sizeof w);
        p.state = MV_BALL_WINDOW;
        w.ctx_541e9e0a = 1; w.rally_active = 1; w.ball_window = 1; w.frames_to_commit = 9;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_A && out.stand_still);
        w.frames_to_commit = 10;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_BALL_WINDOW);
        w.frames_to_commit = 3; w.prepared_or_rushjog = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_HOLD);
        memset(&w, 0, sizeof w);
        w.ctx_acfa7448 = 1; w.heading_error = 1.0f;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_BALL_WINDOW);
        w.heading_error = 1.6f;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_REPLAN && p.saved_state == MV_BALL_WINDOW);

        /* state 15: AI picks by S+0xBD0, human waits 3 frames */
        memset(&p, 0, sizeof p);
        memset(&w, 0, sizeof w);
        p.state = MV_CHOOSE;
        w.ai_volley_pick = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_VOLLEY && p.pending_interrupt);
        p.pending_interrupt = 0;
        w.ai_volley_pick = 0; w.select_result = MV_JOG;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_JOG);
        w.human = 1; p.frames_in_state = 3; w.human_pick_found = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_CHOOSE);
        p.frames_in_state = 4;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_JOG);
        w.human_pick_found = 0; w.rally_active = 1; w.ball_window = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_A);
        w.shot_window_a = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_B);
        CHECK(mv_s15_volley_choice(1, 0, 0, 500.0f, 300.0f, 0.0f, 0.0f, 1.0f) == 1);
        CHECK(mv_s15_volley_choice(1, 1, 0, 500.0f, 0.0f, 0.0f, 0.0f, 1.0f) == 0);
        CHECK(mv_s15_volley_choice(1, 0, 0, 800.0f, 0.0f, 0.5f, 0.3f, 1.0f) == 1);  /* stick */
        CHECK(mv_s15_volley_choice(1, 0, 1, 900.0f, 300.0f, 0.5f, 2.0f, 1.0f) == 0);
        CHECK(mv_s15_volley_choice(0, 0, 0, 0.0f, 0.0f, 0.1f, 0.0f, 1.0f) == 0);

        /* states 17/18: side flags, then hold when the sample is close */
        memset(&p, 0, sizeof p);
        memset(&w, 0, sizeof w);
        p.state = MV_READY_B; p.frames_in_state = 5; w.is_left_line = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_B && !out.side_flags_set);
        p.frames_in_state = 6;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_B && out.side_flags_set &&
              out.flag_right == 1 && out.flag_left == 0 && p.side_latched);
        w.frames_to_current = 19;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_HOLD);
        w.zone_near50 = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_B);
        memset(&p, 0, sizeof p);
        p.state = MV_READY_A; w.frames_to_nearest = 30; w.left_handed = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_A && !p.side_latched);
        w.frames_to_nearest = 29; w.sample_dz_negative = 1;
        CHECK(mv_next_state(&p, &cfg, &w, &out) == MV_READY_A && out.flag_right == 0 &&
              out.flag_left == 1);
    }
    if (!fails)
        printf("movement tests passed\n");
    return fails != 0;
}
