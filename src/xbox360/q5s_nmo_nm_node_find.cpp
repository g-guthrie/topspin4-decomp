/*
 * q5s nmo: recursive node find (Swing_DLL.xex 0x887F8EE8), slot 9 (+0x24) of vtables lbl_880E3E3C / lbl_880E3E74.
 * Returns this when the node id (+0x10) equals *key, otherwise searches the child vector at +0x2c depth first.
 * Match note: the child array base is read into an address-taken local each iteration, which makes it the
 * second lwzx operand (`lwzx r11, i*4, first`); reading children.first directly gives base first (1 off).
 */
struct Q5sNmoFind_Node;
struct Q5sNmoFind_Vec {
    Q5sNmoFind_Node **first; Q5sNmoFind_Node **last; Q5sNmoFind_Node **cap;
    unsigned size() const { return last - first; }
};
struct Q5sNmoFind_Key { unsigned v; };
struct Q5sNmoFind_Node {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual Q5sNmoFind_Node *find(Q5sNmoFind_Key *id);
    char pad_0004[0xc];
    Q5sNmoFind_Key id;        /* +0x10 */
    char pad_0014[0x18];
    Q5sNmoFind_Vec children;  /* +0x2c */
};

Q5sNmoFind_Node *Q5sNmoFind_Node::find(Q5sNmoFind_Key *key)
{
    { Q5sNmoFind_Key k = id; if (key->v == k.v) return this; }
    Q5sNmoFind_Node *r = 0;
    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        Q5sNmoFind_Node **f;
        Q5sNmoFind_Node ***pf = &f;
        *pf = children.first;
        Q5sNmoFind_Node *c = f[i];
        if (c) { r = c->find(key); if (r) break; }
    }
    return r;
}
