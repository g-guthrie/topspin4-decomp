/* q5s nmo7: destructor of an owner with two owned buffers that registers as the "current" object
 * (Swing_DLL.xex 0x8827DB68, LTCG /Oc).
 * Stores its own vtable, frees the buffers at +0x34 and +0x28, then runs the base destructor inline:
 * stores the base vtable lbl_880F7940, and if the manager's current object (lbl_88D45B1C->cur, +0x224)
 * is this object, restores the previous one (+0x220) before calling the base teardown 0x88617D28.
 * Match notes: each buffer is a sub-object with an inline release() member, so the member loads stay
 * below the vtable store; the manager pointer goes through a named local. */
#include "include/ts4/ts4.h"

extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern "C" const char lbl_880F8338[];
extern "C" const char lbl_880F7940[];

struct Q5sNmo7CuObj;
struct Q5sNmo7CuMgr {
    char pad[0x220];
    Q5sNmo7CuObj *prev;   /* +0x220 */
    Q5sNmo7CuObj *cur;    /* +0x224 */
};
extern "C" Q5sNmo7CuMgr *lbl_88D45B1C;

struct Q5sNmo7CuBuf {
    void *first, *last, *cap;
    void release() { if (first) ts4_destroy_owned_object(first); }
};
struct Q5sNmo7CuObj {
    const void *vtbl;     /* +0x00 */
    char pad04[0x24];
    Q5sNmo7CuBuf b28;     /* +0x28 */
    Q5sNmo7CuBuf b34;     /* +0x34 */
};

extern "C" void ts4_current_owner_dtor_8827DB68(Q5sNmo7CuObj *self);

/* 0x8827DB68 */
void ts4_current_owner_dtor_8827DB68(Q5sNmo7CuObj *self)
{
    self->vtbl = lbl_880F8338;
    self->b34.release();
    self->b28.release();
    self->vtbl = lbl_880F7940;
    Q5sNmo7CuMgr *m = lbl_88D45B1C;
    if (self == m->cur)
        m->cur = m->prev;
    ts4_if_call_seq_lbl_880F7EE4_88617D28(self);
}
