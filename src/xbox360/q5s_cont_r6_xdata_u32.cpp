/* q5s_cont r6: XData scalar read through the node's virtual interface (LTCG route, /Oc).
 * Slot layout follows q5s_cont_r6_xdata_hash.cpp (get_string at +0x50); this file uses +0x24/+0x30/+0x38. */
typedef unsigned int u32;
struct Ts4XdataRef;
struct Ts4XdataTyped { u32 value; const void *type; };
struct Ts4XdataNode {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual const void *get_ptr(Ts4XdataRef *r, u32 off, u32 size);                          /* +0x24 */
    virtual void s10(); virtual void s11();
    virtual bool is_kind(u32 off, int kind);                                                 /* +0x30 */
    virtual void s13();
    virtual void read_typed(Ts4XdataRef *r, u32 off, void *out, u32 size, const void **type); /* +0x38 */
};
struct Ts4XdataRef { Ts4XdataNode *node; u32 offset; u32 extra; };
extern "C" const char lbl_880D4B14[]; /* type descriptor passed with the converting read */
struct Ts4XKey {
    u32 v;
    Ts4XKey(u32 x) : v(x) {}
};

/* 0x88169350: 32-bit value of a handle: when the node does not hold kind 9 at the offset, a converting
 * read (default 0, type lbl_880D4B14, 4 bytes) through slot +0x38; otherwise the word at the pointer slot
 * +0x24 returns. Returned through sret (C callers pass the output word first). */
extern "C" Ts4XKey ts4_xdata_get_u32_88169350(Ts4XdataRef *r)
{
    if (!r->node->is_kind(r->offset, 9)) {
        Ts4XdataTyped t;
        t.value = 0;
        t.type = lbl_880D4B14;
        r->node->read_typed(r, r->offset, &t, 4, &t.type);
        return Ts4XKey(t.value);
    }
    return Ts4XKey(*(const u32 *)r->node->get_ptr(r, r->offset, 4));
}
