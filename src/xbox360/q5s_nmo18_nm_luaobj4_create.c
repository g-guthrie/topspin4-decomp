/* 0x881B3368 / 0x881B3430: allocate (0x88 bytes, align 4) and construct an object holding four zeroed
 * LuaObject slots: field +4 cleared, vtable lbl_880E3818, then each LuaObject gets next/prev/state cleared
 * and its TObject set to nil (tt = 0, value = 0). The two creators differ only in the allocator's last
 * argument (2 vs 0). Route: LTCG, /Oc. The nested TObject helper is what leaves the dead `addi` of each
 * slot address seen in the original. */
typedef unsigned int u32;
extern void *lbl_88D45B38;
extern char lbl_880E3818[];
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a, u32 b);
typedef struct Q5sNmo18LoTv { int tt; u32 pad; u32 lo; u32 hi; } Q5sNmo18LoTv;
typedef struct Q5sNmo18LoRef { u32 next; u32 prev; Q5sNmo18LoTv v; void *state; u32 w7; } Q5sNmo18LoRef;
typedef struct Q5sNmo18LoObj { void *vt; u32 f4; Q5sNmo18LoRef r[4]; } Q5sNmo18LoObj;
static __inline void q5s_nmo18_lo_tv_nil(Q5sNmo18LoTv *v)
{
    v->tt = 0;
    v->lo = 0;
}
static __inline void q5s_nmo18_lo_ref_ctor(Q5sNmo18LoRef *o)
{
    o->next = 0;
    o->prev = 0;
    o->state = 0;
    q5s_nmo18_lo_tv_nil(&o->v);
}
static __inline void q5s_nmo18_lo_init(Q5sNmo18LoObj *p)
{
    p->f4 = 0;
    p->vt = lbl_880E3818;
    q5s_nmo18_lo_ref_ctor(&p->r[0]);
    q5s_nmo18_lo_ref_ctor(&p->r[1]);
    q5s_nmo18_lo_ref_ctor(&p->r[2]);
    q5s_nmo18_lo_ref_ctor(&p->r[3]);
}
Q5sNmo18LoObj *ts4_luaobj4_create_881B3368(void)
{
    Q5sNmo18LoObj *p = (Q5sNmo18LoObj *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x88, 4, 0, 2);
    if (p != 0) {
        q5s_nmo18_lo_init(p);
        return p;
    }
    return 0;
}
Q5sNmo18LoObj *ts4_luaobj4_create_881B3430(void)
{
    Q5sNmo18LoObj *p = (Q5sNmo18LoObj *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x88, 4, 0, 0);
    if (p != 0) {
        q5s_nmo18_lo_init(p);
        return p;
    }
    return 0;
}
