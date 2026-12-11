/* Swing_DLL.xex 0x88659F00: heat-map colour for a stat value t in [0,1]. Hue sector h = (1 - t) * 2 (so only
   the red..green third of the wheel is used), then the usual HSV-to-RGB sector table with s = v = 1
   (sector compares 0, 1, 2, 3, 4, else), packed as 0xFFRRGGBB into *out; returns out.
   Needs /fp:strict: the target computes 1 - frac twice (once inside 1 - (1 - frac)), which the default
   fp model merges. LTCG route (/Oc, pool primer): 1.0f, 3.0f and 255.0f are pooled literals; 0.0f and 2.0f sit
   in the second pool at g_ts4_event_value (+0, +0x1c) and 4.0f at lbl_880C8F9C, so those are named.
   The r, g, b assignment order inside each arm sets which of f0/f13 holds r. */
typedef unsigned int u32;
extern float g_ts4_event_value[];
extern float lbl_880C8F9C;
extern double floor(double x);   /* floor */
#define ZERO g_ts4_event_value[0]
#define TWO g_ts4_event_value[0x1c / 4]
u32 *ts4_stat_heat_color_88659F00(u32 *out, float t)
{
    float two = TWO;
    float h = (1.0f - t) * two;
    float fl = (float)floor(h);
    float frac = h - fl;
    float up = 1.0f - (1.0f - frac); float down = 1.0f - frac;
    float r, g, b;
    if (fl == ZERO) { r = 1.0f; g = up; b = ZERO; }
    else if (fl == 1.0f) { r = down; g = 1.0f; b = ZERO; }
    else if (fl == two) { r = ZERO; g = 1.0f; b = up; }
    else if (fl == 3.0f) { r = ZERO; g = down; b = 1.0f; }
    else if (fl == lbl_880C8F9C) { r = up; g = ZERO; b = 1.0f; }
    else { r = 1.0f; g = ZERO; b = down; }
    { float gf = g * 255.0f; float rf = r * 255.0f; float bf = b * 255.0f; u32 c = (u32)gf; c += ((u32)rf + (0xFF << 8)) << 8; *out = (c << 8) + (u32)bf; }
    return out;
}
