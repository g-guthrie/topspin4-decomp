/* Swing_DLL.xex 0x88609290: looks a key up through vtable slot 10 (+0x28),
 * which returns a one-word handle by value (hidden out pointer at 0x50(r1));
 * if the handle is live, releases it through its owner's slot 22 (+0x58).
 * Returns whether the lookup found anything. */
typedef unsigned int u32;

struct Ts4LookupOwner;
struct Ts4LookupNode { u32 f0; Ts4LookupOwner *owner; };
struct Ts4LookupRef {
    Ts4LookupNode *p;
    Ts4LookupRef() : p(0) {}
};
struct Ts4LookupOwner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void Release(Ts4LookupRef *r);              /* slot 22 (+0x58) */
};
struct Ts4LookupSource {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual Ts4LookupRef Lookup(u32 key, u32 kind, u32 flags); /* slot 10 (+0x28) */
    bool Has(u32 key);
};

bool Ts4LookupSource::Has(u32 key)
{
    Ts4LookupRef r = Lookup(key, 0x21, 0);
    bool ok = r.p != 0;
    if (ok)
        r.p->owner->Release(&r);
    return ok;
}
