/* nmo7 2026-12-02: nearmiss 2 off (LTCG /Oc); blocker: scheduling only - the target emits the outer vtable
 * `subi r7, r10, 0x59c4` (lbl_880EA63C) BEFORE `stw r9, 0x160(r3)`; ours emits the store first. All else matches
 * (shell stores 0x160/0x154/0x130, vtable, tracker shells 0x54..0x24, both instance clears, tail call 88617D28).
 * Model: 887C7FF8 is a class derived from the matched 887C7C58 service (fam3_service_dtor.cpp: vtable
 * lbl_880EA63C, instance lbl_88D45A48, tracker shells at 0x24..0x54, base 88617D28) that adds three
 * lbl_880D19F0 shells at 0x130/0x154/0x160 and clears lbl_88D45A4C in its own body.
 * Tried: a flat class (12 off: the vtable store goes first), static instance pointers (12 off), derived body
 * empty / dead own-vtable store / volatile own-vtable store (2, 2, 16 off), lbl_88D45A4C cleared in the base
 * before or after lbl_88D45A48, the base vtable store plain or volatile, the instance clear before the vtable
 * store, the three shells grouped into one or two sub-structs, plain (non-volatile) shell stores (10 off).
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_service_dtor_887C7FF8=0x887C7FF8 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern char lbl_880D19F0[];
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];
extern char lbl_880EA63C[];
extern void *lbl_88D45A48;
extern void *lbl_88D45A4C;
}
/* Member whose destructor only reinstalls its vtable. */
template <char *VT>
struct Q5sNmo7VtShell {
    void *vt;
    __forceinline ~Q5sNmo7VtShell() { *(void *volatile *)&vt = VT; }
};
struct Q5sNmo7SvBase {
    __forceinline ~Q5sNmo7SvBase() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
typedef Q5sNmo7VtShell<ts4_vtbl_Ts4TrackerShell880D6B70> Q5sNmo7Trk;
typedef Q5sNmo7VtShell<lbl_880D19F0> Q5sNmo7Sh;
/* The 887C7C58 service. */
struct Q5sNmo7Sv887C7C58 : Q5sNmo7SvBase {
    void *vt;
    char pad4[0x20];
    Q5sNmo7Trk m24; char pad28[0xC];
    Q5sNmo7Trk m34; char pad38[0xC];
    Q5sNmo7Trk m44; char pad48[0xC];
    Q5sNmo7Trk m54; char pad58[0x130 - 0x58];
    __forceinline ~Q5sNmo7Sv887C7C58()
    {
        *(void *volatile *)&vt = lbl_880EA63C;
        lbl_88D45A48 = 0;
    }
};
struct Q5sNmo7Sv887C7FF8 : Q5sNmo7Sv887C7C58 {
    Q5sNmo7Sh m130; char pad134[0x154 - 0x134];
    Q5sNmo7Sh m154; char pad158[0x160 - 0x158];
    Q5sNmo7Sh m160;
    __forceinline ~Q5sNmo7Sv887C7FF8() { lbl_88D45A4C = 0; }
};
/* 0x887C7FF8 */
extern "C" void ts4_service_dtor_887C7FF8(Q5sNmo7Sv887C7FF8 *self)
{
    self->Q5sNmo7Sv887C7FF8::~Q5sNmo7Sv887C7FF8();
}
