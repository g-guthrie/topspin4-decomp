/* 0x888B0370: reads three optional child values (type 4) of an xdata section into +0xa0/+0xa4/+0xa8 and keeps the
 * section's index in +0xac. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2eXHandle;
struct Q5f2eXNode {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual u32 value(Q5f2eXHandle *h, u32 idx, u32 type);
};
struct Q5f2eXHandle {
    Q5f2eXNode *node; u32 idx; u32 aux;
    Q5f2eXHandle() {}
    u8 invalid() const { return node == 0 || idx == 0xfffff; }
};
struct Q5f2eXOwner { char pad0[0xa0]; u32 a0, a4, a8, section; };
extern "C" {
Q5f2eXHandle ts4_handle_forward_88610A48(const Q5f2eXHandle &h, const u32 &key);
Q5f2eXHandle ts4_handle_forward_88150770(const Q5f2eXHandle &h, const u32 &key);
}
extern "C" void ts4_xowner_load_section_888B0370(Q5f2eXOwner *o, Q5f2eXHandle h)
{
    u32 k0 = 0xd610cad2;
    Q5f2eXHandle root = ts4_handle_forward_88610A48(h, k0);
    if (!root.invalid()) {
        u32 k1 = 0xb7b2364b;
        Q5f2eXHandle c = ts4_handle_forward_88150770(root, k1);
        if (!c.invalid())
            o->a0 = c.node->value(&c, c.idx, 4);
        u32 k2 = 0xc0b506dd;
        c = ts4_handle_forward_88150770(root, k2);
        if (!c.invalid())
            o->a4 = c.node->value(&c, c.idx, 4);
        u32 k3 = 0x59bc5767;
        c = ts4_handle_forward_88150770(root, k3);
        if (!c.invalid())
            o->a8 = c.node->value(&c, c.idx, 4);
    }
    o->section = root.idx;
}
