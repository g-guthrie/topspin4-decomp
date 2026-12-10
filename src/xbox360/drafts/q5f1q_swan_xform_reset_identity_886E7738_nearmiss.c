/* nearmiss: 2 off (plain; perm best 2, 244 candidates); eq tier copy was 3 off. Blocker: the target emits
 * both vector stores right after the two loads (stvx rot, stvx pos, then the five zero words); every
 * source form lets the scheduler interleave the word stores between them. Tried: store order, direct
 * global assignment, by-value/pointer inline setters, a {rot,pos} pair struct, words first.
 * Swing_DLL.xex 0x886E7738 (swan): reset a transform to identity and mark it dirty. */
#include "af1_vector.h"
typedef unsigned int u32;
typedef struct Q5Xf { __vector4 rot; __vector4 pos; char p20[0x38]; u32 a, b, c, d, e; u32 dirty; } Q5Xf;
extern const __vector4 lbl_880FC770;
extern const __vector4 lbl_880FC760;
void ts4_xform_reset_identity_886E7738(Q5Xf *self)
{
    __vector4 rot = lbl_880FC770, pos = lbl_880FC760;
    self->pos = pos;
    self->rot = rot;
    self->b = 0;
    self->a = 0;
    self->c = 0;
    self->d = 0;
    self->e = 0;
    self->dirty = 1;
}
