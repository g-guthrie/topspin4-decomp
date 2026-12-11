/* Renderer: refresh an object's two cached vectors from its data record: the RGB triple scaled by the
 * record's scale factor, and (when the record has one) the float triple behind its self-relative offset.
 * Called from 0x8874E2E8 for each element. LTCG route, /Oc, no context. */
#include "vx1_vector.h"

extern const float g_ts4_event_value;   /* 0.0f */

typedef struct Ts4RendColorRecord {
    char pad_0000[0xC];
    int vec_rel;        /* +0x0C V 886F5D10: self-relative offset of a float triple, -1 = none */
    float r, g, b;      /* +0x10 V 886F5D10 */
    char pad_001C[0x30 - 0x1C];
    float scale;        /* +0x30 V 886F5D10 */
} Ts4RendColorRecord;

typedef struct Ts4RendColorObject {
    char pad_0000[8];
    Ts4RendColorRecord *record;     /* +0x08 V 886F5D10 */
    char pad_000C[0x60 - 0xC];
    __vector4 scaled_color;         /* +0x60 V 886F5D10: {r, g, b, 0} * scale */
    __vector4 vec;                  /* +0x70 V 886F5D10: {x, y, z, 0} from vec_rel */
} Ts4RendColorObject;

static __inline __vector4 ts4_rend_set4(float x, float y, float z, float w)
{
    __vector4 r;
    r.v[0] = x; r.v[1] = y; r.v[2] = z; r.v[3] = w;
    return r;
}

static __inline float *ts4_rend_rel_floats(int *rel) { return (float *)((char *)rel + *rel); }

/* 0x886F5D10 */
void ts4_rend_refresh_scaled_color_886F5D10(Ts4RendColorObject *o)
{
    Ts4RendColorRecord *d = o->record;
    o->scaled_color = __vmulfp(ts4_rend_set4(d->r, d->g, d->b, g_ts4_event_value), vx1_replicate(d->scale));
    if (d->vec_rel != -1) {
        float *p = ts4_rend_rel_floats(&d->vec_rel);
        o->vec = ts4_rend_set4(p[0], p[1], p[2], g_ts4_event_value);
    }
}
