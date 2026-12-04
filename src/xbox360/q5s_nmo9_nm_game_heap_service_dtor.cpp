/* Swing_DLL.xex 0x88618AB8 (0xB0): destructor of the game-heap service (vtable lbl_880F78AC, instance pointer
 * lbl_88D45B38, which the heap-buffer destructors elsewhere use as the game heap).
 * Body: reinstall the vtable, clear the instance pointer, then on the heap implementation at +0x24 call vt[0x4C/4]
 * and vt[0x14/4] and delete it (vt[0] with flag 1) when set. Member at +0x120: an owned object deleted the same way.
 * Then the base destructor 0x88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc, fam3_service_dtor.cpp shape): the +0x120 object as a member subobject with an
 * inline destructor, the +0x24 object as a plain pointer handled in the body. The same sequence as a C function
 * (with or without a volatile vtable store or a hoisted impl local) is 4 off: `li r11,0` and the instance store
 * are scheduled after the vtable addi and the first vcall load. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
extern char lbl_880F78AC[];
extern void *lbl_88D45B38;
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
}
struct Q5sNmo9HpObj {
    virtual void destroy(unsigned int flags);
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void shutdown();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual void flush();
};
struct Q5sNmo9HpOwned {
    Q5sNmo9HpObj *p;
    __forceinline ~Q5sNmo9HpOwned() { if (p) p->destroy(1); }
};
struct Q5sNmo9HpBase {
    __forceinline ~Q5sNmo9HpBase() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo9HpSvc : Q5sNmo9HpBase {
    void *vt;
    char pad4[0x20];
    struct { Q5sNmo9HpObj *p; } impl;
    char pad28[0x120 - 0x28];
    Q5sNmo9HpOwned aux;
    __forceinline ~Q5sNmo9HpSvc()
    {
        *(void *volatile *)&vt = lbl_880F78AC;
        lbl_88D45B38 = 0;
        impl.p->flush();
        impl.p->shutdown();
        if (impl.p) impl.p->destroy(1);
    }
};
extern "C" void ts4_game_heap_service_dtor_88618AB8(Q5sNmo9HpSvc *self)
{
    self->Q5sNmo9HpSvc::~Q5sNmo9HpSvc();
}
