/* nearmiss: 12 off; blocker: register numbering of the vtable address (lis/subi) vs the member address (addi r11,r3,0x5c): target allocates &sub first; C, C++ ctor with virtual member, LTCG with 0x88600F98 as callee and a 160-candidate targeted perm all give the same 12 */
#include "include/ts4/ts4.h"

extern char lbl_880F9574[];
extern unsigned int ts4_if_call_seq_lbl_880F90BC_886049F0(unsigned int a0, unsigned int a1);
extern void *memset(void *d, int c, unsigned int n);

typedef struct AnimSub { void *vtbl; char body[0x1C]; } AnimSub;

static __inline void anim_sub_init(AnimSub *p, unsigned int a)
{
    p->vtbl = lbl_880F9574;
    ts4_if_call_seq_lbl_880F90BC_886049F0((unsigned int)p->body, a);
}

typedef struct AnimState {
    unsigned int f_000, f_004, f_008, f_00c, f_010, f_014, f_018, f_01c, f_020, f_024, f_028;
    unsigned int f_02c, f_030, f_034, f_038, f_03c, f_040, f_044, f_048, f_04c;
    unsigned char f_050, f_051; char pad_0052[0xA];
    struct AnimSub sub;
    unsigned int f_07c, f_080; char pad_0084[0x10];
    unsigned int f_094; char buf_098[0x80]; char buf_118[0x88];
    unsigned __int64 f_1a0, f_1a8;
} AnimState;

AnimState *fn_8864C170(AnimState *s, unsigned int a)
{
    s->f_00c = 0; s->f_010 = 0; s->f_014 = 0; s->f_018 = 0; s->f_01c = 0; s->f_020 = 0;
    s->f_02c = 0; s->f_030 = 0; s->f_034 = 0; s->f_038 = 0; s->f_03c = 0; s->f_040 = 0;
    anim_sub_init(&s->sub, a);
    s->f_004 = 0; s->f_008 = 0; s->f_07c = 0; s->f_000 = 0; s->f_04c = 0; s->f_024 = 0; s->f_028 = 0;
    s->f_044 = 0; s->f_048 = 0; s->f_080 = 0; s->f_094 = 0; s->f_050 = 0;
    memset(s->buf_118, 0, 0x88);
    memset(s->buf_098, 0, 0x80);
    s->f_051 = 0;
    s->f_1a8 = 0;
    s->f_1a0 = 0xFFFFFFFFu;
    return s;
}
