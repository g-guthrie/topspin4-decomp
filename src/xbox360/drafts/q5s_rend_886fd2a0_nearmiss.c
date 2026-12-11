/* nearmiss: 18 off (LTCG /Oc, no primer); 0x886FD2A0 constructor (vtable lbl_880F27B4) that inlines a reset.
 * The 0x10..0x54 and 0x7C..0x90 float blocks match once they are sub-structs reset by forceinline helpers.
 * Blocker: store order of the constructor head (vtable, +4, +0x64, +0x68, +0x6C, +0x78, +0x94, +0x98, +0x97 are
 * in strict order in the target, ours are rescheduled) and of the tail (+0x68 store before +0xA4/+0xA8). Probably a
 * real C++ constructor with member sub-objects; try a C++ class with member constructors. */
typedef unsigned int u32;
typedef unsigned char u8;
extern const float g_ts4_event_value;
extern const float g_ts4_script_constants[];
typedef struct Eng { char pad[0x27c]; u32 f27c; } Eng;
extern Eng *lbl_88D45B1C;
extern void *lbl_880F27B4;
typedef struct H { u32 v; } H;
typedef struct V3 { float x, y, z; } V3;
typedef struct F8 { u8 v; } F8;
static __forceinline void h_init(H *h) { h->v = 0; }
static __forceinline void h_set(H *h, u32 v) { h->v = v; }
static __forceinline void v3_init(V3 *v) { v->x = g_ts4_event_value; }
static __forceinline void f8_init(F8 *b) { b->v = 0; }
typedef struct A { float f10[13]; float f44, f48, f4c, f50, f54; } A;
typedef struct B { float f[6]; } B;
typedef struct T {
    void *vt; H w4; u32 w8, wc; A a; float f58; float f5c, f60; H w64, w68;
    V3 v6c; F8 b78; B b; F8 b94; u8 b95, b96; F8 b97, b98; u32 w9c, wa0; u8 ba4; u32 wa8;
} T;
static __forceinline void a_reset(A *a)
{
    float z = g_ts4_event_value;
    float one = g_ts4_script_constants[0];
    a->f10[0] = z; a->f10[1] = z; a->f10[2] = z; a->f10[3] = z; a->f10[4] = z; a->f10[5] = z; a->f10[6] = z;
    a->f10[7] = z; a->f10[8] = z; a->f10[9] = z; a->f10[10] = z; a->f10[11] = z; a->f10[12] = z;
    a->f44 = one; a->f48 = z; a->f4c = z; a->f50 = one; a->f54 = z;
}
static __forceinline void b_reset(B *b)
{
    float z = g_ts4_event_value;
    b->f[0] = z; b->f[1] = z; b->f[2] = z; b->f[3] = z; b->f[4] = z; b->f[5] = z;
}
static __forceinline void reset(T *t)
{
    Eng *e = lbl_88D45B1C;
    float z = g_ts4_event_value;
    h_set(&t->w4, e->f27c);
    t->v6c.x = z; t->v6c.y = z; t->v6c.z = z;
    t->w8 = 0; t->wc = 0;
    a_reset(&t->a);
    t->b78.v = 0;
    b_reset(&t->b);
    t->b94.v = 0;
    t->f5c = z;
    t->b95 = 0;
    t->f60 = z;
    t->w9c = 0; t->wa0 = 0;
    t->b96 = 0;
    h_set(&t->w64, e->f27c);
    h_set(&t->w68, e->f27c);
    t->ba4 = 0;
    t->wa8 = 0;
}
T *f(T *t)
{
    t->vt = &lbl_880F27B4;
    h_init(&t->w4); h_init(&t->w64); h_init(&t->w68);
    v3_init(&t->v6c);
    f8_init(&t->b78); f8_init(&t->b94); f8_init(&t->b98); f8_init(&t->b97);
    reset(t);
    return t;
}
