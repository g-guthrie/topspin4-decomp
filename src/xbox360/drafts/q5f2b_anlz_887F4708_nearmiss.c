/* nearmiss: 40 off (perm not run); blocker: float load/store scheduling. LTCG /Oc --context src/xbox360/pp1_pool_primer.c. The target loads four hoisted constants (1.0f pool+0, 0.0f lbl_8814B440, 0.016f pool+0x430, 0.5f lbl_8814B440+0x4d0) as if all were literals from two pools; with literals the checker pools 0.0f/0.5f into the big pool (size 0xf8), with named externs the loads are not hoisted (plain or const), with locals read first the event-value lis comes first. Statement order does not move the float stores. Likely needs the member sub-struct ctor model (matching-tips Q5 batch I, 887EC8C0) and a second-pool literal form. */
/* Swing_DLL.xex 0x887F4708: anlz object constructor (vtable lbl_880E45FC), 10 ids at +0xa4 set to -1, 10 flags at +0xcc cleared. */
typedef unsigned int u32; typedef unsigned char u8; typedef unsigned short u16;
extern const float g_ts4_script_constants[];
extern const float g_ts4_event_value[];
extern char lbl_880E45FC[];
typedef struct T {
    void *vt; u8 b4, b5, b6, b7, b8, b9; u32 fc; u32 f10; int f14; int f18; int f1c;
    u32 f20, f24, f28, f2c, f30; u16 h34; float f38, f3c, f40, f44, f48, f4c;
    u32 f50, f54, f58, f5c, f60, f64, f68, f6c, f70, f74, f78, f7c, f80, f84, f88, f8c;
    char pad90[0x14]; int ids[10]; u8 flags[10];
} T;
T *ctor_887F4708(T *s)
{
    int i; float z = g_ts4_event_value[0]; float half = g_ts4_event_value[0x4d0 / 4];
    s->vt = lbl_880E45FC;
    s->b4 = 0; s->b5 = 0; s->b6 = 0; s->b7 = 0; s->b8 = 0; s->b9 = 0;
    s->fc = 0; s->f10 = 0; s->f14 = -1; s->f18 = 0; s->f1c = 0;
    s->f20 = 0; s->f24 = 0; s->f28 = 0; s->f2c = 0; s->f30 = 0; s->h34 = 0;
    s->f38 = 0.01600000075995922f; s->f3c = half; s->f40 = 1.0f;
    s->f44 = z; s->f48 = z; s->f4c = z;
    s->f50 = 0; s->f54 = 0; s->f5c = 0;
    s->f78 = 0; s->f7c = 0; s->f80 = 0; s->f84 = 0; s->f88 = 0; s->f8c = 0x80000000;
    s->f58 = 0; s->f68 = 0;
    for (i = 0; i < 10; i++) { s->ids[i] = -1; s->flags[i] = 0; }
    s->f18 = -1; s->f1c = -1; s->f50 = 0; s->f60 = 0; s->f70 = 0; s->f64 = 0;
    return s;
}
