/*
 * Q5S input: find another zone whose time window and wrapped-angle range both contain a sample
 * (Swing_DLL.xex), LTCG route, /Oc.
 *
 * 0x8890FBC0: walks the self-relative zone array at self+0x20 (0x60-byte zones), skips `skip`, and returns
 *             the first zone whose scaled range (+0x0C) contains (*angle, t)
 *             (ts4_window_and_range_contains_8890F008 and ts4_range_contains_scaled_8890E300, both inlined;
 *             the scale is the degrees-to-radians literal, pooled at g_ts4_script_constants+0x184).
 *             Returns 0 when none does. The array offset is read twice (begin and end): `volatile`.
 *             Link: only q5s_input_range.c as context, so ts4_input_wrapped_in_range_8890DF58 counts as
 *             clobbering every volatile FPR (the original keeps t and the scale in f30/f31).
 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sZoneFindWindow { float lo, hi; } Q5sZoneFindWindow;
typedef struct Q5sZoneFindRange { float v[3]; Q5sZoneFindWindow window; } Q5sZoneFindRange;

typedef struct Q5sZoneFindAngles { float lo, hi, ref; } Q5sZoneFindAngles;

u8 ts4_input_wrapped_in_range_8890DF58(Q5sZoneFindAngles *r, const float *x);

/* body of ts4_range_contains_scaled_8890E300 (inlined): degrees -> radians, then the wrapped test */
static __inline u8 q5s_zone_find_scaled_has(const float *v, const float *x)
{
    float out[3];
    float k = 0.01745329238474369f;
    out[2] = v[2] * k;
    out[0] = v[0] * k;
    out[1] = v[1] * k;
    return ts4_input_wrapped_in_range_8890DF58((Q5sZoneFindAngles *)out, x);
}

/* body of ts4_window_and_range_contains_8890F008 (inlined) */
static __inline u8 q5s_zone_find_in_window(Q5sZoneFindWindow *r, float t) { return t >= r->lo && t <= r->hi; }
static __inline u8 q5s_zone_find_has(Q5sZoneFindRange *r, const float *x, float t)
{
    return q5s_zone_find_in_window(&r->window, t) && q5s_zone_find_scaled_has(r->v, x);
}

typedef struct Q5sZoneFindZone {
    char pad_00[0xC];
    Q5sZoneFindRange range;    /* +0x0C */
    char pad_20[0x40];
} Q5sZoneFindZone;

typedef struct Q5sZoneFindArray { volatile int offset; u32 count; } Q5sZoneFindArray;

typedef struct Q5sZoneFindOwner {
    char pad_00[0x20];
    Q5sZoneFindArray *zones;   /* +0x20 */
} Q5sZoneFindOwner;

static __inline void q5s_zone_find_begin(Q5sZoneFindZone **out, Q5sZoneFindArray *a)
{
    int o = a->offset;
    *out = 0;
    if (o != -1) *out = (Q5sZoneFindZone *)((char *)a + o);
}

static __inline Q5sZoneFindZone *q5s_zone_find_end(Q5sZoneFindArray *a)
{
    int o = a->offset;
    Q5sZoneFindZone *r = 0;
    if (o != -1) r = (Q5sZoneFindZone *)((char *)a + (a->count * sizeof(Q5sZoneFindZone) + o));
    return r;
}

/* 0x8890FBC0 */
Q5sZoneFindZone *ts4_input_zone_find_other_8890FBC0(Q5sZoneFindOwner *self, Q5sZoneFindZone *skip,
                                                    const float *angle, float t)
{
    Q5sZoneFindArray *a = self->zones;
    Q5sZoneFindZone *result = 0;
    Q5sZoneFindZone *first;
    Q5sZoneFindZone *it;
    Q5sZoneFindZone *end;
    Q5sZoneFindZone **pf = &first;
    q5s_zone_find_begin(pf, a);
    it = *pf;
    end = q5s_zone_find_end(a);
    for (; it != end; ++it) {
        if (it != skip && q5s_zone_find_has(&it->range, angle, t)) {
            result = it;
            break;
        }
    }
    return result;
}
