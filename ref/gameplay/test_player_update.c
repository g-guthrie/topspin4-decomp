/* Run the actual draft with probes in place of the controller's callees.
 * The host uses native pointers. The Xbox compiler checks the 32-bit layout. */
#include "../../src/xbox360/drafts/gp3_player_update_886BF360.c"
#include "shot_select.h"
#include <assert.h>
#include <stddef.h>
#include <string.h>

static char trace[16];
static unsigned calls;
static PlayerCtx owner, other;
static Byte aiming, receiver;

static void record(char event)
{
    assert(calls + 1 < sizeof trace);
    trace[calls++] = event;
    trace[calls] = 0;
}

void ga3_update_sub_controller_8867DEF0(void *sub) { assert(sub == owner.sub); record('a'); }
void fn_8867DF68(void *sub) { assert(sub == owner.sub); record('b'); }
void ts4_player_update_stat_curves_8869D720(PlayerCtx *p) { assert(p == &owner); record('s'); }
void fn_886BF260(Controller *c) { assert(c->owner == &owner); record('p'); }
void ts4_select_approach_hash_886782D0(Controller *c) { assert(c->owner == &owner); record('h'); }

Byte fn_8826ACB8(void *registry, const Hash *key)
{
    if (registry == owner.registry) {
        assert(*key == ts4_crc32("Aiming"));
        record('A');
        return aiming;
    }
    assert(registry == other.registry && *key == ts4_crc32("Receiver"));
    record('R');
    return receiver;
}

static void tick(Controller *c, const char *expected)
{
    calls = 0;
    trace[0] = 0;
    fn_886BF360(c);
    assert(strcmp(trace, expected) == 0);
}

static void check_miss_signal(void)
{
    const uint32_t states[] = {0xafaf1093u, 0xf6eb6636u};
    for (int i = 0; i < 2; ++i) {
        for (int mask = 0; mask < 4; ++mask) {
            Ts4SwingSignal signal = {0};
            uint8_t fb8 = 0;
            uint32_t next = ts4_swing_miss_check(states[i], mask & 1, mask & 2, &signal, &fb8);
            assert(next == (mask ? TS4_SWING_ABORT : states[i]));
            assert(signal.pulse == !!mask && signal.miss == !!mask);
            assert(fb8 == !!(mask & 2));
            ts4_swing_signal_tick(&signal);
            assert(!signal.pulse && signal.miss == !!mask);
            ts4_swing_signal_tick(&signal);
            assert(!signal.pulse && !signal.miss);
        }
    }
    Ts4SwingSignal signal = {1, 0};
    uint8_t fb8 = 1;
    ts4_swing_miss_check(states[0], 0, 0, &signal, &fb8);
    assert(signal.pulse && !signal.miss && fb8);
    ts4_swing_signal_tick(&signal);
    assert(!signal.pulse && !signal.miss);
    signal = (Ts4SwingSignal){1, 7};
    ts4_swing_signal_tick(&signal);
    assert(!signal.pulse && signal.miss == 7);
}

int main(void)
{
    check_miss_signal();
    struct Fixture { Info info; Byte skip[2]; Byte slots[2][0x140]; } f = {0};
    f.info.skip_rel = offsetof(struct Fixture, skip) - offsetof(Info, skip_rel);
    f.info.slots_rel = offsetof(struct Fixture, slots) - offsetof(Info, slots_rel);
    Phase phase = {0};
    Situation situation = {0};
    MatchCtx match = {.phase = &phase, .situation = &situation, .info = &f.info};
    PlayerCtx *players[] = {&other, &owner};
    Team team = {.players = players};
    SwingState state = {0}, partner_state = {0};
    ClipStatus clip = {0};
    Instance instance = {0};
    owner = (PlayerCtx){.human = 1, .slot = 1, .team_index = 1, .match = &match,
                        .team = &team, .state = &state, .instance = &instance, .sub = &state};
    other = (PlayerCtx){.state = &partner_state, .clip = &clip};
    Controller c = {.owner = &owner};
    aiming = 1;
    tick(&c, "absphA");
    assert(!instance.signal && !c.signalled);
    assert(!f.slots[0][0xd0] && f.slots[1][0xd0] == 1);
    state.release_pending = 1;
    tick(&c, "absphA");
    assert(!instance.signal && !c.signalled);

    /* Release clears pending. A prior ready byte fires even as volley starts. */
    Ts4ShotStamps stamps = {0};
    Ts4ShotOffsets offsets = {.release_pending = 1};
    ts4_capture_release(&offsets, &stamps, TS4_ID_SLICE, 0, 1);
    state.release_pending = offsets.release_pending;
    state.volley = 1;
    tick(&c, "absph");
    assert(instance.signal && c.signalled && !f.slots[1][0xd0]);
    Ts4SwingSignal signal = {instance.signal, instance.miss};
    ts4_swing_signal_tick(&signal);
    assert(!signal.pulse && !signal.miss);
    instance.signal = signal.pulse;
    instance.miss = signal.miss;
    state.volley = 0;
    f.skip[1] = 1;
    tick(&c, "abphA");
    tick(&c, "abphA");
    assert(!instance.signal && c.signalled);
    c.signalled = 0;
    aiming = 0;
    tick(&c, "abphA");
    assert(instance.signal && !f.slots[1][0xd0]);
    state.swing_id = -1;
    tick(&c, "abph");

    /* Only the AI partner receives the doubles flag. */
    team.mode = 2;
    c.latched = receiver = 1;
    owner.field3bc = -1;
    tick(&c, "abphR");
    assert(partner_state.partner_flag && !state.partner_flag);
    partner_state.partner_flag = 0;
    clip.playing = 1;
    tick(&c, "abphR");
    assert(!partner_state.partner_flag);
    clip.playing = 0;
    owner.field3bc = 0;
    tick(&c, "abphR");
    assert(!partner_state.partner_flag);

    owner.human = 0;
    phase.flag329 = 1;
    situation.kind = ts4_crc32("Serve");
    tick(&c, "");
    phase.flag329 = 0;
    tick(&c, "abph");
    return 0;
}
