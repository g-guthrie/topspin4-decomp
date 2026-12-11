/* Renderer: release of an object's node reference. Plain route, /Oc.
 * C++: both calls are real virtual calls. The classes are only declared (no constructor), so no vtable is emitted. */

struct Ts4RendNodeRef;

/* Owner of a referenced node / the object's fallback target: slot 13 (+0x34) and slot 22 (+0x58). */
struct Ts4RendRefOwner {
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
    virtual void stop();                        /* +0x34 V 88778AD0 */
    virtual void slot_38();
    virtual void slot_3c();
    virtual void slot_40();
    virtual void slot_44();
    virtual void slot_48();
    virtual void slot_4c();
    virtual void slot_50();
    virtual void slot_54();
    virtual void release(Ts4RendNodeRef *ref);  /* +0x58 V 88778AD0 */
};

struct Ts4RendRefNode {
    int f00;
    Ts4RendRefOwner *owner;     /* +0x04 V 88778AD0 */
};

struct Ts4RendNodeRef {
    Ts4RendRefNode *node;       /* +0x00 V 88778AD0: 0 = empty */
};

/* Object of 0x88778AD0. */
struct Ts4RendRefHolder {
    char pad_0000[0x10];
    Ts4RendRefOwner *target;    /* +0x10 V 88778AD0: stopped when there is no node reference */
    int f14;
    Ts4RendNodeRef ref;         /* +0x18 V 88778AD0 */
    char pad_001c[0x21c - 0x1c];
    int active_21c;             /* +0x21C V 88778AD0: cleared on every path */
};

/* 0x88778AD0: hand the node reference back to its owner and empty it; without one, stop the target. */
void ts4_rend_ref_holder_release_88778AD0(Ts4RendRefHolder *self)
{
    Ts4RendNodeRef *ref = &self->ref;
    if ((int)(unsigned long)self->ref.node != 0) {
        ref->node->owner->release(ref);
        self->active_21c = 0;
        ref->node = 0;
    } else {
        Ts4RendRefOwner *target = self->target;
        if ((int)(unsigned long)target != 0) target->stop();
    }
    self->active_21c = 0;
}
