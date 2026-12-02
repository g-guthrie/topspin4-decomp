/* nmo 2026-12-02: also tried `GlueHandle it = {0}` (0x178), a top-level `u32 kind = 0` (gives `li r10,0` + a live stw to kind: 0x16c), an unused iteration counter, a top-level `u8 busy = 0`, a named forward0 result pointer `pn = 0`, `ok` assigned after the decls, and a dead `u8 *pok = 0`: none produce the dead `li r9,0` (still 0x164). */
/* nearmiss: 1 off (target has one dead `li r9,0` at +0x1C before the root-handle copy, which shifts the rest by 4 bytes and moves the copy to r8/r7/r6; everything else, frame 0xD0 and the subic/subfe/and tail, is exact); concrete blocker: a zero-initialised local that dies before the first call; a top-level `u8 busy = 0` reproduces the li only in a saved register (r27), and C++ handle ctors, kind=0, and helper forms do not; 400 s perm_auto found nothing */
/* Swing_DLL.xex glue 0x88943390: walk the children of a fixed root handle; every child must release to one
 * of two accepted kind hashes, and then neither of two further fixed handles may answer their slot 0x1C query. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct GlueHandle { void **obj; u32 id; u32 extra; } GlueHandle;

extern const GlueHandle lbl_88C6B41C;
extern const GlueHandle lbl_88C6B428;
extern const GlueHandle lbl_88C6B434;
GlueHandle *ts4_handle_forward0_88610AC8(GlueHandle *out, GlueHandle *src);
GlueHandle *ts4_handle_forward0_88610948(GlueHandle *out, GlueHandle *src);
u32 *ts4_handle_release_881506A0(u32 *out, GlueHandle *src);
u32 ts4_handle_fwd_slot1c_8860ABB0(GlueHandle *h);

static __inline u8 glue_handle_is_null(const GlueHandle *h)
{
    return h->obj == 0 || h->id == 0xFFFFF;
}

u8 ts4_glue_children_accepted_88943390(void)
{
    GlueHandle root = lbl_88C6B41C;
    GlueHandle it;
    GlueHandle a;
    GlueHandle b;
    GlueHandle next;
    u8 ok = 1;
    ts4_handle_forward0_88610AC8(&it, &root);
    while (!glue_handle_is_null(&it)) {
        u32 kind;
        ts4_handle_release_881506A0(&kind, &it);
        if (kind != 0x471109D8u && kind != 0x982B2212u) {
            ok = 0;
            break;
        }
        it = *ts4_handle_forward0_88610948(&next, &it);
    }
    if (ok == 1) {
        u8 busy;
        a = lbl_88C6B428;
        busy = ts4_handle_fwd_slot1c_8860ABB0(&a) != 0 || (b = lbl_88C6B434, ts4_handle_fwd_slot1c_8860ABB0(&b) != 0);
        if (busy)
            ok = 0;
    }
    return ok;
}
