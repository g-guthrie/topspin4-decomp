/* Renderer: classify a by-value 12-byte data handle by the value type its node reports.
 * Plain route, /Oc. C++: the node call is a real virtual call (slot loaded before the offset argument). */
#include "include/ts4/render.h"

/* Node object behind Ts4RendHandle.node. Only declared: no constructor here, so no vtable is emitted. */
struct Ts4RendHandleNode {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void slot_2c();
    virtual void slot_30();
    virtual void slot_34();
    virtual void slot_38();
    virtual void slot_3c();
    virtual void slot_40();
    virtual int value_type(Ts4RendHandle *handle, unsigned int offset);    /* +0x44 V 88778DC8 */
};

/* 0x88778DC8: value type 1 -> 1; types 2, 3, 8, 9 -> 4; anything else -> 0. */
int ts4_rend_handle_value_width_88778DC8(Ts4RendHandle handle)
{
    Ts4RendHandleNode *node = (Ts4RendHandleNode *)(unsigned long)(unsigned int)handle.node;
    switch (node->value_type(&handle, handle.offset)) {
    case 1:
        return 1;
    case 2:
    case 3:
    case 8:
    case 9:
        return 4;
    default:
        return 0;
    }
}
