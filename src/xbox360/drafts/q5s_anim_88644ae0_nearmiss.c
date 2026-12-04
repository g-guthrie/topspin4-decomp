/* nearmiss: 17 off; blocker: loop shape. Target keeps the record offset as an IV (li r8,0x5d0; add r10,r8,base; addi r8,0x60) where every form here strength-reduces to a pointer with stfsu (same open family as 0x88645B98 'add; lvx with strength-reduced offset'). Head part matches on LTCG with pp1_pool_primer.c. */
#include "include/ts4/ts4.h"
#include "vx1_vector.h"

typedef struct AnimRec { char pad_0000[0x20]; float f20[4]; char pad_0030[0x20]; float f50[4]; } AnimRec;
typedef struct AnimCfg { char pad_0000[0x44]; int idx; } AnimCfg;
typedef struct AnimList { char *base; } AnimList;
typedef struct AnimSrc { char pad_0000[0x1d0]; __vector4 v1d0; } AnimSrc;
typedef struct AnimRoot {
    char pad_0000[0x28]; AnimSrc *src;
    char pad_002c[0x94 - 0x2c]; void *p94;
    char pad_0098[0xa8 - 0x98]; AnimCfg *cfg;
} AnimRoot;
extern AnimList *ts4_loop_call_seq_fn_884027D8_884029E8(void *p);

void fn_88644AE0(AnimRoot *self)
{
    AnimList *l = ts4_loop_call_seq_fn_884027D8_884029E8(self->p94);
    char *base = l->base;
    __vector4 tmp;
    float f;
    int off;
    int i;
    ((AnimRec *)(base + self->cfg->idx * 0x30))->f20[0] = 1.0f;
    ((AnimRec *)(base + self->cfg->idx * 0x30))->f20[1] = 1.0f;
    ((AnimRec *)(base + self->cfg->idx * 0x30))->f20[2] = 1.0f;
    ((AnimRec *)(base + self->cfg->idx * 0x30))->f20[3] = 1.0f;
    tmp = self->src->v1d0;
    f = *(float *)&tmp;
    for (i = 0, off = 0x5d0; i < 19; i++, off += 0x60) {
        AnimRec *r = (AnimRec *)(base + off);
        r->f20[0] = f; r->f20[1] = f; r->f20[2] = f; r->f20[3] = f;
        r->f50[0] = f; r->f50[1] = f; r->f50[2] = f; r->f50[3] = f;
    }
}
