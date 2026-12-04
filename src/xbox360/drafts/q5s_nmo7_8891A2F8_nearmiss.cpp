/* nmo7 2026-12-02: nearmiss 5 off (LTCG /Oc; plain route 5-12 off); blocker: scheduling of the prologue only -
 * target: lis vt; lis shell; lis instance; addi vt; addi shell; li 0; stw vt  - ours: lis vt; lis shell;
 * addi vt; lis instance; addi shell; stw vt; li 0 (instance store lands in another register).
 * Everything after the prologue matches, including the re-materialized shell vtable before the +0x4C store.
 * New lever (ICF alias): the target loads the 880D6B70 shell vtable twice (once before the frees, again after),
 * which MSVC only does when the two shells name DIFFERENT symbols. Two shell classes whose identical vtables
 * were folded to one address model this: here ts4_vtbl_Ts4TrackerShell880D6B70 (at +0xA4) and lbl_880D6B70
 * (at +0x4C). With one symbol (or a real virtual Ts4TrackerShell class) the address is kept in r29 across the
 * calls (33 off). Not yet confirmed that a final MATCH accepts the alias relocation.
 * Tried: instance before/after the vtable store, plain or volatile vtable store, static or extern instance,
 * the first shell in a mid base class (with or without an empty dtor), /Oc on/off, no context, plain route.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_service_dtor_8891A2F8=0x8891A2F8 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
/* Service destructor: vtable lbl_880D6D28, clear instance lbl_88D458F4, then members in reverse order:
 * tracker shell +0xA4, two owned buffers in the +0x74 sub-object (+0x88, +0x7C), tracker shell +0x4C, base 88617D28. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];
extern char lbl_880D6B70[];
extern char lbl_880D6D28[];
}
extern "C" void *lbl_88D458F4;
template <char *VT>
struct Q5sNmo7VtShell {
    void *vt;
    __forceinline ~Q5sNmo7VtShell() { *(void *volatile *)&vt = VT; }
};
struct Q5sNmo7SvBase {
    __forceinline ~Q5sNmo7SvBase() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo7OwnBuf {
    void *first, *last, *cap;
    __forceinline ~Q5sNmo7OwnBuf() { if (first) ts4_destroy_owned_object(first); }
};
struct Q5sNmo7Pair74 {
    void *a, *b;
    Q5sNmo7OwnBuf v8;
    Q5sNmo7OwnBuf v14;
};
struct Q5sNmo7Mid : Q5sNmo7SvBase {
    void *vt;
    char pad4[0x48];
    Q5sNmo7VtShell<lbl_880D6B70> m4c;
    char pad50[0x24];
};
struct Q5sNmo7Sv8891A2F8 : Q5sNmo7Mid {
    Q5sNmo7Pair74 m74;
    char pad94[0x10];
    Q5sNmo7VtShell<ts4_vtbl_Ts4TrackerShell880D6B70> ma4;
    __forceinline ~Q5sNmo7Sv8891A2F8()
    {
        *(void *volatile *)&vt = lbl_880D6D28;
        lbl_88D458F4 = 0;
    }
};
extern "C" void ts4_service_dtor_8891A2F8(Q5sNmo7Sv8891A2F8 *self)
{
    self->Q5sNmo7Sv8891A2F8::~Q5sNmo7Sv8891A2F8();
}
