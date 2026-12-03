/* NEAR-MISS draft: fn_887F2D48 (0x1cc), ts4_ks_stick_887F2D48 -- 24 instructions off (size matches).
 * Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py \
 *   src/xbox360/drafts/q5s_nmo33_887F2D48_nearmiss.c ts4_ks_stick_887F2D48=fn_887F2D48 --flags /Oc
 * Behaviour: stick input filter for the key list.  Requires the input's pad/user (+0x28/+0x24) to match the
 *   object's (+0xdc/+0xd8) or the "any" ids lbl_88C6BFF8/lbl_88C6BFF4; for list modes BEF4/BEFC/BF04/BF0C
 *   fires when |in->z| exceeds script constant 0x664 (0x66c when held and not locked); for modes BEF0/BF00
 *   (not locked) when |in->x| exceeds 0x668.  On fire, takes the top entry (ts4_kt_top_887F1F00) and passes
 *   key 0xCCB6E1AC (top id 0x562D6436) or 0xC579E72F through fn_887F0CA0 to vslot 15 (+0x3c).
 * Needs `#pragma intrinsic(fabs)` (fabsf is a call).
 * Blocker: target hoists the in->a / in->b loads above the first compare and sets up the fn_887F0CA0
 *   args (addi r4 / mr r3) before the key-select diamond; ours does both later (scheduling only).
 * Tried: inline match helpers (by value, if/else -> cntlzw, worse), explicit locals, C++ reference param,
 *   if/else key, by-value key helper, /O1, /Os.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33KsIn { float x; char pad4[4]; float z; char padc[0x18]; u32 b; u32 a; u8 held; u8 locked; } Q5sNmo33KsIn;
typedef struct Q5sNmo33KsCur { char pad[0xc]; u32 id; } Q5sNmo33KsCur;
typedef struct Q5sNmo33KsVt { void *s[15]; void (*s3c)(void *, void *); } Q5sNmo33KsVt;
typedef struct Q5sNmo33KsObj { Q5sNmo33KsVt *vt; char pad4[8]; u32 mode; char pad10[0xc8]; u32 b; u32 a; } Q5sNmo33KsObj;
extern const float g_ts4_script_constants[];
extern u32 lbl_88C6BFF8, lbl_88C6BFF4;
extern u32 lbl_88C6BEF4, lbl_88C6BEFC, lbl_88C6BF04, lbl_88C6BF0C, lbl_88C6BEF0, lbl_88C6BF00;
extern Q5sNmo33KsCur *ts4_kt_top_887F1F00(Q5sNmo33KsObj *);
extern void *fn_887F0CA0(void *, const u32 *);
extern double fabs(double);
#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif

static __inline void *q5s_nmo33_ks_entry(Q5sNmo33KsObj *self, u32 k)
{
    u32 key = k;
    return fn_887F0CA0(self, &key);
}
void ts4_ks_stick_887F2D48(Q5sNmo33KsObj *self, Q5sNmo33KsIn *in)
{
    u8 ok;
    u8 go;
    u32 mode;
    {
        u32 v = in->a;
        u32 cur = self->a;
        ok = lbl_88C6BFF8 == cur || v == cur;
    }
    if (!ok)
        return;
    {
        u32 v = in->b;
        u32 cur = self->b;
        ok = lbl_88C6BFF4 == cur || v == cur;
    }
    if (!ok)
        return;
    go = 0;
    mode = self->mode;
    if (mode == lbl_88C6BEF4 || mode == lbl_88C6BEFC || mode == lbl_88C6BF04 || mode == lbl_88C6BF0C) {
        float th = g_ts4_script_constants[0x664 / 4];
        if (!in->locked && in->held)
            th = g_ts4_script_constants[0x66c / 4];
        if (fabs(in->z) > th)
            go = 1;
    }
    if (!in->locked && (mode == lbl_88C6BEF0 || mode == lbl_88C6BF00) && fabs(in->x) > g_ts4_script_constants[0x668 / 4])
        go = 1;
    if (go) {
        Q5sNmo33KsCur *cur = ts4_kt_top_887F1F00(self);
        if (cur) {
            Q5sNmo33KsVt *vt = self->vt;
            vt->s3c(self, q5s_nmo33_ks_entry(self, cur->id == 0x562D6436 ? 0xCCB6E1AC : 0xC579E72F));
        }
    }
}
