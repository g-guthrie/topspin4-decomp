/* nearmiss: 2 off; blocker: the outer vtable `subi r7,r10,0x59c4` (lbl_880EA63C) is scheduled before
 * `stw r9,0x160(r3)` in the target; ours emits the store first. Same blocker as q5s_nmo7_887C7FF8_nearmiss.cpp.
 * Swing_DLL.xex 0x882120C0 (0xA0): scalar deleting destructor of the 887C7FF8 class (derived from the 887C7C58 tracker
 * service): three lbl_880D19F0 shells at 0x160/0x154/0x130, vtable lbl_880EA63C, four tracker shells at 0x54..0x24,
 * clear lbl_88D45A4C and lbl_88D45A48, base 0x88617D28, then operator delete when bit 0 of flags is set.
 * nmo9 2026-12-02: built from the nmo7 887C7FF8 model plus the fam3 SERVICE_DELETING_DTOR wrapper; 2 off, the same
 * two instructions as 887C7FF8. Not retried with the variants nmo7 already listed for 887C7FF8.
 * check: fn_check_ltcg.py <this> ts4_tracker_service_deleting_dtor_882120C0=0x882120C0 --flags /Oc
 *        --context src/xbox360/pp1_pool_primer.c */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
void ts4_tsu_cleanup_end(void *object);
extern char lbl_880D19F0[];
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];
extern char lbl_880EA63C[];
extern void *lbl_88D45A48;
extern void *lbl_88D45A4C;
}
template <char *VT>
struct Q5sNmo9TkShell {
    void *vt;
    __forceinline ~Q5sNmo9TkShell() { *(void *volatile *)&vt = VT; }
};
struct Q5sNmo9TkBase {
    __forceinline ~Q5sNmo9TkBase() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
typedef Q5sNmo9TkShell<ts4_vtbl_Ts4TrackerShell880D6B70> Q5sNmo9TkTrk;
typedef Q5sNmo9TkShell<lbl_880D19F0> Q5sNmo9TkSh;
struct Q5sNmo9TkSvc : Q5sNmo9TkBase {
    void *vt;
    char pad4[0x20];
    Q5sNmo9TkTrk m24; char pad28[0xC];
    Q5sNmo9TkTrk m34; char pad38[0xC];
    Q5sNmo9TkTrk m44; char pad48[0xC];
    Q5sNmo9TkTrk m54; char pad58[0x130 - 0x58];
    __forceinline ~Q5sNmo9TkSvc()
    {
        *(void *volatile *)&vt = lbl_880EA63C;
        lbl_88D45A48 = 0;
    }
};
struct Q5sNmo9TkSvc2 : Q5sNmo9TkSvc {
    Q5sNmo9TkSh m130; char pad134[0x154 - 0x134];
    Q5sNmo9TkSh m154; char pad158[0x160 - 0x158];
    Q5sNmo9TkSh m160;
    __forceinline ~Q5sNmo9TkSvc2() { lbl_88D45A4C = 0; }
};
extern "C" Q5sNmo9TkSvc2 *ts4_tracker_service_deleting_dtor_882120C0(Q5sNmo9TkSvc2 *self, unsigned int flags)
{
    self->Q5sNmo9TkSvc2::~Q5sNmo9TkSvc2();
    if (flags & 1)
        ts4_tsu_cleanup_end(self);
    return self;
}
