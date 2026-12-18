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

static void check_button_stamps(void)
{
    const uint32_t shots[] = {TS4_ID_FLAT, TS4_ID_TOPSPIN, TS4_ID_SLICE, TS4_ID_LOB};
    const uint8_t none[4] = {0};
    Ts4ShotStamps stamps = {0};
    for (int i = 0; i < 4; ++i) {
        uint8_t edge[4] = {0};
        edge[i] = 1;
        ts4_stamp_edges(&stamps, 91 + i, edge, none);
        ts4_stamp_edges(&stamps, 110 + i, none, edge);
    }
    ts4_stamp_edges(&stamps, 200, none, none);
    for (int i = 0; i < 4; ++i) {
        Ts4ShotOffsets o = {0, 0, 1, 1};
        uint8_t held[4] = {0};
        held[i] = held[3] = 1;
        ts4_capture_press(&o, &stamps, held, 100, 1);
        assert(o.press == i - 9 && !o.press_pending && o.release_pending);
        ts4_capture_release(&o, &stamps, shots[i], 100, 1);
        assert(o.release == 10 + i && !o.release_pending && o.press == i - 9);
    }
    Ts4ShotOffsets o = {3, 4, 1, 1};
    ts4_capture_press(&o, &stamps, none, 100, 1);
    ts4_capture_release(&o, &stamps, TS4_ID_SMASH, 100, 1);
    assert(o.press == 3 && o.release == 4 && !o.press_pending && !o.release_pending);
    o.release_pending = 1;
    ts4_capture_release(&o, &stamps, TS4_ID_FLAT, 100, 0);
    assert(o.press == 0 && o.release == 4 && !o.release_pending);
    stamps.release[0] = INT32_MIN;
    ts4_capture_release(&o, &stamps, TS4_ID_FLAT, INT32_MAX, 1);
    assert(o.release == 1);
}

static void check_interrupt(void)
{
    assert(ts4_stop_selected(1, 90, 90, 0, 0));
    assert(!ts4_stop_selected(1, 90, 91, 1, 1));
    assert(ts4_stop_selected(0, 90, 91, 1, 1));
    assert(!ts4_stop_selected(0, 90, 90, 0, 1));

    Ts4RunningSwing s = {.state = TS4_SWING_RUNNING};
    Ts4InterruptActions a = ts4_swing_interrupt(&s, 0, 0, 1, 1, 1, -0.25f, 1);
    assert(!a.receiver && a.update_zone && a.notify);
    assert(a.copy_state && a.plan && a.release_aiming && !a.clear_channels);
    assert(s.charge.committed && s.manual_timing == -0.25f && s.grade == ts4_crc32("Good"));
    a = ts4_swing_interrupt(&s, 0, 1, 1, 1, 1, 0.75f, 0);
    assert(a.receiver && !a.update_zone && !a.notify);
    assert(a.plan && !a.release_aiming && s.manual_timing == -0.25f);
    s.charge.committed = 0;
    a = ts4_swing_interrupt(&s, 1, 0, 0, 1, 0, 0.75f, 1);
    assert(a.plan && !s.charge.committed);
    s.state = 0xafaf1093u;
    a = ts4_swing_interrupt(&s, 0, 0, 0, 0, 1, 0, 1);
    assert(a.clear_channels && !a.copy_state && !a.plan && !a.release_aiming);
    s.state = TS4_SWING_ABORT;
    a = ts4_swing_interrupt(&s, 0, 0, 0, 0, 1, 0, 1);
    assert(!a.clear_channels && !a.plan);
}

int main(void)
{
    check_interrupt();
    compare_trigger();
    check_button_stamps();
    Ts4RunningSwing s = {.state = TS4_SWING_RUNNING};
    ts4_charge_start(&s.charge);
    Ts4SwingFrame f = {.clip_playing = 1, .contact_frame = 120, .clock_frame = 100,
                       .lead_frames = 12, .risk_held = 1, .timing = 0.5f, .last_launch = 90};
    const uint8_t press[4] = {0, 1, 0, 0}, none[4] = {0};
    ts4_stamp_edges(&f.stamps, 100, press, none);
    ts4_latch_update(&f.latched_shot, press, &f.released);
    s.offsets.release_pending = 1;
    Ts4SwingActions a = ts4_running_swing_step(&s, &f);
    assert(a.refresh && a.copy_state && !a.plan && !a.sample_release);
    assert(s.charge.frames == 1 && s.risk_frames == 1);

    f.clock_frame = 101;
    f.timing = -0.3f;
    /* A goes down when B comes up. Use the B release, not the new A level. */
    const uint8_t flat[4] = {1, 0, 0, 0};
    ts4_stamp_edges(&f.stamps, 101, flat, press);
    ts4_latch_update(&f.latched_shot, flat, &f.released);
    assert(f.released && f.latched_shot == TS4_ID_TOPSPIN);
    a = ts4_running_swing_step(&s, &f);
    assert(a.sample_release && !a.refresh && !a.copy_state && !a.plan);
    assert(s.manual_timing == -0.3f && s.grade == ts4_crc32("Good"));
    assert(s.charge.frames == 1 && s.risk_frames == 1);
    assert(!s.offsets.release_pending && s.offsets.release == 11);
    f.clock_frame = 108;
    f.timing = 0.5f;
    a = ts4_running_swing_step(&s, &f);
    assert(a.copy_state && a.plan && !a.sample_release && !a.refresh);
    assert(s.manual_timing == -0.3f && s.state == TS4_SWING_DONE);
    a = ts4_running_swing_step(&s, &f);
    assert(!a.copy_state && !a.plan && !a.sample_release && !a.refresh);

    /* A release on the trigger frame takes the automatic path. */
    s = (Ts4RunningSwing){.state = TS4_SWING_RUNNING};
    a = ts4_running_swing_step(&s, &f);
    assert(s.offsets.release == 0);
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
