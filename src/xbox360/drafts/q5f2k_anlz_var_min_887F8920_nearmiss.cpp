/* nearmiss: 3 off (perm best 3); final store address association.
 * 0x887F8920 (min) and sister 0x887F8A50 (max, same body with `if (m < v) m = v`), LTCG /Oc with
 * --include ts4_var_fmin_node_881B53A0 --include ts4_set_u32_off0_887F7B18 and contexts
 * q5f1k_eng_var_fmin.c, cx40_ctx_c.c, pp1_pool_primer.c.
 * The two dead locals (count mod 8 == 2) fix the r7/r8 swap of self and the running minimum
 * (14 off without them).  Remaining 3 words at +0xf0: target `lwz r9,0(r11); add r4,r10,r9;
 * stwx r8,r4,r11` ((index*4 + off) + base), ours `add r4,r10,r11; lwz r3,0(r11); stwx r8,r4,r3`.
 * Tried: ~10 store spellings, nested accessors, d/out-node/sink locals x 8 pad counts (192-run grid),
 * plain C (7 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Q5f2kVmRel { int off; } Q5f2kVmRel;
typedef struct Q5f2kVmNode { u8 b0; u8 kind; u16 index; } Q5f2kVmNode;
typedef struct Q5f2kVmDesc { Q5f2kVmRel items; int count; int pad8; Q5f2kVmRel node; } Q5f2kVmDesc;
typedef struct Q5f2kVmBlk { char p0[0x24]; Q5f2kVmRel vars; } Q5f2kVmBlk;
typedef struct Q5f2kVmCtx { char p0[0x1c]; struct { char p0[0x20]; Q5f2kVmBlk *blk; } *db; } Q5f2kVmCtx;
class Q5f2kVmSink {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30();
    virtual void notify(u32 a, u32 b); /* +0x34 */
};
typedef struct Q5f2kVmOp { char p0[8]; u32 w8; char pc[0x14]; Q5f2kVmCtx *ctx; Q5f2kVmSink *sink; Q5f2kVmDesc *desc; u32 w2c; } Q5f2kVmOp;
extern "C" u32 *ts4_set_u32_off0_887F7B18(u32 *, u8);
extern "C" void ts4_var_fmin_node_881B53A0(Q5f2kVmOp *);
static void *q5f2k_vm_rel(Q5f2kVmRel *r) { return (char *)r + r->off; }
extern "C" u32 ts4_var_min_node_887F8920(Q5f2kVmOp *self)
{
    int pad0 = 0, pad1 = 0;
    Q5f2kVmDesc *d = self->desc;
    u32 tmp;
    switch (*ts4_set_u32_off0_887F7B18(&tmp, ((Q5f2kVmNode *)q5f2k_vm_rel(&d->node))->kind)) {
    case 0x95B29297u: {
        int m = 0, i;
        for (i = 0; i < d->count; i++) {
            int *p = &((int *)q5f2k_vm_rel(&self->ctx->db->blk->vars))[((Q5f2kVmNode *)q5f2k_vm_rel(&d->items))[i].index];
            if (i == 0) m = *p;
            else { int v = *p; if (m >= v) m = v; }
        }
        { Q5f2kVmNode *n = (Q5f2kVmNode *)q5f2k_vm_rel(&d->node); ((int *)q5f2k_vm_rel(&self->ctx->db->blk->vars))[n->index] = m; }
        { Q5f2kVmSink *k = self->sink; k->notify(self->w8, self->w2c); }
        break; }
    case 0xCD0B222Fu:
        ts4_var_fmin_node_881B53A0(self);
        break;
    }
    return 1;
}
