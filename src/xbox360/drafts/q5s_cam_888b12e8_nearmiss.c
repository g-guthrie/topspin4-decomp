/* nearmiss: 3 off; global base choice: the target holds lbl_880CB15E in r31 and recomputes
 * `subi r4,r31,0x927` (= lbl_880CA837) for each of the first two clone_byte calls, then passes r31.
 * Holding lbl_880CA837 (this file) gives the mirror `mr r4,r31` x2 + `addi r4,r31,0x927`.
 * Declaring lbl_880CB15E[] and indexing [-0x927] twice makes MSVC CSE the subi into r30 (98 off);
 * two separate externs give a second lis/addi pair (14 off). perm_auto: 222 candidates, best 3.
 * Function 0x888B12E8: publish the tracker's three outputs to the data-tree handle at lbl_88D45964+0x74.
 * Check: fn_check_ltcg --include 88165D80/88164450/88610778/clone_byte --context
 * d2a_init_range_and_run_service_opt_88164450.c fam2_handle_forward.c clone_byte_with_object_context.c
 * pp1_pool_primer.c --flags /Oc.
 * nmo9 2026-12-02: still 3 off. MSVC anchors an address constant at the symbol base (offset 0): with offsets 1 and
 * 0x928 r31 = sym+0 and both calls add. So the target's anchor lbl_880CB15E is a symbol base and the other two
 * are negative offsets from it. Every negative spelling (scalar or array lbl_880CB15E, `- 0x927`, `+ -0x927`,
 * `[-0x927]`, a u32 cast, a held local) is not folded into an address constant: the base is hoisted into r30 and
 * the subi is CSE'd into r31 (98 off). No effect: evaluation order (a local made first), struct with two
 * members, ternary flag helper (plain or forceinline). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct CamXRef { void *node; u32 offset; u32 extra; } CamXRef;
typedef struct CamXObj { void **vt; } CamXObj;
typedef void (*CamXSetStr)(CamXObj *self, CamXRef *at, u32 offset, const char *s, u32 n);
typedef struct CamMgr { u8 pad00[0x74]; CamXRef data; } CamMgr;
typedef struct CamTracker CamTracker;
typedef struct CamTrackerVtbl { void *slot[7]; u8 (*is_active)(CamTracker *self); } CamTrackerVtbl;
struct CamTracker { CamTrackerVtbl *vt; char pad4[0x6c]; float *out70; float *out74; float *out78; };
extern CamMgr *lbl_88D45964;
extern const char lbl_880DC0C4[];
extern const u8 lbl_880CA837[];
extern CamXRef *ts4_handle_forward_88610778(CamXRef *out, CamXRef *in, u32 *key);
extern CamXRef *ts4_init_range_and_run_service_opt_88164450(CamXRef *out, CamXRef *in, u32 *key, u32 count);
extern CamXRef *ts4_init_range_and_run_service_opt_88165D80(CamXRef *out, CamXRef *in, u32 *key, u32 count);
extern void ts4_clone_byte_with_object_context(CamXRef *h, const u8 *value);

static u8 cam_xd_null(const CamXRef *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

void ts4_cam_publish_tracker_888B12E8(CamTracker *self)
{
    CamXRef h;
    CamXRef c;
    CamXRef tmp;
    CamXRef *p;
    u32 k1, k2, k3, k4, k5;
    if (!self->vt->is_active(self) || self->out70 == 0 || self->out74 == 0 || self->out78 == 0)
        return;
    h = lbl_88D45964->data;
    if (cam_xd_null(&h))
        return;
    k1 = 0x9594CECBu;
    ts4_handle_forward_88610778(&c, &h, &k1);
    k2 = 0xFE11D138u;
    p = ts4_init_range_and_run_service_opt_88165D80(&tmp, &c, &k2, 7);
    ((CamXSetStr)((CamXObj *)p->node)->vt[11])((CamXObj *)p->node, p, p->offset, lbl_880DC0C4, 7);
    k3 = 0xA28597C8u;
    ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &c, &k3, 0), &lbl_880CA837[0]);
    k4 = 0x7315E0C9u;
    ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &c, &k4, 0), &lbl_880CA837[0]);
    k5 = 0xB01F4F95u;
    ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &c, &k5, 0), &lbl_880CA837[0x927]);
}
