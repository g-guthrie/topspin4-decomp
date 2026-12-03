/* NEAR-MISS draft: fn_887E35D0 (0x1d4), ts4_reset_all_887E35D0 -- 4 instructions off (size, frame, relocs match).
 * Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py \
 *   src/xbox360/drafts/q5s_nmo33_887E35D0_nearmiss.cpp ts4_reset_all_887E35D0=fn_887E35D0 --flags /Oc
 * Behaviour: clears globals lbl_88D45A1C/lbl_88D4598F; resets the handle at +0x84 (if_set_u32_off0 into a
 *   12-byte handle passed by value to ts4_reset_handle_flags_887D5788); finalizes +0x364; clear_items();
 *   fn_887E0540(self, &0x0355373D, 0, -1); zeroes +0xa0/+0xa4; owned obj +0xf8: vslot 3 then delete;
 *   owned obj +0xfc: tag-remove 0xE93DDFF8 on it, vslot 4, delete; state +0x370 (signed null test):
 *   if vslot 28 && !vslot 29, spin on vslot 27; then a scoped request object (base ctor fn_88617D88,
 *   vt lbl_880F8188, 28 bytes) runs find_service(lbl_880E4EA0, 0x5F1D4916, 0x6A44C9C9), clears +8,
 *   moves the vec at +0x10, destroys the request.
 * Done: everything except the final call setup. Hash args as by-value one-word structs moved the
 *   0x5F1D4916 lis ahead of the vt materialisation (7 -> 4 off).
 * Blocker: `lis r6, 0x6a44` must also precede `subi r29` (vt lo) and the vt stw must follow both ori.
 * Tried: vt as char[]/int/void*[], base/derived req split, ctor taking the find args, hash temporaries
 *   (ctor), mixed struct/plain hash args, init order/scope of the hash locals, inline find wrapper,
 *   second-hash-first order (the 887E5538 fix; here 6 off), hash locals initialised before the req (frame grows).
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo33RsH { u32 a, b, c; } Q5sNmo33RsH;
struct Q5sNmo33RsReq;
extern "C" void *fn_88617D88(Q5sNmo33RsReq *r);
extern "C" void ts4_if_call_seq_lbl_880F7EE4_88617D28(Q5sNmo33RsReq *r);
extern "C" int lbl_880F8188;
struct Q5sNmo33RsReq {
    void *vt; char pad4[24];
    __forceinline Q5sNmo33RsReq() { fn_88617D88(this); vt = &lbl_880F8188; }
    __forceinline ~Q5sNmo33RsReq() { vt = &lbl_880F8188; ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
class Q5sNmo10ItxObj { public: void clear_items(); };
struct Q5sNmo33RsObj;
struct Q5sNmo33RsObjVt {
    void *s0[3]; void (*v3)(Q5sNmo33RsObj *); void (*v4)(Q5sNmo33RsObj *);
};
struct Q5sNmo33RsDel { void (*dtor)(Q5sNmo33RsObj *, u32); };
struct Q5sNmo33RsObj { Q5sNmo33RsObjVt *vt; };
struct Q5sNmo33RsSt;
struct Q5sNmo33RsStVt { void *s[27]; u8 (*step)(Q5sNmo33RsSt *); u8 (*idle)(Q5sNmo33RsSt *); int (*done)(Q5sNmo33RsSt *); };
struct Q5sNmo33RsSt { Q5sNmo33RsStVt *vt; };
typedef struct Q5sNmo33RsSelf {
    char pad0[8]; u8 f8; char pad9[7]; char vec10[0x74]; void *src84; char pad88[0x18]; u32 fa0, fa4;
    char pada8[0x50]; Q5sNmo33RsObj *ff8; Q5sNmo33RsObj *ffc; char pad100[0x264]; char obj364[0xc]; Q5sNmo33RsSt *st370;
} Q5sNmo33RsSelf;
extern "C" {
extern u8 lbl_88D45A1C;
extern u8 lbl_88D4598F;
extern const char lbl_880E4EA0[];
extern Q5sNmo33RsH *ts4_if_set_u32_off0_8862C0E8(Q5sNmo33RsH *out, void *src);
extern Q5sNmo33RsH *ts4_reset_handle_flags_887D5788(Q5sNmo33RsH *out, Q5sNmo33RsH key);
extern void ts4_object_finalize_881B4590(void *p);
extern void fn_887E0540(Q5sNmo33RsSelf *self, u32 *key, u32 a, int b);
extern void ts4_tag_items_remove_887E2958(Q5sNmo33RsObj *self, u32 *key);
typedef struct Q5sNmo33RsHash { u32 v; } Q5sNmo33RsHash;
extern void ts4_if_get_ts4_find_service_8862B028(Q5sNmo33RsReq *r, const char *name, Q5sNmo33RsHash a, Q5sNmo33RsHash b);
extern void ts4_vec204_move_tail_881B9148(void *p);
}
static __forceinline void q5s_nmo33_rs_del(Q5sNmo33RsObj *o) { if (o) ((Q5sNmo33RsDel *)o->vt)->dtor(o, 1); }
extern "C" void ts4_reset_all_887E35D0(Q5sNmo33RsSelf *self)
{
    Q5sNmo33RsH h, r;
    u32 key;
    lbl_88D45A1C = 0;
    lbl_88D4598F = 0;
    ts4_if_set_u32_off0_8862C0E8(&h, self->src84);
    ts4_reset_handle_flags_887D5788(&r, h);
    ts4_object_finalize_881B4590(self->obj364);
    ((Q5sNmo10ItxObj *)self)->clear_items();
    key = 0x355373D;
    fn_887E0540(self, &key, 0, -1);
    self->fa0 = 0;
    self->fa4 = 0;
    if (self->ff8) {
        self->ff8->vt->v3(self->ff8);
        q5s_nmo33_rs_del(self->ff8);
        self->ff8 = 0;
    }
    if (self->ffc) {
        key = 0xE93DDFF8;
        ts4_tag_items_remove_887E2958(self->ffc, &key);
        self->ffc->vt->v4(self->ffc);
        q5s_nmo33_rs_del(self->ffc);
        self->ffc = 0;
    }
    if ((int)(unsigned long)self->st370 != 0 && self->st370->vt->idle(self->st370) && !self->st370->vt->done(self->st370)) {
        while (!self->st370->vt->step(self->st370))
            ;
    }
    {
        Q5sNmo33RsReq req;
        Q5sNmo33RsHash ha, hb; ha.v = 0x5F1D4916; hb.v = 0x6A44C9C9;
        ts4_if_get_ts4_find_service_8862B028(&req, lbl_880E4EA0, ha, hb);
        self->f8 = 0;
        ts4_vec204_move_tail_881B9148(self->vec10);
    }
}
