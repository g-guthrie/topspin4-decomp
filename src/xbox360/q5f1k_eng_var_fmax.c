/* Q5 F1k: script float-variable "max" node, 0x881B5150 (Top Spin 4, Xbox 360, Swing_DLL.xex).
 * Float mode of the variable max node (called from ts4_var_max_node_887F8A50 for mode 0xCD0B222F): take the
 * maximum of the input float variables (relative-offset float table at +0x3C of the context's variable block),
 * store it in the output variable and notify the sink (virtual slot +0x34). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Q5f1kRel { int off; } Q5f1kRel;
typedef struct Q5f1kNode { u8 b0; u8 kind; u16 index; } Q5f1kNode;
typedef struct Q5f1kDesc { Q5f1kRel items; int count; int pad8; Q5f1kRel node; } Q5f1kDesc;
typedef struct Q5f1kBlk { char p0[0x24]; Q5f1kRel vars; char p28[0x14]; Q5f1kRel fvars; } Q5f1kBlk;
typedef struct Q5f1kCtx { char p0[0x1c]; struct { char p0[0x20]; Q5f1kBlk *blk; } *db; } Q5f1kCtx;
typedef struct Q5f1kSink Q5f1kSink;
typedef struct Q5f1kSinkVt { void *v00[13]; void (*notify)(Q5f1kSink *self, u32 a, u32 b); /* +0x34 */ } Q5f1kSinkVt;
struct Q5f1kSink { const Q5f1kSinkVt *vt; };
typedef struct Q5f1kOp { char p0[8]; u32 w8; char pc[0x14]; Q5f1kCtx *ctx; Q5f1kSink *sink; Q5f1kDesc *desc; u32 w2c; } Q5f1kOp;
static const float q5f1k_zero = 0.0f;
/* The table select (fcmpu/mfcr/lfsx +-1/fsel) needs __fself(a - b, ...) plus a use of the named zero in the TU. */
#ifdef _MSC_VER
float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
#define __fself(x, a, b) ((x) >= 0.0f ? (a) : (b))
#endif
static __inline float q5f1k_max(float a, float b) { return __fself(a - b, a, b); }
static __inline void *q5f1k_rel(Q5f1kRel *r) { return (char *)r + r->off; }

void ts4_var_fmax_node_881B5150(Q5f1kOp *self)
{
    Q5f1kDesc *d = self->desc;
    float m = q5f1k_zero;
    int i;
    for (i = 0; i < d->count; i++) {
        float *p = &((float *)q5f1k_rel(&self->ctx->db->blk->fvars))[((Q5f1kNode *)q5f1k_rel(&d->items))[i].index];
        if (i == 0) m = *p;
        else m = q5f1k_max(m, *p);
    }
    { Q5f1kNode *n = (Q5f1kNode *)q5f1k_rel(&d->node); ((float *)q5f1k_rel(&self->ctx->db->blk->fvars))[n->index] = m; }
    { Q5f1kSink *k = self->sink; k->vt->notify(k, self->w8, self->w2c); }
}
