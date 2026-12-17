/* Self-test for swing_category.c on synthetic rows and inputs only (no game data). */
#include "swing_category.h"

#include <stdio.h>
#include <string.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++fails; } } while (0)

/* synthetic category ids */
enum { CAT_A = 1, CAT_B = 2, CAT_C = 3, CAT_ALT = 4 };

typedef struct {
    uint32_t available[4];   /* categories that have a clip */
    int n;
    uint32_t want_level;     /* only this preference level has the clip */
    int frames;              /* autoswing answer when > 0 */
    int calls;
} Fake;

static int fake_query(void *user, uint32_t category, uint32_t level, int autoswing, int frames)
{
    Fake *f = user;
    ++f->calls;
    (void)frames;
    for (int i = 0; i < f->n; ++i)
        if (f->available[i] == category && (f->want_level == 0 || level == f->want_level))
            return (autoswing && f->frames > 0) ? f->frames : 0;
    return -1;
}

static ScInputs base_inputs(void)
{
    ScInputs in;
    memset(&in, 0, sizeof in);
    in.is_human = 1;
    in.min_speed_left = in.min_speed_right = 1.0f;
    return in;
}

static void test_conditions(void)
{
    ScTuning t;
    sc_default_tuning(&t);
    ScInputs in = base_inputs();
    in.power = 0.5f;
    CHECK(sc_condition(SC_COND_FATALITY, &in, &t));
    in.sticky_rb = 1;
    CHECK(sc_condition(SC_COND_FATALITY, &in, &t));        /* RB but outside the net zone */
    in.in_net_zone = 1;
    CHECK(!sc_condition(SC_COND_FATALITY, &in, &t) && sc_condition(SC_COND_GO_TO_NET, &in, &t));
    in.sticky_rb = 0;
    in.power = 0.1f;                                        /* a tap (Finesse) is never a put-away */
    CHECK(!sc_condition(SC_COND_FATALITY, &in, &t));
    in.power = 0.9f;
    in.is_human = 0;
    in.ai_net_request = 1;
    CHECK(!sc_condition(SC_COND_FATALITY, &in, &t));

    in = base_inputs();
    in.min_speed_left = 5.0f;
    in.min_speed_right = 4.0f;                              /* the smaller line counts */
    CHECK(sc_condition(SC_COND_REACH_SLOW, &in, &t) && !sc_condition(SC_COND_REACH_FAST, &in, &t));
    in.manual_timing = 0.0f;
    CHECK(sc_condition(SC_COND_GOOD_REACH, &in, &t));
    in.manual_timing = 0.5f;                                /* late: outside (-0.3, 0.1) */
    CHECK(!sc_condition(SC_COND_GOOD_REACH, &in, &t));
    in.is_human = 0;                                        /* the AI ignores the window */
    CHECK(sc_condition(SC_COND_GOOD_REACH, &in, &t));
    in.min_speed_right = 4.6f;
    CHECK(sc_condition(SC_COND_BAD_REACH, &in, &t));
    in.manual_timing = 0.0f;
    CHECK(!sc_condition(SC_COND_BAD_REACH, &in, &t));

    in = base_inputs();
    in.timing_value = 0.2f;
    CHECK(sc_condition(SC_COND_BAD_TIMING, &in, &t));
    in.local_x = -500.0f;
    in.shot_id = SC_SHOT_TOPSPIN;
    CHECK(sc_condition(SC_COND_VOLLEY_FORWARD, &in, &t));
    in.team_mode_2 = 1;
    CHECK(!sc_condition(SC_COND_VOLLEY_FORWARD, &in, &t));
    in.volley_release = 0.6f;
    CHECK(sc_condition(SC_COND_GOOD_VOLLEY_RELEASE, &in, &t) &&
          !sc_condition(SC_COND_BAD_VOLLEY_RELEASE, &in, &t));
    in.is_baseline_fast_ball = 1;
    CHECK(sc_condition(SC_COND_IS_FAST_BALL, &in, &t));
    CHECK(sc_condition(SC_COND_NONE, &in, &t) && !sc_condition(0x12345678u, &in, &t));
}

static void test_mode_class(void)
{
    CHECK(sc_mode(0, 1, 1.0f) == 0);
    CHECK(sc_mode(1, 1, 0.0f) == 1 && sc_mode(1, 0, 0.6f) == 1 && sc_mode(1, 0, 0.4f) == 2);
    CHECK(sc_class(0, 1, 0, 0) == 5);
    CHECK(sc_class(1, 0, SC_SHOT_TOPSPIN, 0) == 4 && sc_class(1, 0, SC_SHOT_SLICE, 0) == 3);
    CHECK(sc_class(0, 0, SC_SHOT_DROP_SHOT, 0) == 2 && sc_class(0, 0, 0, 1) == 1 && sc_class(0, 0, 0, 0) == 0);
}

static void test_walk(void)
{
    ScTuning t;
    sc_default_tuning(&t);
    ScInputs in = base_inputs();
    const uint32_t levels[] = {8, 7, 6, 5, 4, 3};
    ScRow rows[] = {
        {CAT_A, 0, SC_COND_GO_TO_NET, 0, 0},     /* skipped: condition false */
        {CAT_B, 0, SC_COND_NONE, 0, 0},          /* condition true but no clip */
        {CAT_C, CAT_ALT, SC_COND_NONE, 0, 0},    /* no clip for C, the alternative has one */
        {CAT_A, 0, SC_COND_NONE, 0, 0},          /* never reached */
    };
    Fake f = {{CAT_ALT, CAT_A}, 2, 5, 0, 0};
    ScResult r = sc_walk(rows, 4, &in, &t, 0, 0, 0, 5, 8, fake_query, &f, levels, 6);
    CHECK(r.category == CAT_ALT && r.started && r.found && r.row == 2);

    /* nothing matches: the last row tried stays written and found is 0 */
    Fake none = {{0}, 0, 0, 0, 0};
    r = sc_walk(rows, 4, &in, &t, 0, 0, 0, 5, 8, fake_query, &none, levels, 6);
    CHECK(!r.found && !r.started && r.category == CAT_A && r.row == 3);
    CHECK(none.calls == 4 * 6);   /* B, C, ALT, A: every preference level each */

    /* autoswing: the clip is 6 frames away, within the limit 8 -> due, walk continues */
    Fake far = {{CAT_B}, 1, 0, 6, 0};
    r = sc_walk(rows, 2, &in, &t, 1, 0, 0, 5, 8, fake_query, &far, levels, 6);
    CHECK(r.autoswing_due && r.found && !r.started);
    /* an EasyAutoSwing row on a latched (button) request is queried normally */
    ScRow easy[] = {{CAT_B, 0, SC_COND_NONE, 0, 1}};
    r = sc_walk(easy, 1, &in, &t, 1, 1, 0, 5, 8, fake_query, &far, levels, 6);
    CHECK(r.started && !r.autoswing_due);
}

static void test_walk_frames(void)
{
    ScTuning t;
    sc_default_tuning(&t);
    ScInputs in = base_inputs();
    ScRow row = {CAT_A, 0, SC_COND_NONE, 0, 0};
    uint32_t level = 8;
    Fake f = {{CAT_A}, 1, 0, 6, 0};
    ScWalkFrame frame = {.reaction_time = 2, .frames_since_launch = 2,
                         .timing_base_frame = 29, .no_clip_frames = 7};
    CHECK(!sc_rally_active(0x8f903dfbu, 100, 100, 16));
    CHECK(!sc_rally_active(0x02315629u, 100, 99, 16));
    CHECK(sc_rally_active(0x8f903dfbu, INT32_MAX, INT32_MIN, 16));
    CHECK(!sc_rally_active(0, 0, 100, 17));
    CHECK(!sc_rally_active(0x8f903dfbu, 100, 101, 18));

    ScResult r = sc_walk_step(&frame, &row, 1, &in, &t, 1, 0, fake_query, &f, &level, 1);
    CHECK(!f.calls && r.row == -1 && frame.no_clip_frames == 1);
    in.is_human = 0;
    frame.rally_active = sc_rally_active(0x02315629u, 100, 101, 16);
    frame.timing_base_frame = 30;
    r = sc_walk_step(&frame, &row, 1, &in, &t, 1, 0, fake_query, &f, &level, 1);
    CHECK(!f.calls && r.row == -1 && frame.no_clip_frames == 0);
    frame.frames_since_launch++;
    r = sc_walk_step(&frame, &row, 1, &in, &t, 1, 0, fake_query, &f, &level, 1);
    CHECK(f.calls == 1 && r.found && !r.started && frame.autoswung);
    r = sc_walk_step(&frame, &row, 1, &in, &t, 1, 0, fake_query, &f, &level, 1);
    CHECK(f.calls == 2 && r.started && frame.autoswung);
    f.n = 0;
    frame.timing_base_frame = 29;
    frame.no_clip_frames = 5;
    r = sc_walk_step(&frame, &row, 1, &in, &t, 1, 0, fake_query, &f, &level, 1);
    CHECK(!r.found && frame.no_clip_frames == 6);
    frame.timing_base_frame = 30;
    r = sc_walk_step(&frame, &row, 1, &in, &t, 1, 0, fake_query, &f, &level, 1);
    CHECK(!r.found && frame.no_clip_frames == 6);
}

static void test_clip_query_flags(void)
{
    ScTuning t;
    sc_default_tuning(&t);
    ScInputs in = base_inputs();
    ScWalkFrame f = {.rally_active = 1, .preference = 42, .player_8c = 1, .partner_8c = 1};
    ScRow row = {CAT_A, CAT_ALT, SC_COND_NONE, 0, 0};
    uint32_t levels[] = {8, 7, 6};
    Fake q = {{CAT_ALT}, 1, 7, 8, 0};
    in.clip_locked = 1;
    ScResult r = sc_walk_step(&f, &row, 1, &in, &t, 1, 0, fake_query, &q, levels, 3);
    CHECK(!q.calls && !r.found && r.category == CAT_ALT && f.preference == 42);
    in.clip_locked = 0;
    in.point_ended = 1;
    r = sc_walk_step(&f, &row, 1, &in, &t, 1, 0, fake_query, &q, levels, 3);
    CHECK(!q.calls && !r.found && f.player_8c && f.partner_8c);

    in.point_ended = 0;
    r = sc_walk_step(&f, &row, 1, &in, &t, 1, 0, fake_query, &q, levels, 3);
    CHECK(q.calls == 6 && r.found && !r.started && !f.autoswung && f.preference == 6);
    in.is_inside_out = in.flag_bd2 = 1;
    t.bd2.limit = 7; /* distinguish precedence even though shipped limits tie */
    r = sc_walk_step(&f, &row, 1, &in, &t, 1, 0, fake_query, &q, levels, 3);
    CHECK(f.autoswung && !r.started && f.player_8c && f.partner_8c);
    r = sc_walk_step(&f, &row, 1, &in, &t, 1, 0, fake_query, &q, levels, 3);
    CHECK(r.started && f.preference == 7 && !f.player_8c && f.partner_8c);
    in.team_mode_2 = 1;
    f.player_8c = 1;
    r = sc_walk_step(&f, &row, 1, &in, &t, 1, 0, fake_query, &q, levels, 3);
    CHECK(r.started && !f.player_8c && !f.partner_8c);
}

typedef struct {
    ScClipCandidate clip;
    ScClipPlayback playback;
} ClipFixture;

static int query_candidate(void *user, uint32_t category, uint32_t level, int automatic, int window)
{
    ClipFixture *fixture = user;
    CHECK(category == CAT_A && level == 8);
    return sc_clip_decide(&fixture->clip, automatic, window, 0, &fixture->playback);
}

static void test_clip_ranking(void)
{
    ScFit fits[] = {
        {.key = 1, .accepted = 1, .score = {1, 1, 1, 1}},
        {.key = 2, .accepted = 1, .score = {0, 0, 0, 2}},
        {.key = 3, .slot = 4, .accepted = 1, .score = {1, 1, 1, 1},
         .trimmed = 1, .segment = {0.5f, 1.5f}, .interval = {{0.25f, 0.75f}, {2, 4}},
         .frame_base = 7, .frame_delta = 2.75f}
    };
    ScRankedClip w = {0};
    CHECK(sc_rank_clips(0, fits, 2, &w) == 0); /* three better lanes cannot offset one worse */
    CHECK(sc_rank_clips(1, fits, 2, &w) == 0);
    CHECK(sc_rank_clips(0, fits, 3, &w) == 2 && w.valid && w.key == 3);
    CHECK(w.blend == 0.5f && w.second == 4 && w.playback == 9.75f);
    ScClipCandidate c = {.enabled = 1, .valid = w.valid, .slot_id = w.slot,
                         .key_lo = 1, .key_hi = 21, .base = 6,
                         .blend = w.blend, .playback = w.playback};
    ScClipPlayback playback = {0};
    CHECK(sc_clip_decide(&c, 1, 5, 0, &playback) == 0);
    CHECK(playback.selected_slot == 4 && playback.published_frame == 9);
    fits[1].score[3] = 0;
    CHECK(sc_rank_clips(0, fits, 3, &w) == 1);
    CHECK(sc_rank_clips(1, fits, 3, &w) == 2);
    fits[2].accepted = 0;
    CHECK(sc_rank_clips(1, fits, 3, &w) == 0);
    CHECK(sc_rank_clips(2, fits, 3, &w) == -1 && !w.valid && w.key == 1);
    CHECK(sc_rank_clips(0, NULL, 0, &w) == -1 && !w.valid);
}

static void test_clip_flags(void)
{
    const uint32_t keys[32] = {[0] = 17, [2] = 23, [31] = 42};
    uint32_t output = 99;
    ScClipBinding binding = {1, keys, &output};
    ScClipFlags flags = {.bindings = &binding, .count = 1, .mode_column = 0,
                         .masks = {3, 4, 8}, .a = 7, .b = 8, .c = 9};
    uint32_t row[] = {0, 0};
    ScClipCandidate clip = {.enabled = 1, .valid = 1, .qualifiers = row};
    ScClipPlayback playback = {.flags = &flags};
    CHECK(sc_clip_decide(&clip, 0, 3, 1, &playback) == -1 && output == 99);
    CHECK(sc_clip_decide(&clip, 0, 3, 0, &playback) == 0 && output == 0);
    CHECK(!flags.any && flags.a == 7 && flags.b == 8 && flags.c == 9);
    row[0] = 15;
    row[1] = 0x80000004u;
    sc_resolve_clip_flags(&flags, row);
    CHECK(output == 23 && flags.any && flags.a && !flags.b && !flags.c);
    row[0] = 12;
    row[1] = 0x80000000u;
    sc_resolve_clip_flags(&flags, row);
    CHECK(output == 42 && flags.any && !flags.a && !flags.b && flags.c);
    row[0] = 8;
    row[1] = 1;
    sc_resolve_clip_flags(&flags, row);
    CHECK(output == 17 && flags.any && !flags.a && flags.b && !flags.c);
    row[0] = 1;
    sc_resolve_clip_flags(&flags, row);
    CHECK(!flags.any && !flags.a && flags.b && !flags.c);
}

static void test_clip_decision(void)
{
    ClipFixture fixture = {
        .clip = {.enabled = 1, .valid = 1, .key_lo = 1, .key_hi = 21, .blend = 0.51f,
                 .base = 6, .playback = 9.75f, .slot_id = 2, .angle_left = -0.25f, .angle_right = 0.5f},
        .playback = {.previous_frame = 9, .last_frame = 8, .selected_slot = -1}
    };
    ScClipPlayback *p = &fixture.playback;
    ScClipCandidate *c = &fixture.clip;
    ScClipCandidate sample = *c;
    sample.blend = 1.25f;
    CHECK(sc_clip_event_delay(&sample) == 20);
    sample.blend = -0.25f;
    CHECK(sc_clip_event_delay(&sample) == -10);
    sample.key_hi = sample.key_lo;
    CHECK(sc_clip_event_delay(&sample) == -5);
    /* The unrounded 5.2 is outside the window, even though the returned delay is 5. */
    CHECK(sc_clip_decide(c, 1, 5, 0, p) == 5 && !p->dirty);
    ScInputs in = base_inputs();
    ScTuning tuning;
    sc_default_tuning(&tuning);
    ScWalkFrame frame = {.rally_active = 1, .player_8c = 1};
    ScRow row = {CAT_A, 0, SC_COND_NONE, 0, 0};
    uint32_t level = 8;
    ScResult r = sc_walk_step(&frame, &row, 1, &in, &tuning, 1, 0, query_candidate, &fixture, &level, 1);
    CHECK(!r.started && r.autoswing_due && !p->dirty && frame.player_8c);
    r = sc_walk_step(&frame, &row, 1, &in, &tuning, 1, 0, query_candidate, &fixture, &level, 1);
    CHECK(r.started && p->dirty && !frame.player_8c && p->channel == 0);
    CHECK(p->published_frame == 7 && p->selected_slot == 2);
    CHECK(p->angle_left == -0.25f && p->angle_right == 0.5f);

    p->dirty = 0;
    p->previous_frame = 8;
    p->last_frame = 9;
    c->blend = 0.5f;
    c->angle_left = -1;
    c->slot_id = -1;
    CHECK(sc_clip_decide(c, 1, 5, 1, p) == 5 && !p->dirty);
    CHECK(sc_clip_decide(c, 0, 5, 1, p) == -1 && !p->dirty);
    CHECK(sc_clip_decide(c, 1, 5, 0, p) == 0 && p->dirty && p->channel == 1);
    CHECK(p->published_frame == 8 && p->selected_slot == -1 && p->angle_left == -0.25f);
    p->dirty = 0;
    c->valid = 0;
    CHECK(sc_clip_decide(c, 0, 3, 0, p) == -1 && !p->dirty);
    c->valid = 1;
    c->enabled = 0;
    CHECK(sc_clip_decide(c, 1, 5, 0, p) == -1 && !p->dirty);
}

static void test_g8(void)
{
    /* request modes */
    CHECK(sc_request_autoswing_call(1, 0) == 0 && sc_request_autoswing_call(0, 1) == 0);
    CHECK(sc_request_autoswing_call(0, 0) == 1);
    CHECK(sc_mode(sc_request_autoswing_call(0, 0), sc_timing_state_d10(0, 1.0f, 0.0f), 0.0f) == 1);
    CHECK(sc_mode(1, sc_timing_state_d10(1, 1.0f, 0.0f), 0.0f) == 2);   /* volley reads 7B4 */
    CHECK(sc_mode(1, 0, 1.0f) == 1);                                     /* SlowDown -> Good */

    /* evaluations */
    CHECK(sc_eval_auto_swing(60.0f, 4.9f) == 1.0f && sc_eval_auto_swing(59.0f, 1.0f) == 0.0f);
    CHECK(sc_eval_auto_swing(90.0f, 5.0f) == 0.0f);
    CHECK(sc_eval_auto_volley_swing(59.0f, 0.1f) == 0.0f && sc_eval_auto_volley_swing(60.0f, 0.2f) == 1.0f);
    CHECK(sc_eval_auto_volley_swing(40.0f, 0.8f) == 1.0f && sc_eval_auto_volley_swing(39.0f, 0.8f) == 0.0f);
    CHECK(sc_eval_auto_volley_swing(25.0f, 1.0f) == 1.0f);
    CHECK(sc_eval_fast_net(39.0f, 174.0f, 0.0f) == 1.0f && sc_eval_fast_net(40.0f, 10.0f, 1.0f) == 0.0f);
    CHECK(sc_eval_fast_baseline(399.0f, 1.0f) == 1.0f && sc_eval_fast_baseline(151.0f, 0.0f) == 0.0f);
    CHECK(sc_eval_fast_return(300.0f, 0.5f) == 0.0f && sc_eval_fast_return(299.0f, 0.5f) == 1.0f);
    CHECK(sc_eval_perfect_shot(-0.1f) == 1.0f && sc_eval_perfect_shot(0.1f) == 0.0f);

    /* fast-ball flags and the synthesized auto swing */
    CHECK(sc_fast_ball(1, 0, 64, 299.0f, 100.0f) == SC_FAST_RETURN);
    CHECK(sc_fast_ball(1, 0, 65, 10.0f, 100.0f) == SC_FAST_NONE);
    CHECK(sc_fast_ball(0, 1, 34, 199.0f, 100.0f) == SC_FAST_NET);
    CHECK(sc_fast_ball(0, 0, 49, 249.0f, 100.0f) == SC_FAST_BASELINE);
    CHECK(sc_fast_ball(0, 0, 10, 10.0f, 240.0f) == SC_FAST_NONE);
    CHECK(sc_synth_auto_swing(SC_FAST_RETURN, 0, 0, 1.0f, 0.0f, 0.0f));
    CHECK(!sc_synth_auto_swing(SC_FAST_NET, 1, 1, 0.0f, 0.0f, 1.0f));    /* doubles excluded */
    CHECK(sc_synth_auto_swing(SC_FAST_NET, 1, 0, 0.0f, 0.0f, 1.0f));
    CHECK(!sc_synth_auto_swing(SC_FAST_BASELINE, 0, 0, 1.0f, 0.0f, 1.0f));

    /* autoswing gate and the 12-frame commit */
    CHECK(!sc_autoswing_gate(-1.0f, 0, 0, 0, SC_FAST_NONE));
    CHECK(sc_autoswing_gate(-0.99f, 0, 0, 0, SC_FAST_NONE));
    CHECK(sc_autoswing_gate(-3.0f, 0, 0, 1, SC_FAST_NONE));
    CHECK(sc_auto_commit(12) && !sc_auto_commit(13));

    /* AI */
    CHECK(!sc_ai_fatality_first(2) && sc_ai_fatality_first(3) && sc_ai_fatality_first(5));
    CHECK(sc_ai_release_limit(0, 0) == 18 && sc_ai_release_limit(0, 1) == 28 && sc_ai_release_limit(1, 1) == 20);
    CHECK(sc_ai_release(0, 18) && sc_ai_release(17, 18) && !sc_ai_release(18, 18) && !sc_ai_release(-1, 18));

    /* charge: tiers start at 12 and 53 frames, full at 75, Fatality needs power > 0.15 (12 frames) */
    CHECK(sc_charge_power(0) == 0.0f && sc_charge_power(75) == 1.0f && sc_charge_power(200) == 1.0f);
    CHECK(sc_power_tier(sc_charge_power(11)) == 0 && sc_power_tier(sc_charge_power(12)) == 1);
    CHECK(sc_power_tier(sc_charge_power(52)) == 1 && sc_power_tier(sc_charge_power(53)) == 2);
    ScTuning t;
    sc_default_tuning(&t);
    ScInputs in = base_inputs();
    in.power = sc_charge_power(11);
    CHECK(!sc_condition(SC_COND_FATALITY, &in, &t));
    in.power = sc_charge_power(12);
    CHECK(sc_condition(SC_COND_FATALITY, &in, &t));
    /* the FlatFinesse class means power < 0.15, so its Fatality row can never pass */
    CHECK(sc_class(0, 0, 0, sc_charge_power(11) < 0.15f) == 1);
}

static void test_sweep(void)
{
    ScSweep in = {0};
    ScFit fit = {0};
    for (int i = 0; i < 4; ++i) {
        in.max_x[i] = in.max_z[i] = 2;
        in.min_x[i] = in.min_z[i] = -2;
    }
    in.a[1][3] = in.offsets[1][3] = 16;
    sc_sweep_fit(0, &in, &fit);
    CHECK(fit.accepted && fit.trimmed && fit.frame_delta == 15);
    CHECK(fit.segment[0] == 15.0f/16 && fit.segment[1] == fit.segment[0]);
    in.offsets[1][1] = 16;
    sc_sweep_fit(0, &in, &fit);
    CHECK(fit.accepted && fit.score[0] == 0 && fit.frame_delta == 0);
    sc_sweep_fit(1, &in, &fit);
    CHECK(fit.accepted && fit.score[3] == 15 && fit.frame_delta == 15);
    in.min_z[2] = 0;
    sc_sweep_fit(1, &in, &fit);
    CHECK(!fit.accepted && fit.score[3] == 15);
    in.min_z[2] = -2;
    in.b[1][3] = 16;
    sc_sweep_fit(0, &in, &fit);
    CHECK(!fit.accepted);
}

static void test_untrimmed_fit(void)
{
    ScSweep in = {0};
    ScFit fit = {0};
    for (int i = 0; i < 4; ++i) {
        in.max_x[i] = in.max_z[i] = 2;
        in.min_x[i] = in.min_z[i] = -2;
    }
    in.a[1][3] = 16;
    in.b[1][3] = 8;
    in.b[0][1] = in.b[1][1] = 100;
    in.b[0][0] = -1;
    in.b[1][0] = 3;
    sc_untrimmed_fit(0, &in, &fit);
    CHECK(fit.accepted && !fit.trimmed && fit.score[0] == 0);
    CHECK(fit.segment[0] == 0.125f && fit.segment[1] == 0.25f);

    /* The X window closes at time 6. The saved time interpolates again. */
    sc_untrimmed_fit(1, &in, &fit);
    CHECK(fit.accepted && fit.score[0] == 6);
    CHECK(fit.segment[0] == 4.5f/16 && fit.segment[1] == 4.5f/8);

    /* All offsets tie. Latest-time keeps the first, distance the last. */
    in.b[0][0] = in.b[1][0] = 0;
    in.b[1][3] = 16;
    in.offsets[1][3] = 16;
    sc_untrimmed_fit(1, &in, &fit);
    CHECK(fit.accepted && fit.frame_delta == 0);
    sc_untrimmed_fit(0, &in, &fit);
    CHECK(fit.accepted && fit.frame_delta == 15);
    in.b[0][2] = in.b[1][2] = 2;
    sc_untrimmed_fit(0, &in, &fit);
    CHECK(!fit.accepted && fit.frame_delta == 15);
}

static void test_candidate(void)
{
    ScSweep in = {0};
    ScFit fit = {0};
    float key[] = {0, 8, 0, 16}, slot[] = {0, 8, 4, 12};
    ScClipRanges r = {{2, 6}, key, slot, 0};
    for (int i = 0; i < 4; ++i) {
        in.max_x[i] = in.max_z[i] = 2;
        in.min_x[i] = in.min_z[i] = -1;
    }
    in.a[1][3] = 16;
    in.b[1][3] = 8;
    in.b[0][2] = in.b[1][2] = 1;
    in.offsets[0][3] = 7;
    in.offsets[1][3] = 23;
    sc_fit_candidate(1, &in, &r, &fit);
    CHECK(fit.accepted && fit.trimmed && fit.frame_base == 7);
    CHECK(fit.interval[0][0] == 0 && fit.interval[0][1] == 1);
    CHECK(fit.frame_delta == 8 && fit.score[0] == 16);
    r.mirror_z = 1;
    sc_fit_candidate(1, &in, &r, &fit);
    CHECK(!fit.accepted && in.min_z[0] == -1);
    r.mirror_z = 0;
    slot[0] = 7;
    sc_fit_candidate(1, &in, &r, &fit);
    CHECK(!fit.accepted);
    r.key_row = NULL;
    sc_fit_candidate(1, &in, &r, &fit);
    CHECK(fit.accepted && !fit.trimmed);
}

static void test_transition_gate(void)
{
    ScEventSource from = {0, 1, 4, 2, 1, 1, 0};
    int16_t matrix[] = {-1, 0, 1};
    ScEventRule rules[] = {{0x575896F4u, 7, 2}, {0x575896F4u, 5, 2}};
    CHECK(sc_transition_allowed(&from, 0, 0, matrix, 3, 1, rules, 2));
    from.linked_count = 2;
    CHECK(!sc_transition_allowed(&from, 0, 0, matrix, 3, 1, rules, 2));
    from.event = 1;
    CHECK(sc_transition_allowed(&from, 0, 1, matrix, 3, 1, rules, 2));
    CHECK(!sc_transition_allowed(&from, 0, 0, matrix, 3, 1, rules, 2));
    from.split = 0;
    CHECK(!sc_transition_allowed(&from, 0, 1, matrix, 3, 1, rules, 2));
    from.event = 7;
    from.row = 1;
    CHECK(sc_transition_allowed(&from, 0, 2, matrix, 3, 1, rules, 2));
    rules[0].tag = 0;
    CHECK(!sc_transition_allowed(&from, 0, 2, matrix, 3, 1, rules, 2));
}

static void test_layer_selection(void)
{
    ScLayer a = {1, 0, 5, -0.0f, 0, UINT16_MAX};
    ScLayer b = {-1, 5, 30, 0.75f, 0x7C161A2Bu, UINT16_MAX};
    ScLayer c = {0, 0, 90, -1, 0, 0};
    const ScLayer *stack[] = {&a, &b, &c, &a};
    int indices[4];
    CHECK(sc_layer_index(stack, 3, 5, 1) == 1);
    CHECK(sc_layer_index(stack, 3, 5, 0) == 2);
    CHECK(sc_layer_index(stack, 3, 31, 1) == -1);
    CHECK(sc_layer_index(stack, 3, 30, 1) == 1);
    CHECK(sc_layer_walk(stack, 4, 0, indices) == 1 && indices[0] == 3);
    CHECK(sc_layer_walk(stack, 4, 1, indices) == 3 && indices[2] == 1);
    CHECK(sc_layer_weight(&a, 0.5f) == 0.5f);
    CHECK(sc_layer_weight(&b, 0.5f) == 0.75f);
    CHECK(sc_idle_before(&b, 5, 4.5f));
    CHECK(!sc_idle_before(&b, 5, 5));
    CHECK(!sc_idle_before(&c, 5, 0));
    ScIdleFlags flags = {2, 3, 17};
    sc_idle_flags(&flags, &b, 5, 5, 0, -799, 201, 0xDA554856u);
    CHECK(flags.fc0 == 2 && flags.fc1 == 3 && flags.value_3bc == 17);
    sc_idle_flags(&flags, &b, 5, 4, 0, -799, 201, 0xDA554856u);
    CHECK(flags.fc0 == 1 && flags.fc1 == 0 && flags.value_3bc == 40);
    sc_idle_flags(&flags, &b, 5, 4, 0, -799, 201, 0x750B5A10u);
    CHECK(flags.fc0 == 0 && flags.fc1 == 1);
}

static void test_motion_keys(void)
{
    float times[64], points[64][4] = {0};
    for (int i = 0; i < 64; ++i) {
        times[i] = 2.0f*i;
        points[i][0] = (float)i;
        points[i][1] = -(float)i;
    }
    ScMotionLayer layer = {times, 64, points};
    ScMotionKey keys[] = {
        {.id = 1, .time = {130, 140}},
        {.id = 2, .range = {0, 10}, .time = {-2, 8}},
        {.id = 3, .time = {119, 120}, .layer = 255}
    };
    float origin[] = {1, 2, 3}, segments[3][2][4];
    ScBox boxes[3];
    CHECK(sc_motion_keys(keys, 3, &layer, 1, origin, 10, segments, boxes) == 2);
    CHECK(keys[0].id == 3 && keys[1].id == 2);
    CHECK(segments[0][0][0] == 63.5f && segments[0][0][3] == 69.5f);
    CHECK(segments[0][1][0] == 64 && segments[0][1][3] == 70);
    CHECK(keys[1].time[0] == 0 && keys[1].range[0] == 2 && keys[1].range[1] == 10);
    CHECK(boxes[1].low[1] == -10 && boxes[1].high[1] == -6);
    layer.count = 0;
    CHECK(sc_motion_keys(keys, 2, &layer, 1, origin, 10, segments, boxes) == 0);
}

static void test_contact_slots(void)
{
    const float points[][4] = {{0,0,4,0}, {4,4,0,8}};
    const float motion[][2][4] = {{{1,2,0,1}, {2,3,0,2}}};
    ScContactInput in = {{1,2,1,7}, {1,1,1,1}, {1,1,1,1}, 1,1,1,0};
    ScStrip strip = {points, 2};
    ScContactEvent event = {1, 1, motion};
    ScGridRange range = {-1,-1};
    ScContactSlot slots[2] = {0};
    CHECK(sc_contact_slots(&in, &strip, 1, &event, 1, slots, 1, 1, &range) == -1);
    CHECK(range.begin == -1);
    CHECK(sc_contact_slots(&in, &strip, 1, &event, 1, slots, 2, 1, &range) == 2);
    CHECK(range.begin == 1 && range.end == 2);
    CHECK(slots[1].offsets[0][0] == -1 && slots[1].offsets[1][2] == -1);
    CHECK(slots[1].offsets[0][1] == 0 && slots[1].offsets[1][3] == 6);
    CHECK(slots[1].segment[0][0] == -3 && slots[1].segment[1][1] == -3);
    CHECK(slots[1].box.low[0] == -6 && slots[1].box.high[0] == -3);
    CHECK(slots[1].box.low[3] == 0 && slots[1].box.high[3] == 5);
    CHECK(sc_contact_slots(&in, &strip, 1, &event, 1, slots, 2, 2, &range) == 2);
    range.begin = -1;
    CHECK(sc_contact_slots(NULL, &strip, 1, &event, 1, slots, 2, 2, &range) == 2);
    CHECK(range.begin == 2 && range.end == 2);
}

static void test_grid_collection(void)
{
    ScBox key = {{0,0,0,11}, {1,1,1,50}};
    ScBox boxes[] = {{{0,0,0,11}, {1,1,1,11}}, {{1,1,1,40}, {2,2,2,41}}};
    ScGridTarget targets[] = {{0,1}, {0,0}};
    int16_t matrix[] = {0};
    ScEventRule rule = {0x575896F4u, 5, 0};
    ScClipGrid grid = {boxes, targets, 2, matrix, 1, 1, &rule, 1};
    ScEventSource source = {0};
    float margin[4] = {0,0,0,1};
    ScGridRange ranges[257];
    uint16_t out[SC_GRID_LIMIT];
    for (int i = 0; i < 256; ++i)
        ranges[i] = (ScGridRange){0,1};
    ranges[256] = (ScGridRange){1,2};
    CHECK(sc_collect_slots(&grid, ranges, 257, &source, &key, margin, 0, 0, out) == 0);
    CHECK(sc_collect_slots(&grid, ranges+1, 256, &source, &key, margin, 0, 0, out) == 1);
    CHECK(out[0] == 1);

    /* A time margin cannot admit a key that starts beyond the horizon. */
    targets[0].event = 0;
    CHECK(sc_collect_slots(&grid, ranges, 1, &source, &key, margin, 0, 0x2994504E, out) == 0);
    ranges[0].end = 2;
    CHECK(sc_collect_slots(&grid, ranges, 2, &source, &key, margin, 1, 0x2994504E, out) == 2);
    CHECK(out[0] == 0 && out[1] == 0);
    CHECK(sc_collect_slots(&grid, ranges, 2, &source, &key, margin, 0, 0, out) == 3);
    CHECK(out[0] == 0 && out[1] == 1 && out[2] == 0);
}

int main(void)
{
    test_layer_selection();
    test_motion_keys();
    test_contact_slots();
    test_grid_collection();
    test_transition_gate();
    test_candidate();
    test_untrimmed_fit();
    test_sweep();
    test_conditions();
    test_g8();
    test_mode_class();
    test_walk();
    test_walk_frames();
    test_clip_query_flags();
    test_clip_decision();
    test_clip_flags();
    test_clip_ranking();
    if (fails)
        return 1;
    printf("swing_category ok\n");
    return 0;
}
