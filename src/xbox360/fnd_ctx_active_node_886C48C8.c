/* FND context: stand-in for fn_886C48C8 (newest planner node whose [start, end] window holds t), compile with
 * flags(/Ob1). Its only job in a link is to tell LTCG that the callee leaves f1 alone, so a caller such as
 * fnd_hand_layer_update_886D6AD0 can reuse t in f1 after the call. Not a match itself: the target compares
 * (t - start) directly with zero before the table select, this compiles an extra `fsubs a - b`
 * (near-miss notes: src/xbox360/drafts/fnd_886C48C8_nearmiss.c). */
static const float fnd_ctx_an_zero = 0.0f;

typedef struct FndCtxAnNode {
    unsigned char pad00[0x20];
    float weight;               /* +0x20 */
    float start;                /* +0x24 */
    float end;                  /* +0x28 */
} FndCtxAnNode;
typedef struct FndCtxAnLayers {
    unsigned char pad00[0x04];
    FndCtxAnNode **begin;       /* +0x04 */
    FndCtxAnNode **end;         /* +0x08 */
} FndCtxAnLayers;

static __inline float fnd_ctx_an_min(float a, float b) { return (a - b >= fnd_ctx_an_zero) ? b : a; }
static __inline unsigned char fnd_ctx_an_inside(FndCtxAnNode *n, float t)
{
    return fnd_ctx_an_min(t - n->start, n->end - t) >= fnd_ctx_an_zero;
}

int fn_886C48C8(FndCtxAnLayers *self, float t)
{
    int i;
    for (i = (int)(self->end - self->begin) - 1; i >= 0; i--) {
        FndCtxAnNode *n = self->begin[i];
        if (n->weight != fnd_ctx_an_zero && fnd_ctx_an_inside(n, t))
            return i;
    }
    return -1;
}
