/* nearmiss: 67 off (fn_check_ltcg /Oc, auto-context fk2_o1_000.c + pool primer); concrete blocker: both clamps must be
 * the mfcr/lfsx table select against the zero from extern g_ts4_event_value held in f31 (open item in matching-tips:
 * 'table select with the zero from extern g_ts4_event_value'). Here max(v, z) with z = g_ts4_event_value read after
 * Lock stays a bge/fmr branch; the semantics, call sequence and stack layout already agree with the target. */
extern const float g_ts4_event_value;
static const float kOne = 1.0f;
static const float kZero = 0.0f;
typedef unsigned int u32;
typedef struct Ts4Lk Ts4Lk;
typedef struct Ts4LkVt { void (*s0)(Ts4Lk *); void (*Lock)(Ts4Lk *); void (*Unlock)(Ts4Lk *); } Ts4LkVt;
struct Ts4Lk { Ts4LkVt *vt; };
typedef struct Ts4Fx Ts4Fx;
typedef struct Ts4FxVt {
    void *s[5];
    void (*SetMode)(Ts4Fx *, u32 *);      /* +0x14 */
    void *s18[2];
    void (*SetLevel)(Ts4Fx *, float);     /* +0x20 */
    void (*Swap)(Ts4Fx *, float *);       /* +0x24 */
} Ts4FxVt;
struct Ts4Fx { Ts4FxVt *vt; };
typedef struct Ts4Mgr { char pad_000[0x20]; u32 table; char pad_024[0x84 - 0x24]; Ts4Lk lock; } Ts4Mgr;
u32 ts4_if_get_fn_883D0668_883C6590(u32 a0, u32 a1, u32 a2);
static __inline float sel_max(float a, float b, float z) { float r = (a - b >= z) ? a : b; return r; }
static __inline float sel_min(float a, float b, float z) { float r = (a - b >= z) ? b : a; return r; }

void ts4_fx_set_level_886387E0(Ts4Mgr *m, u32 id, float v)
{
    Ts4Fx *fx;
    float z;
    m->lock.vt->Lock(&m->lock);
    z = g_ts4_event_value;
    fx = 0;
    { float r = (v >= z) ? v : z; v = r; }
    ts4_if_get_fn_883D0668_883C6590(m->table, id, (u32)(unsigned long)&fx);
    if (fx) {
        float saved = z;
        u32 mode = 0;
        fx->vt->Swap(fx, &saved);
        fx->vt->SetMode(fx, &mode);
        fx->vt->SetLevel(fx, sel_min(v, kOne, z));
        fx->vt->Swap(fx, &saved);
    }
    m->lock.vt->Unlock(&m->lock);
}
