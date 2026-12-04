/* 0x8865FFF8: eases a blend value toward a flag-selected goal (blend += (goal - blend) * k).
 * Operand order (docs/agents/fp-operand-order.md rule A): the step comes back as a struct by value, so it is
 * promoted late, ranks as a "variable" and becomes the second fadds operand (fadds f10,f13,f11 = blend + step),
 * and the multiply is not fused into fmadds. */
extern float g_ts4_script_constants[];
extern float g_ts4_event_value;
struct Ts4BlendTarget { unsigned char pad_000[0x4F0]; float blend; };
struct Ts4BlendHolder { unsigned char pad_00[0x78]; struct Ts4BlendTarget *target; };
struct Ts4RelFlags { int rel; };
struct Ts4BlendState {
    unsigned char pad_00[0x18];
    struct Ts4BlendHolder *holder;
    unsigned char pad_1c[4];
    unsigned char *flags;
};
struct Ts4FloatValue { float v; };
static struct Ts4FloatValue ease_step(float g, float b)
{
    struct Ts4FloatValue s;
    s.v = (g - b) * g_ts4_script_constants[0x2AC / 4];
    return s;
}
static void ease(float *b, float g) { *b = *b + ease_step(g, *b).v; }
void ts4_ease_blend_to_flag_8865FFF8(struct Ts4BlendState *self)
{
    float *bl = &self->holder->target->blend;
    struct Ts4RelFlags *r = (struct Ts4RelFlags *)(self->flags + 0x10);
    float goal;
    if (*((unsigned char *)r - r->rel + 0x10))
        goal = g_ts4_script_constants[0];
    else
        goal = g_ts4_event_value;
    ease(bl, goal);
}
