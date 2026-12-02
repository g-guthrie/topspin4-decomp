/* nmo2 2026-12-02: 881B5BD0 still 1 off (merge add r31,r4 vs r4,r31). Tried: lever A address-taken copy of the element (flips the in-loop even add, merge unchanged, 3 off), of the accumulator, and of sum itself (&sum: 38 off); lever B byte-offset counter inside guard (73 off); cached count; u32 sum; u32 index (3 off); while loop; sum + *p via pointer local; decl order; reverse loop. The merge add order does not follow any source form tried. */
/* nearmiss: 1 off each (0x881B5BD0 +0xd4 add r10,r4,r31; 0x881B5A88 +0xe0 fadds f0,f0,f13); concrete blocker: operand order of the merge add MSVC creates when it unrolls the sum loop 2x (matching-tips.md 'Period-8 pads': not fixed by pads, accumulator forms, loop shapes; tried OP1 pads 1-7, x+sum, while/for, cached refs). Plain route (tools/fn_check.py /Oc) and LTCG agree; the float zero must be the 0.0f literal on the plain route. */
/* 0x881B5BD0 / 0x881B5A88: summing nodes. The record at +0x28 holds a self-relative array of input variable refs
 * (+0x0 offset, +0x4 count) and a self-relative output ref (+0xc). Sum the inputs from the variable block's int
 * section (+0x24) or float section (+0x3c), store the sum in the output variable and send event +0x2c for target
 * +0x8 through slot 13 of the sink at +0x24. Dispatched from ts4_dispatch_by_hash_887F8330. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" float g_ts4_event_value;

struct EngVarRef { u16 k0; u16 idx; };
struct EngVarBlk { int off; char pad04[0x20]; int ints; char pad28[0x14]; int floats; };
struct EngVarOwner { char pad[0x20]; EngVarBlk *vars; };
struct EngVarCtx { char pad[0x1c]; EngVarOwner *owner; };
struct EngSumRec { int in; int count; u32 k8; int out; };

struct EngSink {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void send(u32 target, u32 ev);
};

struct EngSumNode {
    void *vt;
    u32 k4;
    u32 target;
    char pad0c[0x14];
    EngVarCtx *ctx;
    EngSink *sink;
    EngSumRec *rec;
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
    void sum_ints();
    void sum_floats();
};

void EngSumNode::sum_ints()
{
    EngSumRec *r = rec;
    int sum = 0;
    for (int i = 0; i < r->count; i++) {
        EngVarRef *refs = (EngVarRef *)((char *)&r->in + r->in);
        sum = *ivar(&refs[i]) + sum;
    }
    int *rel = &r->out;
    EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
    *ivar(o) = sum;
    sink->send(target, ev_done);
}

void EngSumNode::sum_floats()
{
    EngSumRec *r = rec;
    float sum = 0.0f;
    for (int i = 0; i < r->count; i++) {
        EngVarRef *refs = (EngVarRef *)((char *)&r->in + r->in);
        sum = *fvar(&refs[i]) + sum;
    }
    int *rel = &r->out;
    EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
    *fvar(o) = sum;
    sink->send(target, ev_done);
}
