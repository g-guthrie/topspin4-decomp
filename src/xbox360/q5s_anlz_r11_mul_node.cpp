/*
 * q5s anlz: script variable "product" node (Swing_DLL.xex 0x887F8520).
 * The record at +0x28 holds a self-relative array of input variable refs (+0x0 offset, +0x4 count) and a
 * self-relative output ref (+0xc) whose byte 1 selects the variable type through the hash selector.
 * Type 0x95B29297 (int): multiply the inputs from the variable block's int section (+0x24), starting at 1,
 * store the product in the output variable and send event +0x2c for target +0x8 through slot 13 of the sink.
 * Type 0xCD0B222F (float): the float product node 0x881B5930. Always returns 1.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct EngVarRef { u8 k0; u8 kind; u16 idx; };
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

extern "C" u32 *ts4_set_u32_off0_887F7B18(u32 *out, u8 kind);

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
    void update(); /* 0x881B5930 */
};

/* 0x887F8520 */
extern "C" int ts4_anlz_mul_node_run_887F8520(EngFloatMulNode *self)
{
    EngMulRec *r = self->rec;
    int *rel = &r->out;
    u32 type;
    switch (*ts4_set_u32_off0_887F7B18(&type, ((EngVarRef *)((char *)rel + *rel))->kind)) {
    case 0x95B29297u: {
        int prod = 1;
        for (int i = 0; i < r->count; i++) {
            EngVarRef *refs = (EngVarRef *)((char *)&r->in + r->in);
            prod = *self->ivar(&refs[i]) * prod;
        }
        EngVarRef *o = (EngVarRef *)((char *)rel + *rel);
        *self->ivar(o) = prod;
        self->sink->send(self->target, self->ev_done);
        break;
    }
    case 0xCD0B222Fu:
        self->update();
        break;
    }
    return 1;
}
