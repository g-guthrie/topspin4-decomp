/* Swing_DLL.xex 0x887FEA98: store a data value into a script variable. The variable reference {k0, kind, idx}
 * selects the type hash (ts4_set_u32_off0_887F7B18) and the self-relative section of the owner's variable block
 * (same record as q5s_anlz_r11_sub_node.cpp): 0x6304551F words (+0x48), 0x4538B1F4 bools (+0x00), 0x95B29297
 * ints (+0x24), 0xE5791C94 ids (+0x0C), 0xCD0B222F floats (+0x3C). The value comes from the 12-byte handle
 * (by value) through the typed getters 0x8817F5E0 / 0x88165000(.., 0), which return a pointer to it.
 * Codegen notes (LTCG, /Oc): the getter result is bound to a pointer local and read after the call (with the
 * call inside the assignment the destination address is computed before the `bl`); four unused locals give
 * the id arm the target's `add idx*4, *sec` (0 pads: 8 off in that arm only; the period-8 pad rule). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Q5f2dVsVarRef { u8 k0; u8 kind; u16 idx; };
struct Q5f2dVsVarBlk { int bools; char pad04[8]; int ids; char pad10[0x14]; int ints; char pad28[0x14]; int floats; char pad40[8]; int words; };
struct Q5f2dVsVarOwner { char pad[0x20]; Q5f2dVsVarBlk *vars; };
struct Q5f2dVsNode {
    char pad[0x1c];
    Q5f2dVsVarOwner *owner;
    u8 *bvar(const Q5f2dVsVarRef *r) { int *sec = &owner->vars->bools; return (u8 *)((char *)sec + *sec) + r->idx; }
    int *idvar(const Q5f2dVsVarRef *r) { int *sec = &owner->vars->ids; return (int *)((char *)sec + *sec) + r->idx; }
    int *ivar(const Q5f2dVsVarRef *r) { int *sec = &owner->vars->ints; return (int *)((char *)sec + *sec) + r->idx; }
    float *fvar(const Q5f2dVsVarRef *r) { int *sec = &owner->vars->floats; return (float *)((char *)sec + *sec) + r->idx; }
    u32 *wvar(const Q5f2dVsVarRef *r) { int *sec = &owner->vars->words; return (u32 *)((char *)sec + *sec) + r->idx; }
};
struct Q5f2dVsHandle12 { u32 a, b, c; };
extern "C" {
u32 *ts4_set_u32_off0_887F7B18(u32 *out, u8 kind);
void *ts4_if_call_seq_fn_8892EE88_8817F5E0(void *obj, Q5f2dVsHandle12 h);
void *ts4_if_call_seq_fn_8892EE88_88165000(void *obj, Q5f2dVsHandle12 h, u32 z);

void ts4_anlz_var_store_from_handle_887FEA98(Q5f2dVsNode *self, Q5f2dVsVarRef *ref, Q5f2dVsHandle12 h, void *obj)
{
    u32 type;
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0; /* unused: four locals fix the add order of the id arm */
    (void)pad0; (void)pad1; (void)pad2; (void)pad3;
    switch (*ts4_set_u32_off0_887F7B18(&type, ref->kind)) {
    case 0x6304551Fu:
        { const u32 *p = (const u32 *)ts4_if_call_seq_fn_8892EE88_8817F5E0(obj, h); *self->wvar(ref) = *p; }
        break;
    case 0x4538B1F4u:
        { const u8 *p = (const u8 *)ts4_if_call_seq_fn_8892EE88_8817F5E0(obj, h); *self->bvar(ref) = *p; }
        break;
    case 0x95B29297u:
        { const int *p = (const int *)ts4_if_call_seq_fn_8892EE88_88165000(obj, h, 0); *self->ivar(ref) = *p; }
        break;
    case 0xE5791C94u:
        { const int *p = (const int *)ts4_if_call_seq_fn_8892EE88_88165000(obj, h, 0); *self->idvar(ref) = *p; }
        break;
    case 0xCD0B222Fu:
        { const float *p = (const float *)ts4_if_call_seq_fn_8892EE88_8817F5E0(obj, h); *self->fvar(ref) = *p; }
        break;
    }
}
}
