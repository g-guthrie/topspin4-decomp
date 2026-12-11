/* 0x881AA7A0: fetch the manager singleton lbl_88D3E414 (created by fn_8819A9D8 when null), call its virtual slot
 * +0x10 and return, through the hidden return pointer, a one-word handle pointing 0x10 bytes into the result.
 * LTCG route, /Oc. */
typedef struct Q5sNmo17SgMgr Q5sNmo17SgMgr;
typedef struct Q5sNmo17SgMgrVtbl {
    void *slot[4];
    char *(*get)(Q5sNmo17SgMgr *self); /* +0x10 */
} Q5sNmo17SgMgrVtbl;
struct Q5sNmo17SgMgr {
    const Q5sNmo17SgMgrVtbl *vt;
};
extern Q5sNmo17SgMgr *lbl_88D3E414;
Q5sNmo17SgMgr *fn_8819A9D8(void);
typedef struct Q5sNmo17SgRef {
    char *p;
} Q5sNmo17SgRef;
Q5sNmo17SgRef *ts4_mgr_get_ref_881AA7A0(Q5sNmo17SgRef *out)
{
    Q5sNmo17SgMgr *m = lbl_88D3E414;
    if (m == 0)
        m = fn_8819A9D8();
    out->p = m->vt->get(m) + 0x10;
    return out;
}
