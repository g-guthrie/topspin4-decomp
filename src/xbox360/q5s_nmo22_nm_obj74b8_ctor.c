/* 0x881BDC50: constructor of the object with vtable 0x880E74B8 (its scalar deleting destructor is 0x881BDD20,
 * q5s_nmo22_nm_guarded_free.cpp). Two empty strings from the default string manager (nil string + 0x10),
 * two inline sub-object ctors (zero three tail words, then 0x881C2590(arr, 30) / 0x881C6998(arr, 16) and
 * 0x881C5F68 on the second one's tail), a 2-bit mode field set to 1.
 * Lever N: the stores to +0x0C and +0x6CC go through pointer locals (else they are scheduled earlier). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo22CtMgr Q5sNmo22CtMgr;
typedef struct Q5sNmo22CtMgrVt { void *m0[4]; char *(*nil)(Q5sNmo22CtMgr *); } Q5sNmo22CtMgrVt;
struct Q5sNmo22CtMgr { Q5sNmo22CtMgrVt *vt; };
extern Q5sNmo22CtMgr *fn_881519D0(void);
extern char lbl_880E74B8[];
typedef struct Q5sNmo22CtArrA { u8 items[0x2d0]; u32 a, b, c; } Q5sNmo22CtArrA;
typedef struct Q5sNmo22CtArrB { u8 items[0x380]; u32 a, b, c; u32 pad; u8 tail[0x38]; } Q5sNmo22CtArrB;
extern void fn_881C2590(Q5sNmo22CtArrA *p, u32 n);
extern void ts4_sb38_grow_881C6998(Q5sNmo22CtArrB *p, u32 n);
extern void fn_881C5F68(void *p);
typedef struct Q5sNmo22CtObj {
    void *vt;
    u32 f4;
    char *name;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    Q5sNmo22CtArrA arr_a;  /* 0x1c */
    u8 pad2f8[8];
    Q5sNmo22CtArrB arr_b;  /* 0x300 */
    u32 f6c8, f6cc;
    u8 pad6d0[0x18];
    u8 fl_hi : 2;
    u8 fl_mode : 2;
    u8 fl_lo : 4;
    char *name2;           /* 0x6ec */
} Q5sNmo22CtObj;
static __forceinline void q5s_nmo22_ct_str_init(char **s)
{
    Q5sNmo22CtMgr *m = fn_881519D0();
    *s = m->vt->nil(m) + 0x10;
}
static __forceinline void q5s_nmo22_ct_a_init(Q5sNmo22CtArrA *a)
{
    a->a = 0;
    a->b = 0;
    a->c = 0;
    fn_881C2590(a, 0x1e);
}
static __forceinline void q5s_nmo22_ct_b_init(Q5sNmo22CtArrB *b)
{
    b->a = 0;
    b->b = 0;
    b->c = 0;
    ts4_sb38_grow_881C6998(b, 0x10);
    fn_881C5F68(b->tail);
}
Q5sNmo22CtObj *ts4_obj_880E74B8_ctor_881BDC50(Q5sNmo22CtObj *self)
{
    self->f4 = 0;
    self->vt = lbl_880E74B8;
    q5s_nmo22_ct_str_init(&self->name);
    { u32 *p = &self->fc; *p = 0; }
    self->f10 = 0;
    self->f18 = 0;
    q5s_nmo22_ct_a_init(&self->arr_a);
    q5s_nmo22_ct_b_init(&self->arr_b);
    self->f6c8 = 0;
    { u32 *p = &self->f6cc; *p = 0; }
    self->fl_mode = 1;
    q5s_nmo22_ct_str_init(&self->name2);
    return self;
}
