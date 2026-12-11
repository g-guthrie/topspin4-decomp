/* nearmiss: 7 off (perm best 26 on the flat form); blocker: store scheduling only. Target interleaves the three zero words with the extent floats (80,8c,84,90,88,94) and loads 0.0 after them; candidate emits 8c,90,94,80,lfs,84,88. All 20 source interleavings of direct stores give one identical 12-off schedule (500.0 moves to f13), words-first gives 9, a per-index loop is not unrolled.
 * 0x888B0CA8: camera object ctor on the ball-emitter base (vtable lbl_880DC810). LTCG /Oc: --include ts4_ball_emitter_ctor_888AF5C0 --context flags(/Ob1):src/xbox360/q5s_nmo5_nm_ball_emitter_ctor.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct F3 { float x, y, z; } F3;
typedef struct Cam { const void *vt; char pad[0x7c]; u32 f80, f84, f88; F3 extent, offset, up; float weight; u8 b4, b5; float b8, bc; char padc0[0x28]; u8 e8, e9; char padea[6]; u8 f0, f1; } Cam;
extern Cam *ts4_ball_emitter_ctor_888AF5C0(Cam *self);
extern const char lbl_880DC810[];
extern float g_ts4_event_value;
static __forceinline void set3(F3 *v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
Cam *f(Cam *o)
{
    ts4_ball_emitter_ctor_888AF5C0(o);
    o->vt = lbl_880DC810;
    set3(&o->extent, 500.0f, 500.0f, 500.0f);
    o->f80 = 0; o->f84 = 0; o->f88 = 0;
    set3(&o->offset, g_ts4_event_value, g_ts4_event_value, g_ts4_event_value);
    set3(&o->up, g_ts4_event_value, 1.0f, g_ts4_event_value);
    o->b5 = 0;
    o->weight = 0.45f;
    o->f0 = 0; o->f1 = 0;
    o->b8 = g_ts4_event_value;
    o->b4 = 0;
    o->bc = g_ts4_event_value;
    o->e8 = 0; o->e9 = 0;
    return o;
}
