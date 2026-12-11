/* 0x8819C090: Ts4WStr copy-construct with a string manager (ATL CSimpleStringT(const CSimpleStringT&, mgr) shape):
 * share the source buffer (AddRef via 0x8819C5F0) when it is not locked (refs >= 0) and has the same manager,
 * else start from the manager nil string (vtable slot 0x10) and SetString(src, len). Kept as fn_8819C090
 * (extern "C") because C callers (cw5_core_a.c, cw8_core_b.c) use that name. */
struct Q5sNmo22WcMgr;
struct Q5sNmo22WcHdr { Q5sNmo22WcMgr *mgr; int len; int alloc; int refs; };
struct Q5sNmo22WcMgrVt { void *m0[4]; Q5sNmo22WcHdr *(*nil)(Q5sNmo22WcMgr *); };
struct Q5sNmo22WcMgr { Q5sNmo22WcMgrVt *vt; };
extern "C" Q5sNmo22WcHdr *ts4_if_get_u32_offc_8819C5F0(Q5sNmo22WcHdr *h);
struct Ts4WStr {
    unsigned short *data;
    Q5sNmo22WcHdr *hdr() const { return (Q5sNmo22WcHdr *)data - 1; }
    void SetString(const unsigned short *src, int n);
};
extern "C" Ts4WStr *fn_8819C090(Ts4WStr *self, const Ts4WStr *src, Q5sNmo22WcMgr *mgr)
{
    Q5sNmo22WcHdr *h = src->hdr();
    if (h->refs >= 0 && h->mgr == mgr) {
        self->data = (unsigned short *)(ts4_if_get_u32_offc_8819C5F0(h) + 1);
    } else {
        self->data = (unsigned short *)(mgr->vt->nil(mgr) + 1);
        self->SetString(src->data, src->hdr()->len);
    }
    return self;
}
