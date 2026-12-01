/* nearmiss: 2 off; LTCG /Oc + pool primer: target stores node->name (+0x18) before node->state (+0x8); every statement order, local, setter and perm_auto (103 candidates) gives state first. Odds improve with the real node class (shared type) whose setter may be a matched callee inlined from context. */
struct TS4GlueNode887EAFF8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void activate(); /* slot 5, +0x14 */
    unsigned int f4;
    unsigned int state;   /* +0x8 */
    unsigned char active; /* +0xC */
    unsigned char padd[0xB];
    unsigned int name;    /* +0x18 */
};
struct TS4GlueOwner887EAFF8 {
    unsigned char pad0[0x44];
    TS4GlueNode887EAFF8 *current; /* +0x44 */
};

/* Activate the node if needed; when it is not the current one, mark it with state 4 and name 0xCA5BCC90. */
extern "C" bool ts4_glue_node_enter_887EAFF8(TS4GlueOwner887EAFF8 *self, TS4GlueNode887EAFF8 *node)
{
    bool other = node != self->current;
    if (!node->active)
        node->activate();
    if (other) {
        node->state = 4;
        node->name = 0xCA5BCC90;
    }
    return other;
}
