/*
 * q5s anlz: script variable "difference" node (Swing_DLL.xex 0x887F83B8).
 * Same record as the product node 0x887F8520: out = in[0] - in[1], for int (type 0x95B29297, int section
 * +0x24) or float (type 0xCD0B222F, float section +0x3c) variables; then event +0x2c for target +0x8 goes
 * through slot 13 of the sink. Always returns 1.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Q5sAnlzSub_VarRef { u8 k0; u8 kind; u16 idx; };
struct Q5sAnlzSub_VarBlk { int off; char pad04[0x20]; int ints; char pad28[0x14]; int floats; };
struct Q5sAnlzSub_VarOwner { char pad[0x20]; Q5sAnlzSub_VarBlk *vars; };
struct Q5sAnlzSub_VarCtx { char pad[0x1c]; Q5sAnlzSub_VarOwner *owner; };
struct Q5sAnlzSub_Rel { int rel; };
struct Q5sAnlzSub_Rec { Q5sAnlzSub_Rel in; int count; u32 k8; Q5sAnlzSub_Rel out; };
static inline Q5sAnlzSub_VarRef *q5s_anlz_sub_rel(Q5sAnlzSub_Rel *r) { return (Q5sAnlzSub_VarRef *)((char *)r + r->rel); }

struct Q5sAnlzSub_Sink {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void send(u32 target, u32 ev);
};

extern "C" u32 *ts4_set_u32_off0_887F7B18(u32 *out, u8 kind);

struct Q5sAnlzSub_Node {
    void *vt;
    u32 k4;
    u32 target;
    char pad0c[0x14];
    Q5sAnlzSub_VarCtx *ctx;
    Q5sAnlzSub_Sink *sink;
    Q5sAnlzSub_Rec *rec;
    u32 ev_done;

    Q5sAnlzSub_VarRef *out()
    {
        Q5sAnlzSub_Rel *r = &rec->out;
        return (Q5sAnlzSub_VarRef *)(r->rel + (char *)r);
    }
    Q5sAnlzSub_VarRef *in() { return q5s_anlz_sub_rel(&rec->in); }
    int *ivar(const Q5sAnlzSub_VarRef *r)
    {
        int *sec = &ctx->owner->vars->ints;
        return (int *)((char *)sec + *sec) + r->idx;
    }
    float *fvar(const Q5sAnlzSub_VarRef *r)
    {
        int *sec = &ctx->owner->vars->floats;
        return (float *)((char *)sec + *sec) + r->idx;
    }
};

/* 0x887F83B8 */
extern "C" int ts4_anlz_sub_node_run_887F83B8(Q5sAnlzSub_Node *self)
{
    u32 type;
    int op1_pad0 = 0, op1_pad1 = 0, op1_pad2 = 0; /* unused: three locals set the operand order of the int-case add */
    switch (*ts4_set_u32_off0_887F7B18(&type, self->out()->kind)) {
    case 0x95B29297u:
        {
            Q5sAnlzSub_VarRef *refs = self->in();
            int a = *self->ivar(&refs[0]);
            int b = *self->ivar(&refs[1]);
            *self->ivar(self->out()) = a - b;
        }
        self->sink->send(self->target, self->ev_done);
        break;
    case 0xCD0B222Fu:
        {
            Q5sAnlzSub_VarRef *refs = self->in();
            float a = *self->fvar(&refs[0]);
            float b = *self->fvar(&refs[1]);
            *self->fvar(self->out()) = a - b;
        }
        self->sink->send(self->target, self->ev_done);
        break;
    }
    return 1;
}
