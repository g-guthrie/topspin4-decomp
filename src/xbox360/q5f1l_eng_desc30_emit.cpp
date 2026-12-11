/* Q5 F1l: Swing_DLL.xex 0x8826CF98 (0x78): fill a {size 0x30, type hash, owner value} descriptor and pass it to
 * the object's own virtual slot 0x48 with a zero tag. Same family as q5s_cont_desc_emit.cpp: the tag argument is a
 * one-member struct by value, which gives the split lis/ori register for the hash. */
struct Q5f1lDesc30Tag {
    unsigned int v;
};
static inline Q5f1lDesc30Tag q5f1l_desc30_tag(unsigned int v)
{
    Q5f1lDesc30Tag t;
    t.v = v;
    return t;
}
struct Q5f1lDesc30 {
    unsigned int size;
    unsigned int hash;
    unsigned int value;
};
struct Q5f1lDesc30Source {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void emit(Q5f1lDesc30 *d, Q5f1lDesc30Tag tag); /* +0x48 */
    virtual unsigned int value();                         /* +0x4C */
};
extern "C" void ts4_desc_emit_8826CF98(Q5f1lDesc30Source *self, Q5f1lDesc30 *d)
{
    d->size = 0x30;
    d->value = self->value();
    d->hash = 0xE9B0BEB0u;
    self->emit(d, q5f1l_desc30_tag(0));
}
