/* nmo 2026-12-02: check = fn_check_ltcg --flags /Oc --context src/xbox360/cx40_ctx_c.c --context src/xbox360/pp1_pool_primer.c --include ts4_set_u32_off0_887F7B18 (1 off, as the matched sister 0x887F83B8). Also tried: out() accessor (val+ptr) at either site (the int site then re-reads rec: 67 off), an output VarRef/int* local before or after the operands, operands through named num/den locals in both load orders, one-expression form (20 off), an explicit (char*)rel + rel->rel, a copied Rel* local; 9x9 grid of function-top x int-case-block dead pads: 11 cells 1 off (same add), the rest restructure the switch (4-67 off). Address-taken local for rel->rel, for the Rel* or for the output VarRef* (the lever that fixed 0x887FAA48) restructures the switch too (62-67 off, size 0x144/0x154). */
/* nearmiss: 1 off; the int-case output add is `add r6,r8,r11` (ptr,val) in the target and `add r6,r11,r8` here. Operand order follows the number of locals in a cycle of 8 states (pads 0..6 tried on four int forms, an int* rel helper, local renames, fresh &self->rec->out): none matches. Sister 0x887F83B8 matched with 3 pad locals. */
/*
 * q5s anlz: script variable "quotient" node (Swing_DLL.xex 0x887F8CA0).
 * out = num / den for int (type 0x95B29297) or float (type 0xCD0B222F) variables; the numerator and
 * denominator refs are cached at +0x30 / +0x34, the output ref is the self-relative one at record +0xc.
 * Then event +0x2c for target +0x8 goes through slot 13 of the sink. Always returns 1.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Q5sAnlzDiv_VarRef { u8 k0; u8 kind; u16 idx; };
struct Q5sAnlzDiv_VarBlk { int off; char pad04[0x20]; int ints; char pad28[0x14]; int floats; };
struct Q5sAnlzDiv_VarOwner { char pad[0x20]; Q5sAnlzDiv_VarBlk *vars; };
struct Q5sAnlzDiv_VarCtx { char pad[0x1c]; Q5sAnlzDiv_VarOwner *owner; };
struct Q5sAnlzDiv_Rel { int rel; };
struct Q5sAnlzDiv_Rec { Q5sAnlzDiv_Rel in; int count; u32 k8; Q5sAnlzDiv_Rel out; };
static inline Q5sAnlzDiv_VarRef *q5s_anlz_div_rel(Q5sAnlzDiv_Rel *r) { return (Q5sAnlzDiv_VarRef *)((char *)r + r->rel); }

struct Q5sAnlzDiv_Sink {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void send(u32 target, u32 ev);
};

extern "C" u32 *ts4_set_u32_off0_887F7B18(u32 *out, u8 kind);

struct Q5sAnlzDiv_Node {
    void *vt;
    u32 k4;
    u32 target;
    char pad0c[0x14];
    Q5sAnlzDiv_VarCtx *ctx;
    Q5sAnlzDiv_Sink *sink;
    Q5sAnlzDiv_Rec *rec;
    u32 ev_done;
    Q5sAnlzDiv_VarRef *num;   /* +0x30 */
    Q5sAnlzDiv_VarRef *den;   /* +0x34 */

    Q5sAnlzDiv_VarRef *out()
    {
        Q5sAnlzDiv_Rel *r = &rec->out;
        return (Q5sAnlzDiv_VarRef *)(r->rel + (char *)r);
    }
    Q5sAnlzDiv_VarRef *in() { return q5s_anlz_div_rel(&rec->in); }
    int *ivar(const Q5sAnlzDiv_VarRef *r)
    {
        int *sec = &ctx->owner->vars->ints;
        return (int *)((char *)sec + *sec) + r->idx;
    }
    float *fvar(const Q5sAnlzDiv_VarRef *r)
    {
        int *sec = &ctx->owner->vars->floats;
        return (float *)((char *)sec + *sec) + r->idx;
    }
};

/* 0x887F8CA0 */
extern "C" int ts4_anlz_div_node_run_887F8CA0(Q5sAnlzDiv_Node *self)
{
    Q5sAnlzDiv_Rel *rel = &self->rec->out;
    u32 type;
    switch (*ts4_set_u32_off0_887F7B18(&type, q5s_anlz_div_rel(rel)->kind)) {
    case 0x95B29297u:
        {
int a = *self->ivar(self->num);
            int b = *self->ivar(self->den);
            *self->ivar(q5s_anlz_div_rel(rel)) = a / b;
        }
        self->sink->send(self->target, self->ev_done);
        break;
    case 0xCD0B222Fu:
        {
Q5sAnlzDiv_VarRef *n = self->num;
            Q5sAnlzDiv_VarRef *d = self->den;
            float b = *self->fvar(d);
            float a = *self->fvar(n);
            *self->fvar(q5s_anlz_div_rel(rel)) = a / b;
        }
        self->sink->send(self->target, self->ev_done);
        break;
    }
    return 1;
}
