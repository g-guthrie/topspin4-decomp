/* q5s nmo30: 0x887CEB60. When the controller is enabled (+0x350), marks the target record (arg +0x2c)
 * dirty (+0x5f = 1), copies the controller's id (+0x354) to +0x50 and, if the arg carries a source
 * (+0x48), copies its unaligned float3 position (lvlx/lvrx + vsldoi 4 + vor) to +0x70, its float at
 * +0x10 to +0x80 and its word at +0xc to +0x88; finally sets the record's valid byte (+0x101). */
#include "vx1_vector.h"
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm);
#ifdef _MSC_VER
#pragma intrinsic(__vsldoi)
#endif

typedef unsigned char u8;
static __inline __vector4 q5s_nmo30_pp_load3(const void *p)
{
    __vector4 lo = __lvlx(p, 0);
    __vector4 hi = __lvrx(p, 12);
    hi = __vsldoi(hi, hi, 4);
    return __vor(lo, hi);
}

typedef struct Q5sNmo30PpSrc {
    float pos[3];
    int wc;                      /* +0xc */
    float f10;                   /* +0x10 */
} Q5sNmo30PpSrc;
typedef struct Q5sNmo30PpRec {
    char pad0[0x50];
    int id;                      /* +0x50 */
    char pad54[0xb];
    u8 dirty;                    /* +0x5f */
    char pad60[0x10];
    __vector4 pos;               /* +0x70 */
    float f80;                   /* +0x80 */
    int pad84;
    int w88;                     /* +0x88 */
    char pad8c[0x75];
    u8 valid;                    /* +0x101 */
} Q5sNmo30PpRec;
typedef struct Q5sNmo30PpArg {
    char pad0[0x2c];
    Q5sNmo30PpRec *rec;          /* +0x2c */
    char pad30[0x18];
    Q5sNmo30PpSrc *src;          /* +0x48 */
} Q5sNmo30PpArg;
typedef struct Q5sNmo30PpCtl {
    char pad0[0x350];
    u8 enabled;                  /* +0x350 */
    char pad351[3];
    int id;                      /* +0x354 */
} Q5sNmo30PpCtl;

void ts4_pose_publish_887CEB60(Q5sNmo30PpCtl *self, Q5sNmo30PpArg *a)
{
    Q5sNmo30PpSrc *s = a->src;
    Q5sNmo30PpRec *t = a->rec;
    if (self->enabled) {
        t->dirty = 1;
        t->id = self->id;
        if (s) {
            t->pos = q5s_nmo30_pp_load3(s);
            t->f80 = s->f10;
            t->w88 = s->wc;
        }
        t->valid = 1;
    }
}
