/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - Q5S shot r7: test an arc of ground segments against a shape.
 * Points on a circle of the owner's radius around `base` (ts4_polar_offset_xz_8867D9A0) at the start angle and
 * at four further steps of span * script constant 0x29c; each consecutive pair is tested with
 * ts4_ground_segment_hit_886937F0, which writes the hit point. The two angles arrive as one-float structs in r4/r5.
 * Codegen: the script constant is read through an address-taken local (fp-operand-order rule A), which puts it
 * second in the fmuls; the first point is written into a named local (its lvx reads r1+0x50), the later ones are
 * read through the returned pointer; `found` with break keeps the li r27,0 / mr r3,r27 exit.
 * LTCG route with both callees kept out of line (flags(/Ob1) contexts). The callee's int return is read as a byte
 * (clrlwi r3,24), so it is declared unsigned char here. */
#include "vx1_vector.h"
extern float g_ts4_script_constants[];  /* [0x29c / 4]: angle step scale */
typedef struct Q5sR7Angle { float v; } Q5sR7Angle;
typedef struct Q5sR7Arc { char pad_00[0x20]; float radius; /* +0x20 */ } Q5sR7Arc;
typedef struct Shape Shape;             /* opaque, see me_ts4_ground_segment_hit.c */
__vector4 *ts4_polar_offset_xz_8867D9A0(__vector4 *out, __vector4 base, float dist, float angle);
unsigned char ts4_ground_segment_hit_886937F0(__vector4 a, __vector4 b, Shape *s, __vector4 *out);

/* Swing_DLL.xex 0x886938E0 */
int ts4_arc_hit_886938E0(Q5sR7Arc *o, __vector4 base, Q5sR7Angle start, Q5sR7Angle span, Shape *s, __vector4 *out)
{
    float a0 = start.v;
    float k;
    float *pk = &k;
    float d;
    int found = 0;
    int i;
    __vector4 prev, t1;
    *pk = g_ts4_script_constants[0x29c / 4];
    d = span.v * k;
    ts4_polar_offset_xz_8867D9A0(&prev, base, o->radius, a0);
    for (i = 1; i <= 4; i++) {
        __vector4 cur = *ts4_polar_offset_xz_8867D9A0(&t1, base, o->radius, (float)i * d + a0);
        if (ts4_ground_segment_hit_886937F0(prev, cur, s, out)) {
            found = 1;
            break;
        }
        prev = cur;
    }
    return found;
}
