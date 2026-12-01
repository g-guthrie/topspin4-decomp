/* nearmiss: 6 off (r9/r10 swap only; perm_auto 172 candidates no gain); blocker: register numbering of the three float stores, no source lever found (regalloc.md REG class, open). Map: f=0x888CAA98 */
#include "include/ts4/ts4.h"
#include "vx1_vector.h"

static const float kZero = 0.0f;
static __inline float sel_min(float a, float b) { return (a - b >= kZero) ? b : a; }

typedef struct AnimRec { float f0; float f4; char pad_0008[0x28]; } AnimRec;
typedef struct AnimRig {
    char pad_0000[0x10]; AnimRec *recs;
    char pad_0014[0x8]; int *flags;
} AnimRig;
typedef struct AnimOwner { char pad_0000[0x94]; AnimRig *rig; } AnimOwner;
typedef struct AnimCtl {
    char pad_0000[0x210]; int root;
    char pad_0214[0x14]; unsigned int idx[3];
    char pad_0234[0x4c]; float t280; float t284;
} AnimCtl;

extern AnimRec *fn_88402390(AnimRig *rig, unsigned int i);
extern __vector4 *fn_884034B8(AnimRig *rig, int i, int create);

void fn_886456A0(AnimOwner *self, AnimCtl *ctl)
{
    AnimRig *rig = self->rig;
    unsigned int idx[2];
    float best;
    float d;
    int k;
    idx[0] = ctl->idx[0];
    idx[1] = ctl->idx[2];
    best = 3.402823466e+38f;
    for (k = 0; k < 2; k++) {
        unsigned int i = idx[k];
        AnimRec *r;
        if (!(rig->flags[i] & 2))
            r = &rig->recs[i];
        else
            r = fn_88402390(rig, i);
        best = sel_min(r->f4, best);
    }
    d = ctl->t280 - best;
    if (!(*(unsigned short *)&d & 0x8000)) {
        Vx1Vec v;
        __vector4 *p;
        v.v.v[0] = 0.0f;
        v.v.v[2] = 0.0f;
        v.v.v[3] = 0.0f;
        v.v.v[1] = sel_min(d, ctl->t284);
        p = fn_884034B8(rig, ctl->root, 1);
        *p = __vaddfp(*p, v.v);
    }
}
