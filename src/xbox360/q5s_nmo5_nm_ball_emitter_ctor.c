/* Swing_DLL.xex 0x888AF5C0: constructor of the ball-trail emitter (vtable lbl_880DC550, 0x80 bytes).
 * Clears the base word at +4, sets the vtable, the extent (500, 500, 500), a zero offset, the up axis (0, 1, 0),
 * the weight 0.45, four zero flag bytes, a zero float at +0x5C, seven zero words and the trailing byte.
 * Route: LTCG /Oc with pp1_pool_primer.c. The base word is written through a pointer to the field (nm lever N);
 * a direct `s->f4 = 0` schedules `li r11,0` after the vtable lis and the store after the 1.0f load (4 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
extern const char lbl_880DC550[];
extern float g_ts4_event_value; /* 0.0f */

typedef struct Q5sNmo5Emit_F3 { float x, y, z; } Q5sNmo5Emit_F3;
typedef struct Q5sNmo5Emit_Flags { unsigned char d0, d1, d2, d3; } Q5sNmo5Emit_Flags;
typedef struct Q5sNmo5Emit_Words { u32 l[7]; } Q5sNmo5Emit_Words;
typedef struct Q5sNmo5Emit {
    const void *vt;
    u32 f4;
    int *ref;
    Q5sNmo5Emit_F3 extent;   /* +0x0C */
    Q5sNmo5Emit_F3 offset;   /* +0x18 */
    Q5sNmo5Emit_F3 up;       /* +0x24 */
    float weight;            /* +0x30 */
    Q5sNmo5Emit_Flags flags; /* +0x34 */
    char p38[0x24];
    float f5c;
    Q5sNmo5Emit_Words words; /* +0x60 */
    unsigned char alt;       /* +0x7C */
} Q5sNmo5Emit;

static __forceinline void q5s_nmo5_emit_set3(Q5sNmo5Emit_F3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __forceinline void q5s_nmo5_emit_words_init(Q5sNmo5Emit_Words *w)
{
    w->l[0] = 0; w->l[1] = 0; w->l[2] = 0; w->l[3] = 0; w->l[4] = 0; w->l[5] = 0; w->l[6] = 0;
}

static __forceinline void q5s_nmo5_emit_body_init(Q5sNmo5Emit *s)
{
    q5s_nmo5_emit_set3(&s->extent, 500.0f, 500.0f, 500.0f);
    q5s_nmo5_emit_set3(&s->offset, g_ts4_event_value, g_ts4_event_value, g_ts4_event_value);
    q5s_nmo5_emit_set3(&s->up, g_ts4_event_value, 1.0f, g_ts4_event_value);
    s->flags.d0 = 0;
    s->weight = 0.45f;
    s->flags.d1 = 0;
    s->flags.d2 = 0;
    s->f5c = g_ts4_event_value;
    s->flags.d3 = 0;
    q5s_nmo5_emit_words_init(&s->words);
    s->alt = 0;
}

Q5sNmo5Emit *ts4_ball_emitter_ctor_888AF5C0(Q5sNmo5Emit *s)
{
    {
        u32 *base = &s->f4;
        *base = 0;
    }
    s->vt = lbl_880DC550;
    q5s_nmo5_emit_body_init(s);
    return s;
}
