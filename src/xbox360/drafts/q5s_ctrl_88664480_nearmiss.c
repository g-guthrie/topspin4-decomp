/* nearmiss: 0x1F8 vs 0x200 (8 bytes short; 88 instr off mostly from the register shift); concrete blocker: the target materialises a ninth hash 0xED7ECDA7 (lis/ori into r5, saved regs r25..r31) that no compare ever uses, i.e. a case whose body became empty only after switch lowering and loop-invariant hoisting. Every empty/dead body tried here (break, continue, dead local, dead local array, self-assign, default:, if-else chain, C++) is folded before hoisting, so the constant vanishes. Rest of the body (8-case tree rooted at 0x7580CF94, ctr loop, src copy) lines up. Likely an LTCG-inlined empty callee (log/assert) in the original. */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef struct Cfg {
    char _p0[0x80];
    u32 a80, a84, a88, a8c, a90, a94, a98, a9c, aa0;
    float aa4;
    u32 aa8, aac;
} Cfg;
typedef struct Src { char _p0[0x20]; u32 v20, v24, v28; float v2c; u32 v30; } Src;
typedef struct Obj { char _p0[0x38]; Cfg *cfg; char _p1[0x54 - 0x3c]; Src *src; } Obj;
typedef struct Pair { u32 key; u32 value; } Pair;
typedef struct Desc { char _p0[0xc]; int list; } Desc;
extern const float g_ts4_event_value;
static __inline Ts4RelArray *list_of(int *p) { return (Ts4RelArray *)(*p + (char *)p); }

void fn_88664480(Obj *self, Desc *d)
{
    u32 i, n;
    int *lp = &d->list;
    self->cfg->a84 = 0x968230B3;
    self->cfg->a94 = 0x968230B3;
    self->cfg->a90 = 0x968230B3;
    self->cfg->a8c = 0x968230B3;
    self->cfg->a88 = 0x968230B3;
    self->cfg->a80 = 0x968230B3;
    self->cfg->a98 = 0x968230B3;
    self->cfg->a9c = 0x968230B3;
    self->cfg->aa0 = 0x968230B3;
    self->cfg->aa4 = g_ts4_event_value;
    self->cfg->aa8 = 0x968230B3;
    self->cfg->aac = 0x968230B3;
    if (d->list == -1) return;
    n = list_of(lp)->count;
    for (i = 0; i < n; i++) {
        Ts4RelArray *arr = list_of(lp);
        Pair *base = (Pair *)((char *)arr + arr->offset);
        switch (base[i].key) {
        case 0x7580CF94: self->cfg->a80 = base[i].value; break;
        case 0x31541BEB: self->cfg->a84 = base[i].value; break;
        case 0x7E04871F: self->cfg->a88 = base[i].value; break;
        case 0x6661DE14: self->cfg->a8c = base[i].value; break;
        case 0x84A6DA86: self->cfg->a90 = base[i].value; break;
        case 0x2ADCCD7E:
            if (self->src) {
                Src *s;
                self->cfg->a94 = base[i].value;
                s = self->src;
                self->cfg->a98 = s->v20;
                self->cfg->a9c = s->v24;
                self->cfg->aa0 = s->v28;
                self->cfg->aa4 = s->v2c;
                self->cfg->aa8 = s->v30;
            }
            break;
        case 0x2EDDE6B8: self->cfg->aac = base[i].value; break;
        case 0xED7ECDA7: continue;
        }
    }
}
