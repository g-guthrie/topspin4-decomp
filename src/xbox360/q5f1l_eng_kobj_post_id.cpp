/* Q5 F1l: Swing_DLL.xex 0x882738F8: fill a {size 0xC, type hash, owner value} descriptor (value from virtual slot
 * 0x4C) and forward it to the keyed-entry dispatcher 0x88657C70 with a zero key. Same family as
 * q5s_cont_desc_emit.cpp: the key argument is a one-member struct by value (same register as a plain u32), which
 * gives the split lis/ori register for the hash. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1lKeyTag {
    u32 v;
};
static inline Q5f1lKeyTag q5f1l_key_tag(u32 v)
{
    Q5f1lKeyTag t;
    t.v = v;
    return t;
}
struct Q5f1lKeyDesc {
    u32 size;
    u32 hash;
    u32 value;
};
struct Q5f1lKeySource {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual u32 value();                         /* +0x4C */
};
extern "C" u8 ts4_keyed_entry_dispatch_88657C70(Q5f1lKeySource *o, Q5f1lKeyDesc *a, Q5f1lKeyTag id);
extern "C" void ts4_kobj_post_id_882738F8(Q5f1lKeySource *self, Q5f1lKeyDesc *d)
{
    d->size = 0xC;
    d->value = self->value();
    d->hash = 0x487850EAu;
    ts4_keyed_entry_dispatch_88657C70(self, d, q5f1l_key_tag(0));
}
