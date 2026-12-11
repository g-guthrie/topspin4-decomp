/* Swing_DLL.xex 0x88639130 (0xB0): destructor of a singleton service (instance pointer lbl_88D45B18, vtable
 * lbl_880F6440) derived from another singleton (instance lbl_88D45A28, vtable lbl_880E731C) whose base is 0x88617D28.
 * Body: reinstall the vtable and clear the instance pointer. Members, destroyed in reverse: a vtable shell at +0x84
 * (lbl_880D19F0), a vector of 0x18-byte strings at +0x78 (free each string's buffer, then the storage), and owned
 * buffers at +0x60 and +0x24. Then the base body and 0x88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc, C++ destructor in the fam3_service_dtor.cpp style): the members as real
 * subobjects give the target's schedule (the instance-pointer lis after the vtable addi). The same sequence as a C
 * function with inline helpers is 5 off (the instance-pointer lis is hoisted above the vtable addi); a plain loop
 * over the vector without a (first, last) range helper reloads `last` every pass (37 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
extern char lbl_880F6440[];
extern char lbl_880D19F0[];
extern char lbl_880E731C[];
extern void *lbl_88D45B18;
extern void *lbl_88D45A28;
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
}
struct Q5sNmo9SvOwned {
    void *p;
    __forceinline ~Q5sNmo9SvOwned() { if (p) ts4_destroy_owned_object(p); }
};
struct Q5sNmo9SvStr {
    void *p;
    char pad4[0x14];
    __forceinline ~Q5sNmo9SvStr() { ts4_destroy_owned_object(p); }
};
struct Q5sNmo9SvVec {
    Q5sNmo9SvStr *first, *last, *end;
    static __forceinline void destroy(Q5sNmo9SvStr *f, Q5sNmo9SvStr *l) { for (; f != l; ++f) f->~Q5sNmo9SvStr(); }
    __forceinline ~Q5sNmo9SvVec() { destroy(first, last); if (first) ts4_destroy_owned_object(first); }
};
struct Q5sNmo9SvShell {
    void *vt;
    __forceinline ~Q5sNmo9SvShell() { *(void *volatile *)&vt = lbl_880D19F0; }
};
struct Q5sNmo9SvRoot {
    __forceinline ~Q5sNmo9SvRoot() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo9SvBase : Q5sNmo9SvRoot {
    void *vt;
    __forceinline ~Q5sNmo9SvBase() { vt = lbl_880E731C; lbl_88D45A28 = 0; }
};
struct Q5sNmo9SvObj : Q5sNmo9SvBase {
    char pad4[0x20];
    Q5sNmo9SvOwned b24;
    char pad28[0x38];
    Q5sNmo9SvOwned b60;
    char pad64[0x14];
    Q5sNmo9SvVec v78;
    Q5sNmo9SvShell s84;
    ~Q5sNmo9SvObj();
};
Q5sNmo9SvObj::~Q5sNmo9SvObj()
{
    vt = lbl_880F6440;
    lbl_88D45B18 = 0;
}
