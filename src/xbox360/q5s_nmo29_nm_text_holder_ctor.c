/*
 * 0x881DD5E0: constructor of a 0x28-byte text holder. Base ctor fn_881F7958, vtable lbl_880E8BF0, three
 * empty strings from the default string manager (+0x10, +0x1c) and from lbl_88D3E414 or fn_8819A9D8 (+0x14),
 * zero words +0xc/+0x18/+0x24, flag byte +0x20 = 1. fn_ name kept: other sources call fn_881DD5E0.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_text_holder_ctor.c
 *          fn_881DD5E0=0x881DD5E0 --flags /Oc   -> MATCH (ltcg)
 * Shape: the three zero stores go through block-local pointers (`{ u32 *p = &self->fc; *p = 0; }`); plain
 * `self->fc = 0` lets the scheduler hoist them above the vtable and string stores (9 off).
 */
typedef unsigned int u32;
typedef struct Q5sNmo29TxHMgr Q5sNmo29TxHMgr;
typedef struct Q5sNmo29TxHMgrVt { void *f0, *f4, *f8, *fc; char *(*nil)(Q5sNmo29TxHMgr *m); } Q5sNmo29TxHMgrVt;
struct Q5sNmo29TxHMgr { Q5sNmo29TxHMgrVt *vt; };
typedef struct Q5sNmo29TxH {
    const void *vt; u32 f4, f8, fc; char *s10; char *w14; u32 f18; char *s1c; unsigned char b20; u32 f24;
} Q5sNmo29TxH;
extern Q5sNmo29TxHMgr *fn_881519D0(void);
extern Q5sNmo29TxHMgr *lbl_88D3E414;
extern Q5sNmo29TxHMgr *fn_8819A9D8(void);
extern void fn_881F7958(void *self);
extern const char lbl_880E8BF0[];
Q5sNmo29TxH *fn_881DD5E0(Q5sNmo29TxH *self)
{
    Q5sNmo29TxHMgr *m;
    fn_881F7958(self);
    self->vt = lbl_880E8BF0;
    { u32 *p = &self->fc; *p = 0; }
    m = fn_881519D0();
    self->s10 = m->vt->nil(m) + 0x10;
    m = lbl_88D3E414 ? lbl_88D3E414 : fn_8819A9D8();
    self->w14 = m->vt->nil(m) + 0x10;
    { u32 *p = &self->f18; *p = 0; }
    m = fn_881519D0();
    self->s1c = m->vt->nil(m) + 0x10;
    self->b20 = 1;
    { u32 *p = &self->f24; *p = 0; }
    return self;
}
