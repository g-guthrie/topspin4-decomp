/* nearmiss: 49 off (fn_check_ltcg /Oc, pp1_pool_primer context); concrete blocker: the first select max(v, 0) must be the
 * mfcr/lfsx table select with its zero held in f31 from g_ts4_event_value across the call (matching-tips: 'table select
 * with the zero from extern g_ts4_event_value' is an open tool/source problem). The static kZero form gives a branch for
 * the first select and rematerialises the zero; the second select (min(v, 1.0f)) already comes out as the table select. */
extern const float g_ts4_event_value;
static const float kZero = 0.0f;
static __inline float sel_max(float a, float b) { return (a - b >= kZero) ? a : b; }
static __inline float sel_min(float a, float b) { return (a - b >= kZero) ? b : a; }
static __inline float sel_pos(float a) { return (a >= kZero) ? a : kZero; }
typedef unsigned int u32;
typedef struct Ts4Lk Ts4Lk;
typedef struct Ts4LkVt { void (*s0)(Ts4Lk *); void (*Lock)(Ts4Lk *); void (*Unlock)(Ts4Lk *); } Ts4LkVt;
struct Ts4Lk { Ts4LkVt *vt; };
typedef struct Ts4Mgr { char pad_000[0x84]; Ts4Lk lock; } Ts4Mgr;
void *ts4_if_get_u32_off84_88638770(Ts4Mgr *m, u32 id);
int ts4_lookup_set_float_883CB450(void *a, float v);
void ts4_set_level_clamped_88638918(Ts4Mgr *m, u32 id, float v)
{
    void *r;
    m->lock.vt->Lock(&m->lock);
    { float z = kZero; v = sel_max(v, z); }
    r = ts4_if_get_u32_off84_88638770(m, id);
    if (r)
        ts4_lookup_set_float_883CB450(r, sel_min(v, 1.0f));
    m->lock.vt->Unlock(&m->lock);
}
