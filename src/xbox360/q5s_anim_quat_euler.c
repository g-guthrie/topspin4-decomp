/* Quaternion to Euler angles (Swing_DLL.xex, plain route).
 * 2.0f is a literal (__real@40000000 = lbl_8814B45C); 1.0f, -1.0f and +-pi/2 come from
 * g_ts4_script_constants (+0x0, +0x38, +0xe8, +0xe4) through one shared base. */
typedef struct Q5sQuat { float x, y, z, w; } Q5sQuat;

double fn_88564BF8(double y, double x);   /* CRT atan2 */
double fn_88569B08(double x);             /* CRT asin */
extern float g_ts4_script_constants[];

/* 0x8864E0F0: *a and *b are the negated atan2 angles of the two planes, *c the negated asin of
 * 2(xy + zw), clamped to -pi/2 / +pi/2 when the argument is >= 1 / <= -1.
 * Loading the 1.0f limit into a local before the *b store is what places its lfs ahead of the store. */
void ts4_anim_quat_to_euler_8864E0F0(const Q5sQuat *q, float *a, float *b, float *c)
{
    float w = q->w;
    float x = q->x;
    float ww = w * w;
    float xx = x * x;
    float y = q->y;
    float z = q->z;
    float yy = y * y;
    float zz = z * z;
    float s, tb, one;
    *a = -(float)fn_88564BF8((x * w - z * y) * 2.0f, ww - xx - zz + yy);
    tb = -(float)fn_88564BF8((y * w - z * x) * 2.0f, xx + ww - zz - yy);
    one = g_ts4_script_constants[0];
    *b = tb;
    s = (y * x + z * w) * 2.0f;
    if (s >= one)
        *c = g_ts4_script_constants[0xe4 / 4];
    else if (s <= g_ts4_script_constants[0x38 / 4])
        *c = g_ts4_script_constants[0xe8 / 4];
    else
        *c = -(float)fn_88569B08(s);
}
