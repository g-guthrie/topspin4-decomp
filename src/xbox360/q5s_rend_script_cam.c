/* Renderer script callbacks on the view state at lbl_88D45954. LTCG route, /Oc. */
#include "script_context.h"
#include "vx1_vector.h"

extern struct TS4ScriptValue *g_ts4_default_script_value;
extern double g_ts4_script_constants[];

typedef struct Ts4RendViewTarget {
    char pad_0000[0x10];
    Vx1Vec pos;             /* +0x10 V 8877B418: y lane read and replaced */
} Ts4RendViewTarget;

typedef struct Ts4RendViewState {
    char pad_0000[0x84];
    Ts4RendViewTarget *target;  /* +0x84 V 8877B418 */
    float y_min;                /* +0x88 V 8877B418 */
    float y_max;                /* +0x8C V 8877B418 */
} Ts4RendViewState;

extern Ts4RendViewState *lbl_88D45954;

/* 0x8877B418: script call (number): add the argument to the view target's y and clamp it to [y_min, y_max]. */
ts4_script_u32 ts4_rend_script_view_add_y_8877B418(struct TS4ScriptContext *context)
{
    struct TS4ScriptValue *value;
    double number;
    Ts4RendViewState *s;
    Ts4RendViewTarget *t;
    float y;
    if (context->arguments->count > 0) {
        value = context->arguments->first_value;
    } else {
        value = g_ts4_default_script_value;
    }
    if (value->type == TS4_SCRIPT_VALUE_NUMBER) {
        number = value->value.number;
    } else if (value->type == TS4_SCRIPT_VALUE_INTEGER) {
        number = value->value.integer;
    } else {
        number = g_ts4_script_constants[11];
    }
    s = lbl_88D45954;
    t = s->target;
    y = t->pos.v.v[1] + (float)number;
    if (y > s->y_max) y = s->y_max;
    else if (y < s->y_min) y = s->y_min;
    vx1_vec_set_y(&t->pos, y);
    return 0;
}
