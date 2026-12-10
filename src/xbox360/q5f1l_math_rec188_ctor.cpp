/* Swing_DLL.xex 0x88271ED8 (0x1A4): default constructor of a 0x188-byte record of zeroed vectors and counters.
 * Match (plain /Oc, C++ ctor): each inlined member setter is its own scheduling window, so the emitted store order
 * gives the member grouping: a 2-float head, a 7-float + count group (count store hoisted to the window start),
 * a 4-float group, a 5-float + count group, a nested {vec2, {vec3, vec3}} (leaves the two dead addi), a
 * {u32, u32, 3 floats, 2 bytes} group (int/float stores alternate), two vec3, three counters, 18 vec3 and a float.
 * The zero is the pooled constant loaded once: the local copy lives in a one-element array, because a scalar
 * local copy of the global leaves a dead fmr after the first store. A flat C body hoists every integer store. */
typedef unsigned int u32; typedef unsigned char u8;
extern "C" const float g_ts4_event_value; /* 0.0f, pooled at 0x8814B440 */
struct Q5f1lR188_V3 { float x, y, z; void set(float v) { x = v; y = v; z = v; } };
struct Q5f1lR188_V2 { float x, y; void set(float v) { x = v; y = v; } };
struct Q5f1lR188_V4 { float x, y, z, w; void set(float v) { x = v; y = v; z = v; w = v; } };
struct Q5f1lR188_G1 { float a, b, c, d, e, f, g; u32 n; void set(float v) { a = v; b = v; c = v; d = v; e = v; f = v; g = v; n = 0; } };
struct Q5f1lR188_G2 { float a, b, c, d, e; u32 n; void set(float v) { a = v; b = v; c = v; d = v; e = v; n = 0; } };
struct Q5f1lR188_B2 { Q5f1lR188_V3 a, b; void set(float v) { a.set(v); b.set(v); } };
struct Q5f1lR188_B { Q5f1lR188_V2 h; Q5f1lR188_B2 k; void set(float v) { h.set(v); k.set(v); } };
struct Q5f1lR188_C { u32 i0, i1; float x, y, z; u8 b0, b1; void set(float v) { i0 = 0; i1 = 0; x = v; y = v; z = v; b0 = 0; b1 = 0; } };
struct Q5f1lR188_J { u32 a, b, c; void set() { a = 0; b = 0; c = 0; } };
struct Q5f1lR188_R {
    Q5f1lR188_V2 p; Q5f1lR188_G1 g1; Q5f1lR188_V4 q; Q5f1lR188_G2 g2; Q5f1lR188_B b; Q5f1lR188_C c;
    Q5f1lR188_V3 w0, w1; Q5f1lR188_J j;
    Q5f1lR188_V3 t[18];
    float last;
    Q5f1lR188_R();
};
Q5f1lR188_R::Q5f1lR188_R()
{
    float v[1];
    v[0] = g_ts4_event_value;
    p.set(v[0]); g1.set(v[0]); q.set(v[0]); g2.set(v[0]); b.set(v[0]); c.set(v[0]); w0.set(v[0]); w1.set(v[0]); j.set();
    t[0].set(v[0]); t[1].set(v[0]); t[2].set(v[0]); t[3].set(v[0]); t[4].set(v[0]); t[5].set(v[0]);
    t[6].set(v[0]); t[7].set(v[0]); t[8].set(v[0]); t[9].set(v[0]); t[10].set(v[0]); t[11].set(v[0]);
    t[12].set(v[0]); t[13].set(v[0]); t[14].set(v[0]); t[15].set(v[0]); t[16].set(v[0]); t[17].set(v[0]);
    last = v[0];
}
