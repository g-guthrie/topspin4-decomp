/* nearmiss: 15 off (size equal, 0x90), LTCG route: fn_check_ltcg.py <this> ts4_ctrl_analysers2_init_886B7A60=0x886B7A60 --flags /Oc --context src/xbox360/d1g_analyser.c --context src/xbox360/me_ts4_binding_rebind_88911668.c --context src/xbox360/pp1_pool_primer.c
 * Blocker: for the first bind the target loads owner->graphs into r29 (for +0x8C/+0xD4) BEFORE the stack store of the key and reloads it after the store for the find argument; the second bind loads it once. Every form tried (shared helper, explicit g local, C++ key struct with ctor, a differently typed owner view, g re-read between binds) CSEs the two loads into one, which shifts r27-r29. No source-level aliasing barrier found that is not also a real store. */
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

static __inline void k_bind(Q5sCtrlAnalyser *a, Q5sCtrlOwner *o, Q5sCtrlGraphSet *g, Q5sCtrlU32 name)
{
    fn_88911668(a, o->inputs_330, ts4_graph_set_find_8866F028(g, &name), g->inputs_8c, g->outputs_d4);
}

typedef struct Q5sCtrlAnalysers2 { Q5sCtrlAnalyser slot[2]; } Q5sCtrlAnalysers2;
/* Swing_DLL.xex 0x886B7A60: bind two analysers to graphs 0xBDD29CAD and 0x54457AD3 of the owner graph set. */
void ts4_ctrl_analysers2_init_886B7A60(Q5sCtrlAnalysers2 *self, Q5sCtrlOwner *o)
{
    k_bind(&self->slot[0], o, o->graphs, 0xBDD29CAD);
    k_bind(&self->slot[1], o, o->graphs, 0x54457AD3);
}
