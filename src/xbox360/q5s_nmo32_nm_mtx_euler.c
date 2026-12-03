/* 0x887D0378: rotation matrix (row-major 3x4 floats) to Euler angles: pitch = asin(-m[1]) (fn_881A4458), then
 * yaw = atan2(m9, m5) and roll = atan2(m2, m0) (fn_88564BF8, double), or the gimbal-lock forms with roll = 0
 * when pitch reaches +-pi/2. LTCG route, /Oc, context pp1_pool_primer.c (pi/2 literals hit pool +0xe4/+0xe8).
 * Name kept as fn_887D0378: fk2_006.c and d2e_generated_calls_886FC0A8.c call it. */
typedef struct NmoEu_M { float m[12]; } NmoEu_M;
extern float fn_881A4458(float x);
extern double fn_88564BF8(double y, double x);
extern const float g_ts4_event_value;
void fn_887D0378(NmoEu_M *mx, float *yaw, float *roll, float *pitch)
{
    float p = fn_881A4458(-mx->m[1]);
    *pitch = p;
    if (p < 1.5707963705062866f) {
        if (p > -1.5707963705062866f) {
            *yaw = (float)fn_88564BF8(mx->m[9], mx->m[5]);
            *roll = (float)fn_88564BF8(mx->m[2], mx->m[0]);
        } else {
            float t = (float)fn_88564BF8(-mx->m[8], mx->m[10]);
            *roll = g_ts4_event_value;
            *yaw = -t;
        }
    } else {
        *yaw = (float)fn_88564BF8(-mx->m[8], mx->m[10]);
        *roll = g_ts4_event_value;
    }
}
