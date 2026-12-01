/* nearmiss: 76 off (size 0x128 vs 0x140); concrete blocker: the min-select inside the 2-iteration loop stays a branch (fcmpu/bge/fmr) while the target if-converts it to mfcr/lfsx/fsel with the zero hoisted to f30; the same w5c_min helper after the loop does if-convert. Tried accessor helper, value local, explicit ternary, max form. LTCG: --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#define W5C_SEL
#include "w5c_types.h"
#include "vx1_vector.h"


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
        best = w5c_min(r->f4, best);
    }
    d = ctl->t280 - best;
    if (!(*(unsigned short *)&d & 0x8000)) {
        Vx1Vec v;
        __vector4 *p;
        v.v.v[0] = 0.0f;
        v.v.v[2] = 0.0f;
        v.v.v[3] = 0.0f;
        v.v.v[1] = w5c_min(d, ctl->t284);
        p = fn_884034B8(rig, ctl->root, 1);
        *p = __vaddfp(*p, v.v);
    }
}
