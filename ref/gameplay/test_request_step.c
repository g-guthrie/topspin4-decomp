/* Call probes for the exact Xbox request dispatcher. */
#include "../../src/xbox360/swing_request_step.c"
#include <assert.h>
#include <string.h>

static char trace[40];
static int calls, remaining, selected, stop;
static Ctrl ctrl;

static void record(char event)
{
    assert(calls < (int)sizeof trace - 1);
    trace[calls++] = event;
    trace[calls] = 0;
}

Byte fn_886A8170(Ctrl *c) { assert(c == &ctrl); record('a'); return (Byte)stop; }
int fn_8866BAE0(Ctrl *c) { assert(c == &ctrl); record('b'); return selected; }
Hash fn_886B3CF8(void *p, Hash current)
{
    assert(p == &ctrl);
    record('q');
    if (remaining == 0)
        return current;
    --remaining;
    return current + 1;
}

void ts4_if_call_seq_u32_off1c_88678468(void *p, Hash state)
{
    assert(p == &ctrl && state == 10 + (calls - 3)/3);
    record('x');
}

void fn_886A84C0(void *p, Hash state)
{
    assert(p == &ctrl && state == 11 + (calls - 4)/3);
    record('e');
}

void fn_886B3AE8(Ctrl *c, int reason)
{
    assert(c == &ctrl && c->enabled && reason == selected);
    record('s');
}

void fn_886BD690(void *p)
{
    assert(p == &ctrl.plan);
    assert(ctrl.enabled == !(stop || selected));
    record('m');
}

static void tick(const char *expected)
{
    calls = 0;
    trace[0] = 0;
    fn_886BF260(&ctrl);
    assert(strcmp(trace, expected) == 0);
}

int main(void)
{
    Flow flow = {.turn = 2};
    Team team = {.id = 2};
    Match match = {.flow = &flow};
    Player player = {.team = &team, .match = &match};
    Hash current = 10;
    ctrl.player = &player;
    ctrl.movement = &ctrl.plan;
    ctrl.plan = (Plan){&current, &ctrl, -1, 4};
    tick("");
    ctrl.enabled = 1;
    tick("abqm");
    assert(ctrl.plan.age == 5 && ctrl.plan.state == 10);
    remaining = 9;
    tick("abqxeqxeqxeqxeqxeqxeqxeqxem");
    assert(remaining == 1 && ctrl.plan.age == 1 && current == 18 && ctrl.plan.state == 18);
    stop = 1;
    tick("absm");
    assert(!ctrl.enabled && current == 18 && ctrl.plan.age == 1);
    ctrl.enabled = 1;
    flow.turn = 1;
    selected = 1;
    tick("abs");
    assert(!ctrl.enabled);
    ctrl.enabled = 1;
    stop = 0;
    tick("abs");
    assert(!ctrl.enabled);
    return 0;
}
