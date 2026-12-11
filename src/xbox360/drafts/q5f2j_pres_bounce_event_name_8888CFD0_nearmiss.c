/* nearmiss: 17 off (no perm run); plain route; fn_8888CFD0 (pres, bounce event name).
 * Frame: the target has 0x30 unused bytes below the up vector (0x80); only a padded local reproduces it here.
 * In the target the up vector and the dot result are separate objects sharing one slot (three addi of 0x80
 * in the order lvlx r8 / stvx r6 / lvrx r7, as the unpadded form with F3 up + Vx1Vec result gives, but then
 * the frame is 0x30 short). Also open: K(0x38) goes through f0 and K(0x564) is loaded before the vector ops.
 * Tried: by-value F3 args / make3 inline (real copies, frame +0x10 each), C++ ctor forms, out-pointer vector
 * helpers (slots removed), padded result struct (no slot sharing). */
/* Swing_DLL.xex 0x8888CFD0 (pres): event name for a ball bounce: a speed word from the float at +0x54
 * (three thresholds) and an angle word from dot(up, direction at +0x48) / speed (two thresholds), formatted
 * into the bounce event path. */
#include "vx1_vector.h"
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm);
#pragma intrinsic(__vsldoi)
typedef unsigned int u32;
typedef struct Q5f2jBnF3 { float x, y, z; } Q5f2jBnF3;
typedef struct Q5f2jBnName { const char *p; char buf[0x10c]; } Q5f2jBnName;
typedef struct Q5f2jBnInfo { char p0[0x48]; Q5f2jBnF3 dir; float speed; } Q5f2jBnInfo;
extern char g_ts4_script_constants[];
extern const float lbl_8814B440;
extern const char lbl_880DE500[], lbl_880DD8C0[], lbl_880DE50C[], lbl_880DD8C8[], lbl_880DE514[], lbl_880DE51C[], lbl_880DE524[];
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void ts4_small_string256_from_cstr_881A5020(Q5f2jBnName *out, const char *s);
#define Q5F2J_BN_K(off) (*(const float *)(g_ts4_script_constants + (off)))
Q5f2jBnName *fn_8888CFD0(Q5f2jBnName *out, const Q5f2jBnInfo *info);
static __inline __vector4 q5f2j_bn_load3(const Q5f2jBnF3 *p)
{
    __vector4 lo = __lvlx(p, 0);
    __vector4 hi = __lvrx(p, 12);
    hi = __vsldoi(hi, hi, 4);
    return __vor(lo, hi);
}
Q5f2jBnName *fn_8888CFD0(Q5f2jBnName *out, const Q5f2jBnInfo *info)
{
    char text[64];
    Q5f2jBnName s0, s1;
    struct { __vector4 pad[3]; Vx1Vec up; } t;
    float speed = info->speed;
    float ratio;
    const char *w;
    if (speed < Q5F2J_BN_K(0x404)) w = lbl_880DE500;
    else if (speed < Q5F2J_BN_K(0x688)) w = lbl_880DD8C0;
    else if (speed < Q5F2J_BN_K(0x604)) w = lbl_880DE50C;
    else w = lbl_880DD8C8;
    ts4_small_string256_from_cstr_881A5020(&s0, w);
    t.up.v.v[1] = Q5F2J_BN_K(0x38);
    t.up.v.v[0] = lbl_8814B440;
    t.up.v.v[2] = lbl_8814B440;
    t.up.v = __vmsum3fp(q5f2j_bn_load3((const Q5f2jBnF3 *)&t.up), q5f2j_bn_load3(&info->dir));
    ratio = t.up.v.v[0] / speed;
    if (ratio < Q5F2J_BN_K(0x564)) w = lbl_880DE514;
    else if (ratio < Q5F2J_BN_K(0x464)) w = lbl_880DE50C;
    else w = lbl_880DE51C;
    ts4_small_string256_from_cstr_881A5020(&s1, w);
    ts4_format_text(text, sizeof(text), lbl_880DE524, s1.p, s0.p);
    ts4_small_string256_from_cstr_881A5020(out, text);
    return out;
}
