/* 0x881B5820: EngBoolNode binary boolean update. When the node's enable variable (+0x38) is set in the variable
 * block, evaluate virtual slot 14 on the two input variables (+0x3c, +0x40), store the u8 result into the output
 * variable named by the relative record at +0x28 (+0xc), then send the result event (+0x2c when true, +0x30 when
 * false) and the done event (+0x34) for target +0x8 through slot 13 of the sink at +0x24.
 * Dispatched from ts4_dispatch_by_hash_887F8870 (hash 0x4538B1F4). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct EngVarRef { u16 k0; u16 idx; };
struct EngVarBlk { int off; char pad04[0x20]; int ints; char pad28[0x14]; int floats; };
struct EngVarOwner { char pad[0x20]; EngVarBlk *vars; };
struct EngVarCtx { char pad[0x1c]; EngVarOwner *owner; };
struct EngRelRec { char pad[0xc]; int out; };

struct EngSink {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void send(u32 target, u32 ev);
};

struct EngBoolNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual u8 eval(u8 a, u8 b);
    u32 k4;
    u32 target;
    char pad0c[0x14];
    EngVarCtx *ctx;
    EngSink *sink;
    EngRelRec *rec;
    u32 ev_true;
    u32 ev_false;
    u32 ev_done;
    EngVarRef *enable;
    EngVarRef *in_a;
    EngVarRef *in_b;

    u8 *var(const EngVarRef *r)
    {
        EngVarBlk *v = ctx->owner->vars;
        return (u8 *)v + (v->off + r->idx);
    }
    void update();
};

void EngBoolNode::update()
{
    if (*var(enable)) {
        u8 r = eval(*var(in_a), *var(in_b));
        int *rel = &rec->out;
        EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
        *var(o) = r;
        if (r == 1) sink->send(target, ev_true);
        else sink->send(target, ev_false);
        sink->send(target, ev_done);
    }
}

#define ENG_NODE_COMMON \
    u32 k4; \
    u32 target; \
    char pad0c[0x14]; \
    EngVarCtx *ctx; \
    EngSink *sink; \
    EngRelRec *rec; \
    u32 ev_true; \
    u32 ev_false; \
    u32 ev_done; \
    EngVarRef *enable; \
    EngVarRef *in_a; \
    EngVarRef *in_b; \
    u8 *var(const EngVarRef *r) \
    { \
        EngVarBlk *v = ctx->owner->vars; \
        return (u8 *)v + (v->off + r->idx); \
    }

/* 0x881B5708: EngIntCmpNode - same as EngBoolNode::update on two int variables (section +0x24), slot 15. */
struct EngIntCmpNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual u8 eval(int a, int b);
    ENG_NODE_COMMON
    int *ivar(const EngVarRef *r)
    {
        int *sec = &ctx->owner->vars->ints;
        return (int *)((char *)sec + *sec) + r->idx;
    }
    void update();
};

void EngIntCmpNode::update()
{
    if (*var(enable)) {
        u8 r = eval(*ivar(in_a), *ivar(in_b));
        int *rel = &rec->out;
        EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
        *var(o) = r;
        if (r == 1) sink->send(target, ev_true);
        else sink->send(target, ev_false);
        sink->send(target, ev_done);
    }
}

/* 0x881B55F0: EngFloatCmpNode - same on two float variables (section +0x3c), slot 16. */
struct EngFloatCmpNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
    virtual u8 eval(float a, float b);
    ENG_NODE_COMMON
    float *fvar(const EngVarRef *r)
    {
        int *sec = &ctx->owner->vars->floats;
        return (float *)((char *)sec + *sec) + r->idx;
    }
    void update();
};

void EngFloatCmpNode::update()
{
    if (*var(enable)) {
        u8 r = eval(*fvar(in_a), *fvar(in_b));
        int *rel = &rec->out;
        EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
        *var(o) = r;
        if (r == 1) sink->send(target, ev_true);
        else sink->send(target, ev_false);
        sink->send(target, ev_done);
    }
}
