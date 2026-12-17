/* Human swing timing, including a comparison with the matched trigger. */
#include "shot_select.h"
#include "../../src/xbox360/me_swing_now_88662458.c"
#include <assert.h>

static void compare_trigger(void)
{
    PlayerState state = {0};
    Clock clock = {.now = 100};
    Match match = {.clock = &clock};
    PlayerTuning tuning = {0};
    PlayerCtx ctx = {.tuning = &tuning, .match = &match, .state = &state};
    Player player = {.ctx = &ctx};
    Ts4SwingFrame f = {.clip_playing = 1, .clock_frame = clock.now, .timing = 0.25f};
    for (int lead = 0; lead <= 24; ++lead) {
        f.lead_frames = tuning.swing_window = lead;
        for (int frame = -1; frame <= 141; ++frame) {
            f.contact_frame = state.contact.frame = frame == 141 ? INT32_MAX : frame;
            Ts4RunningSwing s = {.state = TS4_SWING_RUNNING};
            Ts4SwingActions a = ts4_running_swing_step(&s, &f);
            assert(a.plan == fn_88662458(&player));
            assert(a.plan == s.charge.committed);
            assert(a.refresh == !a.plan && a.copy_state);
            assert(s.state == (a.plan ? TS4_SWING_DONE : TS4_SWING_RUNNING));
        }
    }
}

int main(void)
{
    compare_trigger();
    Ts4RunningSwing s = {.state = TS4_SWING_RUNNING};
    ts4_charge_start(&s.charge);
    Ts4SwingFrame f = {.clip_playing = 1, .contact_frame = 120, .clock_frame = 100,
                       .lead_frames = 12, .risk_held = 1, .timing = 0.5f, .release_timing = -0.3f};
    Ts4SwingActions a = ts4_running_swing_step(&s, &f);
    assert(a.refresh && a.copy_state && !a.plan && !a.sample_release);
    assert(s.charge.frames == 1 && s.risk_frames == 1);

    f.clock_frame = 101;
    f.released = 1;
    a = ts4_running_swing_step(&s, &f);
    assert(a.sample_release && !a.refresh && !a.copy_state && !a.plan);
    assert(s.manual_timing == -0.3f && s.grade == ts4_crc32("Good"));
    assert(s.charge.frames == 1 && s.risk_frames == 1);
    f.clock_frame = 108;
    a = ts4_running_swing_step(&s, &f);
    assert(a.copy_state && a.plan && !a.sample_release && !a.refresh);
    assert(s.manual_timing == -0.3f && s.state == TS4_SWING_DONE);
    a = ts4_running_swing_step(&s, &f);
    assert(!a.copy_state && !a.plan && !a.sample_release && !a.refresh);

    /* A release on the trigger frame takes the automatic path. */
    s = (Ts4RunningSwing){.state = TS4_SWING_RUNNING};
    a = ts4_running_swing_step(&s, &f);
    assert(a.plan && !a.sample_release && s.manual_timing == 0.5f);
    assert(s.charge.committed && !s.risk_frames);

    /* Without a clip, only the uncommitted counter/refresh path runs. */
    s = (Ts4RunningSwing){.state = TS4_SWING_RUNNING};
    f.clip_playing = 0;
    a = ts4_running_swing_step(&s, &f);
    assert(s.state == TS4_SWING_DONE && !s.charge.committed);
    assert(!a.plan && a.refresh && a.copy_state && !a.sample_release);
    assert(s.risk_frames == 1 && s.charge.frames == 0);
    return 0;
}
