/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): dispatch of a self-relative node reference on its type hash
 * (eng subsystem, Q5S round 3). The node sits at (char *)ref + ref->rel; type 0xC4BAA666 is a
 * self-relative table indexed by ctx->variant (+0x28C, 8-byte entries).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_node_type_dispatch.json (context list from --auto-context;
 * fn_886D16F8 has no body yet and stays external).
 */
typedef unsigned int u32;
typedef struct Ts4NodeRef { int rel; u32 type; } Ts4NodeRef;
typedef struct Ts4NodeCtx { char pad_000[0x28C]; int variant; } Ts4NodeCtx;
extern void ts4_blend_pair_forward_886C4D10(void *self, void *node, Ts4NodeCtx *ctx, void *b, int off);
extern void ts4_scale_range_with_gain_886D1910(void *self, void *node, Ts4NodeCtx *ctx, void *b, int off);
extern void fn_886D16F8(void *self, void *node, Ts4NodeCtx *ctx, void *b, int off);
extern void ts4_apply_range_gain_cur_886D6C60(void *self, void *node, Ts4NodeCtx *ctx, void *b, int off);

/* Swing_DLL.xex 0x88262B00 */
void ts4_node_type_dispatch_88262B00(void *self, Ts4NodeRef *ref, Ts4NodeCtx *ctx, void *b, int off)
{
    if (ref->type == 0x8361F2CAu) {
        ts4_blend_pair_forward_886C4D10(self, (char *)ref + ref->rel, ctx, b, off);
    } else if (ref->type == 0xA0B2A282u) {
        ts4_scale_range_with_gain_886D1910(self, (char *)ref + ref->rel, ctx, b, off);
    } else if (ref->type == 0x1F84BB8Du) {
        fn_886D16F8(self, (char *)ref + ref->rel, ctx, b, off);
    } else if (ref->type == 0x2DB2D90Fu) {
        ts4_apply_range_gain_cur_886D6C60(self, (char *)ref + ref->rel, ctx, b, off);
    } else if (ref->type == 0xC4BAA666u) {
        int *tab = (int *)((char *)ref + ref->rel);
        int *ent = (int *)((char *)tab + ctx->variant * 8 + *tab);
        ts4_scale_range_with_gain_886D1910(self, (char *)ent + *ent, ctx, b, off);
    }
}
