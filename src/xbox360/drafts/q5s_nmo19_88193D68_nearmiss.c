/* nearmiss: 5 off; blocker: scheduler order of req[1] stack store vs self->state=0, and mr r29 vs stw 0x58 in state init */
/* nmo19 2026-12-03: base = work/q5/tmp_nm/nmo18/cs2.c (5 off, first diff +0x1c).
 * Tried without change: state field init reorders (f64 first/mode last/reverse: 6-8 off), req as struct,
 * req declared in caller before vt store, req[1] before req[0] (all 5 off), C++ placement-new ctor with
 * sub-object ctor for 0x58..0x60 (8 off).
 * check: run.sh <this> fn_88193D68=0x88193D68 --flags /Oc */
typedef unsigned int u32;
extern char lbl_880DD7F4[], lbl_880DD44C[], lbl_880DD4E4[], lbl_880DD4F8[];
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void fn_881976E0(void *p, u32 v);
extern void *fn_8857BFA8(void *a, u32 b, u32 c, u32 d);
extern void *fn_8857C130(void *a, u32 b, u32 c);
extern void *ts4_call_seq_lbl_880DD434_88193BE0(void *mem);
typedef struct Q5sNmo18CtState { u32 f0[20]; u32 mode; u32 f54; u32 f58; u32 f5c; u32 f60; u32 f64; } Q5sNmo18CtState;
typedef struct Q5sNmo18CtHandle { void *vt; void *h; } Q5sNmo18CtHandle;
typedef struct Q5sNmo18CtList { u32 count; u32 used; u32 cap; u32 grow; u32 f10[4]; } Q5sNmo18CtList;
typedef struct Q5sNmo18CtObj {
    void *vt;
    Q5sNmo18CtState *state;
    u32 arg;
    u32 fc;
    u32 f10[2];
    u32 f18[2];
    Q5sNmo18CtHandle ev;
    Q5sNmo18CtHandle sem;
    u32 f30;
    u32 file[0x8c / 4];
    void *owner;
    Q5sNmo18CtList l1;
    Q5sNmo18CtList l2;
} Q5sNmo18CtObj;
static __inline void q5s_nmo18_ct_list_init(Q5sNmo18CtList *l)
{
    l->count = 0;
    l->used = 0;
    l->f10[0] = 0;
    l->f10[1] = 0;
    l->f10[2] = 0;
    l->f10[3] = 0;
    l->grow = 10;
    l->cap = 16;
}
static __inline Q5sNmo18CtState *q5s_nmo18_ct_new_state(void)
{
    u32 req[2];
    Q5sNmo18CtState *p;
    req[0] = 1000;
    req[1] = 0;
    p = (Q5sNmo18CtState *)ts4_dispatch2_88199068(0, 0x68, req);
    if (p != 0) {
        p->mode = 3;
        p->f64 = 0;
        p->f58 = 0;
        p->f5c = 0;
        p->f60 = 0;
        return p;
    }
    return 0;
}
static __inline void q5s_nmo18_ct_ev_init(Q5sNmo18CtHandle *e)
{
    e->vt = lbl_880DD4E4;
    e->h = 0;
    e->h = fn_8857BFA8(0, 0, 50000000, 0);
}
static __inline void q5s_nmo18_ct_sem_init(Q5sNmo18CtHandle *e)
{
    e->vt = lbl_880DD4F8;
    e->h = 0;
    e->h = fn_8857C130(0, 0, 0);
}
Q5sNmo18CtObj *fn_88193D68(Q5sNmo18CtObj *self, u32 arg)
{
    Q5sNmo18CtState *st;
    self->vt = lbl_880DD7F4;
    self->state = 0;
    st = q5s_nmo18_ct_new_state();
    if (self->state != 0) ts4_handler_run_node_881992A8(0, self->state);
    self->state = st;
    self->arg = arg;
    self->vt = lbl_880DD44C;
    fn_881976E0(self->f10, 0);
    fn_881976E0(self->f18, 1);
    q5s_nmo18_ct_ev_init(&self->ev);
    q5s_nmo18_ct_sem_init(&self->sem);
    self->f30 = 0;
    ts4_call_seq_lbl_880DD434_88193BE0(self->file);
    self->owner = self->file;
    q5s_nmo18_ct_list_init(&self->l1);
    q5s_nmo18_ct_list_init(&self->l2);
    self->file[2] = 0;
    return self;
}
