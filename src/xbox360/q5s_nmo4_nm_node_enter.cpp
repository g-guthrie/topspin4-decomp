/* Swing_DLL.xex 0x887EAFF8: enter a glue node.
 * Activates the node through its virtual slot 5 (+0x14) when its active byte (+0xC) is clear. When the node is not
 * the owner's current node (+0x44), marks it with name 0xCA5BCC90 (+0x18) and state 4 (+0x8). Returns whether the
 * node differs from the current one.
 * LTCG route, /Oc. The name is written with memcpy before the state store (lever D); plain stores in either order
 * put the state store first (2 off). */
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

struct Q5sNodeEnter_Node {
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

struct Q5sNodeEnter_Owner {
    unsigned char pad0[0x44];
    Q5sNodeEnter_Node *current; /* +0x44 */
};

/* 0x887EAFF8 */
extern "C" bool ts4_glue_node_enter_887EAFF8(Q5sNodeEnter_Owner *self, Q5sNodeEnter_Node *node)
{
    bool other = node != self->current;
    if (!node->active)
        node->activate();
    if (other) {
        unsigned int name = 0xCA5BCC90;
        memcpy(&node->name, &name, 4);
        node->state = 4;
    }
    return other;
}
