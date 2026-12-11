/* Q5S ctrl: controller analyser binding. LTCG route (/Oc; contexts d1g_analyser.c,
 * me_ts4_binding_rebind_88911668.c, pp1_pool_primer.c). */
#include "vx1_vector.h"

typedef unsigned int Q5sCtrlU32;

extern const __vector4 lbl_880FC650;   /* zero vector */
extern float g_ts4_event_value;        /* pooled 0.0f */

/* The player's graph set (owner +0x44); same layout as Ts4GraphSet in d1g_analyser.c. */
typedef struct Q5sCtrlGraphSet {
    char pad_00[0x8c];
    char inputs_8c[0xd4 - 0x8c];  /* +0x8C analyser input table */
    char outputs_d4[4];           /* +0xD4 analyser output table */
} Q5sCtrlGraphSet;

/* Per-player controller state block at player +0xCE0. */
typedef struct Q5sCtrlInputState {
    __vector4 v00;                /* +0x00 */
    float f10, f14;
    float lo18;                   /* +0x18 lower limit, -1000 after reset */
    float hi1c;                   /* +0x1C upper limit, 1000 after reset */
    float f20;
    int i24;
    float f28, f2c;
    unsigned char b30;
} Q5sCtrlInputState;

typedef struct Q5sCtrlPlayer { char pad_000[0xce0]; Q5sCtrlInputState input; } Q5sCtrlPlayer;

typedef struct Q5sCtrlOwner {
    char pad_000[0x44];
    Q5sCtrlGraphSet *graphs;      /* +0x44 */
    char pad_048[0x74 - 0x48];
    Q5sCtrlPlayer *player;        /* +0x74 */
    char pad_078[0x330 - 0x78];
    char inputs_330[4];           /* +0x330 per-player analyser inputs */
} Q5sCtrlOwner;

typedef struct Q5sCtrlAnalyser { char data[0x44]; } Q5sCtrlAnalyser;

typedef struct Q5sCtrlAnalysers3 {
    Q5sCtrlAnalyser slot[3];      /* +0x00, +0x44, +0x88 */
    Q5sCtrlOwner *owner;          /* +0xCC */
} Q5sCtrlAnalysers3;

struct Ts4GraphSlot;
struct Ts4GraphSlot *ts4_graph_set_find_8866F028(Q5sCtrlGraphSet *set, const Q5sCtrlU32 *name);
void fn_88911668(Q5sCtrlAnalyser *analyser, char *inputs, struct Ts4GraphSlot *graph, char *graph_inputs,
                 char *graph_outputs);

static __inline void q5s_ctrl_bind(Q5sCtrlAnalyser *a, Q5sCtrlOwner *o, Q5sCtrlGraphSet *g, Q5sCtrlU32 name)
{
    fn_88911668(a, o->inputs_330, ts4_graph_set_find_8866F028(g, &name), g->inputs_8c, g->outputs_d4);
}

static __inline void q5s_ctrl_input_reset(Q5sCtrlInputState *st)
{
    st->v00 = lbl_880FC650;
    st->f10 = g_ts4_event_value; st->f14 = g_ts4_event_value; st->lo18 = g_ts4_event_value;
    st->hi1c = g_ts4_event_value; st->f20 = g_ts4_event_value; st->i24 = 0;
    st->f28 = g_ts4_event_value; st->f2c = g_ts4_event_value; st->b30 = 0;
}

/* Swing_DLL.xex 0x886B7048: bind the three analysers to graphs 0x85F4C811, 0x39CFDEBA and 0xA6DFABAA of the
 * owner's graph set, then reset the player's input state block and set its limits to -1000 / 1000.
 * The limits must be literals read into locals before the reset: the literal loads are hoisted above the stores. */
void ts4_ctrl_analysers3_init_886B7048(Q5sCtrlAnalysers3 *self, Q5sCtrlOwner *o)
{
    Q5sCtrlGraphSet *g;
    self->owner = o;
    g = o->graphs;
    q5s_ctrl_bind(&self->slot[0], o, g, 0x85F4C811);
    q5s_ctrl_bind(&self->slot[1], o, g, 0x39CFDEBA);
    q5s_ctrl_bind(&self->slot[2], o, g, 0xA6DFABAA);
    {
        float lo = -1000.0f, hi = 1000.0f;
        Q5sCtrlPlayer *pl;
        q5s_ctrl_input_reset(&self->owner->player->input);
        pl = self->owner->player;
        pl->input.lo18 = lo;
        pl->input.hi1c = hi;
    }
}
