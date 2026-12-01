/* nearmiss: ~23 off (LTCG /Oc); 0x886F4448 ctor with default handle {0,0xFFFFF,0} at +0x28.
 * Blocker: target has a dead `addi r10,r3,8`, stores f0 twice and keeps `stb 0x3C=0` followed by
 * lbz/ori 1/stb (unmerged); cl merges the byte store and drops the second f0 store. Looks like
 * three inlined member ctors plus a base ctor whose stores are not DSEd in the original. */
#include "include/ts4/render.h"
typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8;
typedef struct M8 { int f8, fC, f10, f14, f18; u8 b1C; char pad1D[3]; int f20; float f24; } M8;
typedef struct M3C { u8 flags; char pad3D[3]; int f40; float f44, f48, f4C; } M3C;
typedef struct O { int f0, f4; M8 m; Ts4RendHandle h; char pad34[8]; M3C n; } O;
O *f(O *o)
{
    M8 *m;
    Ts4RendHandle *h;
    M3C *n;
    o->f0 = 0;
    m = &o->m;
    m->f8 = -1; m->fC = -1; m->f24 = 0.0f; m->f10 = -1; m->f14 = -1; m->f18 = -1; m->f20 = -1; m->b1C = 0;
    h = &o->h;
    h->node = 0; h->extra = 0; h->offset = 0xFFFFF;
    n = &o->n;
    n->flags = 0; n->f40 = 0; n->f44 = 0.0f; n->f48 = 0.0f; n->f4C = 0.0f;
    o->f0 = 0; o->f4 = 0;
    o->n.flags |= 1;
    return o;
}
