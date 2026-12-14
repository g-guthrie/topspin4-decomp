#include "host_compat.h"
/* nmo31: append records to the self-relative lists at mgr+0x1F4 (16-byte list at +0xC, 20-byte list at +0). The 16-byte push re-reads the count through an inline accessor (clrrwi copy). LTCG route, no context. */
typedef unsigned int u32;

typedef struct Q5sNmo31Rl_E16 { u32 a; u32 b; u32 c; u32 d; } Q5sNmo31Rl_E16;
typedef struct Q5sNmo31Rl_E20 { u32 a; u32 b; u32 d; u32 c; u32 idx; } Q5sNmo31Rl_E20;
typedef struct Q5sNmo31Rl_Lists {
    int off20; u32 n20; u32 pad8; int off16; u32 n16;
} Q5sNmo31Rl_Lists;
typedef struct Q5sNmo31Rl_Mgr { char pad[0x1f4]; Q5sNmo31Rl_Lists lists; } Q5sNmo31Rl_Mgr;
typedef struct Q5sNmo31Rl_Root { char pad[0x54]; Q5sNmo31Rl_Mgr *mgr; } Q5sNmo31Rl_Root;
typedef struct Q5sNmo31Rl_Obj { char pad[0x1c]; u32 f1c; char p20[0x64]; u32 f84; } Q5sNmo31Rl_Obj;
typedef struct Q5sNmo31Rl_Src { Q5sNmo31Rl_Obj *obj; u32 vals[1]; } Q5sNmo31Rl_Src;

extern Q5sNmo31Rl_Root *lbl_88D45A14;

static __inline Q5sNmo31Rl_E16 *q5s_nmo31_rl_at16(int *b, u32 i) { return (Q5sNmo31Rl_E16 *)((char *)b + *b) + i; }
static __inline Q5sNmo31Rl_E20 *q5s_nmo31_rl_at20(int *b, u32 i) { return (Q5sNmo31Rl_E20 *)((char *)b + *b) + i; }
static __inline Q5sNmo31Rl_Lists *q5s_nmo31_rl_get(Q5sNmo31Rl_Lists *l) { return l; }
TS4_UNUSED_HELPER static __inline Q5sNmo31Rl_Lists *q5s_nmo31_rl_lists(void) { return &lbl_88D45A14->mgr->lists; }

void ts4_rl_push16_887D54F8(Q5sNmo31Rl_Src *s, u32 i)
{
    Q5sNmo31Rl_Lists *l = &lbl_88D45A14->mgr->lists;
    int *base = &l->off16;
    Q5sNmo31Rl_E16 *e;
    q5s_nmo31_rl_get(l)->n16++;
    e = q5s_nmo31_rl_at16(base, q5s_nmo31_rl_get(l)->n16 - 1);
    e->a = s->obj->f84;
    e->b = s->obj->f1c;
    e->c = s->vals[i];
}

void ts4_rl_push20_887D5560(Q5sNmo31Rl_Src *s, u32 i)
{
    Q5sNmo31Rl_Lists *l = &lbl_88D45A14->mgr->lists;
    int *base = &l->off20;
    Q5sNmo31Rl_E20 *e;
    l->n20++;
    e = q5s_nmo31_rl_at20(base, l->n20 - 1);
    e->a = s->obj->f84;
    e->b = s->obj->f1c;
    e->idx = i;
    e->c = s->vals[i];
}
