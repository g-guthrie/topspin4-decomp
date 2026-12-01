/* Ball/effect emitter ramp: advance the linked lo/hi pair by dt * rate, floor both at 1.0f and push them.
 * Byte-matches on the LTCG route (/Oc); see work/specs/Q5S/q5s_ball_r3_ramp.json.
 * Codegen: the 1.0f floor is g_ts4_script_constants[0] read once into a local before the stores; the
 * multiply-add and floor go through pointer helpers so every field is reloaded after each store. */
#ifdef _MSC_VER
typedef unsigned int q5b_uptr;
#else
typedef unsigned long q5b_uptr;
#endif
extern const float g_ts4_script_constants[]; /* [0] = 1.0f */

typedef struct Q5BRampRec { char pad[0xb0]; float rate; char padb4[0x10c - 0xb4]; float lo; float hi; } Q5BRampRec;
typedef struct Q5BRampObj { void **vt; int pad; int link; } Q5BRampObj;
extern void ts4_emit_set_lohi_888ADBA8(Q5BRampObj *self, float a, float b);

static Q5BRampRec *q5b_ramp_rec(int *o) { return (Q5BRampRec *)(*o + (char *)o); }
static void q5b_madd(float *v, float s, float dt) { *v = dt * s + *v; }
static void q5b_floor(float *v, float m) { if (*v < m) *v = m; }

/* Swing_DLL.xex 0x888ADC60 */
void ts4_emit_ramp_888ADC60(Q5BRampObj *self, float dt)
{
    Q5BRampRec *r;
    float m;
    if (self->link == 0)
        return;
    r = q5b_ramp_rec((int *)(q5b_uptr)self->link);
    m = g_ts4_script_constants[0];
    q5b_madd(&r->lo, r->rate, dt);
    q5b_madd(&r->hi, r->rate, dt);
    q5b_floor(&r->lo, m);
    q5b_floor(&r->hi, m);
    ts4_emit_set_lohi_888ADBA8(self, r->lo, r->hi);
}
