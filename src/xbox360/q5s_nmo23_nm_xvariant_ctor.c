/*
 * Tagged script variant (0x38 bytes, see q5s_eng_xvariant_assign.c): default ctor and copy ctor.
 * Default: type 0, empty string (+0x10) from the default string manager, empty wide string (+0x14)
 * from lbl_88D3E414 (or fn_8819A9D8 when unset), placement-constructed Lua ref (+0x18) zeroed.
 * Copy: default-construct, then ts4_xvariant_assign_881C6168. fn_ names kept: other sources call them.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_xvariant_ctor.c
 *          fn_881C5F68=0x881C5F68 fn_881C60C8=0x881C60C8 --flags /Oc   -> MATCH both (ltcg)
 * Shape: the shared init must be __forceinline (a static helper stays out of line); the wide-string
 * manager is a ternary `lbl ? lbl : fn()` (an if-assign gives bne/fallthrough in the copy ctor).
 */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5S_NMO23_XV_INLINE static __forceinline
#else
#define Q5S_NMO23_XV_INLINE static inline
#endif
typedef struct Q5sNmo23XvMgr Q5sNmo23XvMgr;
typedef struct Q5sNmo23XvMgrVt { void *f0, *f4, *f8, *fc; char *(*nil)(Q5sNmo23XvMgr *m); } Q5sNmo23XvMgrVt;
struct Q5sNmo23XvMgr { Q5sNmo23XvMgrVt *vt; };
typedef struct Q5sNmo23XvRef { u32 a0, a4, a8, pc, a10, p14, a18, p1c; } Q5sNmo23XvRef;
typedef struct Q5sNmo23Xv {
    int type; u32 pad4; u32 v8, vc; char *str; char *wstr; Q5sNmo23XvRef ref;
} Q5sNmo23Xv;
extern Q5sNmo23XvMgr *fn_881519D0(void);
extern Q5sNmo23XvMgr *lbl_88D3E414;
extern Q5sNmo23XvMgr *fn_8819A9D8(void);
extern Q5sNmo23Xv *ts4_xvariant_assign_881C6168(Q5sNmo23Xv *d, const Q5sNmo23Xv *s);

Q5S_NMO23_XV_INLINE Q5sNmo23Xv *q5s_nmo23_xv_init(Q5sNmo23Xv *self)
{
    Q5sNmo23XvMgr *m;
    Q5sNmo23XvRef *r;
    self->type = 0;
    m = fn_881519D0();
    self->str = m->vt->nil(m) + 0x10;
    m = lbl_88D3E414 ? lbl_88D3E414 : fn_8819A9D8();
    self->wstr = m->vt->nil(m) + 0x10;
    r = &self->ref;
    if (r) {
        r->a0 = 0;
        r->a4 = 0;
        r->a18 = 0;
        r->a8 = 0;
        r->a10 = 0;
    }
    return self;
}

/* 0x881C5F68: default ctor */
Q5sNmo23Xv *fn_881C5F68(Q5sNmo23Xv *self)
{
    return q5s_nmo23_xv_init(self);
}

/* 0x881C60C8: copy ctor */
Q5sNmo23Xv *fn_881C60C8(Q5sNmo23Xv *self, const Q5sNmo23Xv *src)
{
    q5s_nmo23_xv_init(self);
    ts4_xvariant_assign_881C6168(self, src);
    return self;
}
