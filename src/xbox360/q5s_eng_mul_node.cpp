/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8).
 * 0x881B5930: float product node. The record at +0x28 holds a self-relative array of input variable refs (+0x0
 * offset, +0x4 count) and a self-relative output ref (+0xc). Multiply the inputs from the variable block's float
 * section (+0x3c), starting at 1.0f, store the product in the output variable and send event +0x2c for target +0x8
 * through slot 13 of the sink at +0x24. Same layout as the summing nodes 0x881B5A88 / 0x881B5BD0 (parked drafts).
 * Route: LTCG (/Oc), context pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_mul_node.json.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct EngVarRef { u16 k0; u16 idx; };
struct EngVarBlk { int off; char pad04[0x20]; int ints; char pad28[0x14]; int floats; };
struct EngVarOwner { char pad[0x20]; EngVarBlk *vars; };
struct EngVarCtx { char pad[0x1c]; EngVarOwner *owner; };
struct EngMulRec { int in; int count; u32 k8; int out; };

struct EngSink {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void send(u32 target, u32 ev);
};

struct EngFloatMulNode {
    void *vt;
    u32 k4;
    u32 target;
    char pad0c[0x14];
    EngVarCtx *ctx;
    EngSink *sink;
    EngMulRec *rec;
    u32 ev_done;

    int *ivar(const EngVarRef *r)
    {
        int *sec = &ctx->owner->vars->ints;
        return (int *)((char *)sec + *sec) + r->idx;
    }
    float *fvar(const EngVarRef *r)
    {
        int *sec = &ctx->owner->vars->floats;
        return (float *)((char *)sec + *sec) + r->idx;
    }
    void update();
};

void EngFloatMulNode::update()
{
    EngMulRec *r = rec;
    float prod = 1.0f;
    for (int i = 0; i < r->count; i++) {
        EngVarRef *refs = (EngVarRef *)((char *)&r->in + r->in);
        prod = *fvar(&refs[i]) * prod;
    }
    int *rel = &r->out;
    EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
    *fvar(o) = prod;
    sink->send(target, ev_done);
}
