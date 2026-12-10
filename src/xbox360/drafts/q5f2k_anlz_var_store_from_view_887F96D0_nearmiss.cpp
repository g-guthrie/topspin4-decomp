/* nearmiss: 7 off (perm best 7, 153 candidates); offset load before the null test + prologue order.
 * Swing_DLL.xex 0x887F96D0 (anlz): store a typed xdata view value into a script variable; sister of
 * q5f2d_anlz_var_store_from_handle.cpp (0x887FEA98) with the value fetched through
 * ts4_handle_forward_88150770 and the view's type()/data() virtuals (type codes 8/1/2/9/3).
 * LTCG /Oc --auto-context (fam2_handle_forward.c, cx40_ctx_c.c, pp1_pool_primer.c).
 * Remaining: target does `std r5,0xb0(r1)` before `mr r30,r3`, and loads the view offset (r5) before
 * the target null test, with `li r11,0` after the `ori` (the bool-returning member form gets the li
 * right but then one store arm is always wrong for every pad count 0..7).
 * The three unused locals select the add association of all five store arms (period-8 pad rule).
 * Tried: 6 null-test spellings x 8 pads, by-value return prototype, wrapper inline, copy of the view,
 * validated type() stub, function-level target/offset locals. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Q5f2kVxVarRef { u8 k0; u8 kind; u16 idx; };
struct Q5f2kVxVarBlk { int bools; char pad04[8]; int ids; char pad10[0x14]; int ints; char pad28[0x14]; int floats; char pad40[8]; int words; };
struct Q5f2kVxVarOwner { char pad[0x20]; Q5f2kVxVarBlk *vars; };
struct Q5f2kVxNode {
    char pad[0x1c];
    Q5f2kVxVarOwner *owner;
    u8 *bvar(const Q5f2kVxVarRef *r) { int *sec = &owner->vars->bools; return (u8 *)((char *)sec + *sec) + r->idx; }
    int *idvar(const Q5f2kVxVarRef *r) { int *sec = &owner->vars->ids; return (int *)((char *)sec + *sec) + r->idx; }
    int *ivar(const Q5f2kVxVarRef *r) { int *sec = &owner->vars->ints; return (int *)((char *)sec + *sec) + r->idx; }
    float *fvar(const Q5f2kVxVarRef *r) { int *sec = &owner->vars->floats; return (float *)((char *)sec + *sec) + r->idx; }
    u32 *wvar(const Q5f2kVxVarRef *r) { int *sec = &owner->vars->words; return (u32 *)((char *)sec + *sec) + r->idx; }
};
struct Q5f2kVxHandle12 { u32 a, b, c; };
struct Q5f2kVxRef;
struct Q5f2kVxTarget {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void *data(Q5f2kVxRef *r, u32 offset, u32 size);
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual int type(Q5f2kVxRef *r);
};
struct Q5f2kVxRef {
    Q5f2kVxTarget *target; u32 offset; u32 extra;
    bool invalid() const { return target == 0 || offset == 0xfffff; }
    int type() { return target->type(this); }
    void *data(u32 size) { return target->data(this, offset, size); }
};
static inline u8 q5f2k_vx_null(Q5f2kVxRef h) { u8 r = 0; if (h.target == 0 || h.offset == 0xfffff) r = 1; return r; }
extern "C" {
u32 *ts4_set_u32_off0_887F7B18(u32 *out, u8 kind);
Q5f2kVxRef *ts4_handle_forward_88150770(Q5f2kVxRef *out, void *handle, u32 *type_hash);

void ts4_anlz_var_store_from_view_887F96D0(Q5f2kVxNode *self, Q5f2kVxVarRef *ref, Q5f2kVxHandle12 h, u32 *key)
{
    u32 type;
    Q5f2kVxRef r;
     int pad0 = 0; int pad1 = 0; int pad2 = 0;
    u32 k = *ts4_set_u32_off0_887F7B18(&type, ref->kind);
    ts4_handle_forward_88150770(&r, &h, key);
    if (q5f2k_vx_null(r))
        return;
    switch (k) {
    case 0x6304551Fu:
        if (r.type() == 8) { const u32 *p = (const u32 *)r.data(4); *self->wvar(ref) = *p; }
        break;
    case 0x4538B1F4u:
        if (r.type() == 1) { const u8 *p = (const u8 *)r.data(1); *self->bvar(ref) = *p; }
        break;
    case 0x95B29297u:
        if (r.type() == 2) { const int *p = (const int *)r.data(4); *self->ivar(ref) = *p; }
        break;
    case 0xE5791C94u:
        if (r.type() == 9) { const int *p = (const int *)r.data(4); *self->idvar(ref) = *p; }
        break;
    case 0xCD0B222Fu:
        if (r.type() == 3) { const float *p = (const float *)r.data(4); *self->fvar(ref) = *p; }
        break;
    }
}
}
