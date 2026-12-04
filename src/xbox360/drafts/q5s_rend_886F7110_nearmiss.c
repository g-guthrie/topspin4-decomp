/* nmo4 2026-12-02: still 1 off (srwi vs rldicl). Tried u32 field, inline setter with u32/int count, XDK-style MASKENCODE (30), named u32 shift local, `& 63` (rldicl 62,58), (u64) cast; (unsigned short)/(int) casts give srwi but 8 off, (u32)(r>>2) 16 off. */
/* nearmiss: g5 1 off (g4 8 off), fn_check_ltcg /Oc + pp1_pool_primer; blocker: pending-mask shift count is rldicl in ours vs srwi in target with an unsigned count, and the (int) cast form (g4) gives srwi but moves the stores. Same inline D3D SetVertexShaderConstantF form as open 0x888C00A0 / 0x8890C618; ~50 count forms and perm_auto (240 s) did not find it. Revisit when one of that family matches. */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef struct Vec4f { float x, y, z, w; } Vec4f;
typedef union Dev { u64 pending[1]; Vec4f all[0x200]; } Dev;
typedef struct Elem { int reg; float v[4]; } Elem;
typedef struct Vec { Elem *begin, *end; } Vec;
extern char *lbl_88D45AD4;
void g4(Vec *v)
{
    Dev *d = *(Dev **)(lbl_88D45AD4 + 0x15720);
    Elem *e = v->begin, *end = v->end;
    for (; e != end; e++) {
        int r = e->reg;
        const float *p = e->v;
        d->all[r + 0x78].x = p[0];
        d->all[r + 0x78].y = p[1];
        d->all[r + 0x78].z = p[2];
        d->all[r + 0x78].w = p[3];
        d->pending[0] |= 0x8000000000000000ui64 >> (int)((u32)r >> 2);
    }
}
void g5(Vec *v)
{
    Dev *d = *(Dev **)(lbl_88D45AD4 + 0x15720);
    Elem *e = v->begin, *end = v->end;
    for (; e != end; e++) {
        int r = e->reg;
        const float *p = e->v;
        d->all[r + 0x78].x = p[0];
        d->all[r + 0x78].y = p[1];
        d->all[r + 0x78].z = p[2];
        d->all[r + 0x78].w = p[3];
        d->pending[0] |= 0x8000000000000000ui64 >> ((u32)r / 4);
    }
}
