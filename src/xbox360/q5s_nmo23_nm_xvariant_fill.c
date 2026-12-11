/*
 * Tagged script variant (0x38 bytes): default-construct n variants in place (uninitialized fill).
 * Each: type 0, empty string (+0x10) from lbl_88D3E418 (or ts4_if_get_u32_lbl_88D45B38_8819A938),
 * empty wide string (+0x14) from lbl_88D3E414 (or fn_8819A9D8), placement Lua ref (+0x18) zeroed.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_xvariant_fill.c
 *          ts4_xvariant_construct_n_881C6A30=0x881C6A30 --flags /Oc   -> MATCH size 0xc4 (ltcg)
 * Shape: loop copies dst, then decrements n and advances dst before the body (as 881C6808);
 * both managers are ternaries, the wide one through a named local (direct ternary: str store
 * scheduled after the compare, 2 off). (no other source names it).
 */
typedef unsigned int u32;
typedef struct Q5sNmo23XvMgr Q5sNmo23XvMgr;
typedef struct Q5sNmo23XvMgrVt { void *f0, *f4, *f8, *fc; char *(*nil)(Q5sNmo23XvMgr *m); } Q5sNmo23XvMgrVt;
struct Q5sNmo23XvMgr { Q5sNmo23XvMgrVt *vt; };
typedef struct Q5sNmo23XvRef { u32 a0, a4, a8, pc, a10, p14, a18, p1c; } Q5sNmo23XvRef;
typedef struct Q5sNmo23Xv {
    int type; u32 pad4; u32 v8, vc; char *str; char *wstr; Q5sNmo23XvRef ref;
} Q5sNmo23Xv;
extern Q5sNmo23XvMgr *lbl_88D3E414;
extern Q5sNmo23XvMgr *fn_8819A9D8(void);
extern Q5sNmo23XvMgr *lbl_88D3E418;
extern Q5sNmo23XvMgr *ts4_if_get_u32_lbl_88D45B38_8819A938(void);

/* 0x881C6A30 */
void ts4_xvariant_construct_n_881C6A30(Q5sNmo23Xv *p, u32 n)
{
    for (; n != 0; ) {
        Q5sNmo23Xv *c = p;
        --n;
        ++p;
        if (c) {
            Q5sNmo23XvMgr *m;
            Q5sNmo23XvRef *r;
            c->type = 0;
            m = lbl_88D3E418 ? lbl_88D3E418 : ts4_if_get_u32_lbl_88D45B38_8819A938();
            c->str = m->vt->nil(m) + 0x10;
            { Q5sNmo23XvMgr *w = lbl_88D3E414; m = w ? w : fn_8819A9D8(); }
            c->wstr = m->vt->nil(m) + 0x10;
            r = &c->ref;
            if (r) {
                r->a0 = 0;
                r->a4 = 0;
                r->a18 = 0;
                r->a8 = 0;
                r->a10 = 0;
            }
        }
    }
}
