/* nmo 2026-12-02: explicit byte-offset counter (`off += 4`, `*(Node**)((char*)first + off)`, both add orders, increment in for or at the end) keeps `lwzx r11,r11,r31` and moves the `li r31,0` init above the size test (6 off). */
/* nearmiss: 1 off; lwzx operand order of the strength-reduced child index (target `lwzx r11,r31,r11`, index first;
   every source form gives `lwzx r11,r11,r31`). Blocker: the open lwzx-order class (matching-tips: agZ/agAB/agAH
   rules all tried). Tried C and C++ member forms, first[i] / *(first+i) / i[first] / byte-offset forms in both
   orders, inline size()/operator[]/vat(), loop-local base pointer and Vec* local, signed/unsigned index, declaration
   orders, while/for/early-return loops, tools/operand_order_pad.py pads 0-9, perm_auto (374 candidates). The
   chain-test variant gives index-first but adds a clrrwi copy (6 off). Odds improve once the class's other
   members (ctor 0x887FC678, vtable lbl_880E3E3C, sister vtable lbl_880E3E74) are matched and the real class
   layout/accessors are known.
   0x887F8EE8: slot 9 (+0x24) of vtables lbl_880E3E3C / lbl_880E3E74: recursive find of the node whose id (+0x10)
   equals *key, depth-first over the child vector at +0x2c. Decorated: ?find@Node@@UAAPAU1@PAUKey@@@Z. */
struct Node;
struct NodeVec {
    Node **first; Node **last; Node **cap;
    unsigned size() const { return last - first; }
    Node *&operator[](unsigned i) { return first[i]; }
};
struct Key { unsigned v; };
struct Node {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual Node *find(Key *id);
    char pad_0004[0xc];
    Key id;               /* +0x10 */
    char pad_0014[0x18];
    NodeVec children;     /* +0x2c */
};
Node *Node::find(Key *key)
{
    { Key k = id; if (key->v == k.v) return this; }
    Node *r = 0;
    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        Node *c = children[i];
        if (c) { r = c->find(key); if (r) break; }
    }
    return r;
}
