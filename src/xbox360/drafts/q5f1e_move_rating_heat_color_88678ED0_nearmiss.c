/* nearmiss: 6 off (perm best 6, 166 candidates); blocker: register choice of the two select-table addresses in the last arm.
 * 0x88678ED0: maps a 1..9 rating x to a heat-colour parameter and calls ts4_stat_heat_color_88659F00(out, t):
 *   x > 6: (clamp(x,6,9)-6) * (0.334/3) + 0.666;  x > 3: (clamp(x,3,6)-3) * 0.111 + 0.333;  else (clamp(x,1,3)-1) * 0.1665.
 * Route: LTCG /Oc, contexts src/xbox360/q5f2b_stat_heat_color.c + src/xbox360/pp1_pool_primer.c (--auto-context).
 * The first two arms and the whole frame match. In the `else` arm the target materializes the min-select table
 * address first (lis r7 -> r11 -> r5) and the max-select one second (lis r8 -> r10 -> r6), as in the other arms;
 * this source emits the max chain first there (r7/r8 and r5/r6 swapped, 6 instructions).
 * Tried without any change: clamp/min/max as locals or separate statements, `<` select orientation, a seg()/unlerp()
 * helper (the `/ (hi - lo) * 0.333f` form folds to the same constants), `+ 0.0f`, `+ kz`, 1.0f in a local (arm or
 * function scope), commuted multiply, C++ (by value and const-ref helpers). A named pool entry for 1.0f
 * (g_ts4_script_constants[0]) is worse (35 off). min before max is 12 off.
 */
typedef unsigned int u32;
static const float kz = 0.0f;
u32 *ts4_stat_heat_color_88659F00(u32 *out, float t);
static __inline float q5f1e_max(float a, float b) { return (a - b >= kz) ? a : b; }
static __inline float q5f1e_min(float a, float b) { return (a - b >= kz) ? b : a; }
static __inline float q5f1e_clamp(float x, float lo, float hi) { return q5f1e_min(q5f1e_max(x, lo), hi); }

u32 *ts4_move_rating_heat_color_88678ED0(u32 *out, float x)
{
    float t;
    if (x > 6.0f) {
        t = (q5f1e_clamp(x, 6.0f, 9.0f) - 6.0f) * 0.11133333295583725f + 0.666f;
    } else if (x > 3.0f) {
        t = (q5f1e_clamp(x, 3.0f, 6.0f) - 3.0f) * 0.111f + 0.333f;
    } else {
        t = (q5f1e_clamp(x, 1.0f, 3.0f) - 1.0f) * 0.1665f;
    }
    ts4_stat_heat_color_88659F00(out, t);
    return out;
}
