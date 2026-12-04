/* PARKED: verified MATCH in fn_check_ltcg but integration fails (icf rename / tooling); spec in work/specs/parked/. Not built. */
/* Swing_DLL.xex 0x889A3C20 (0xcc): destructor of an object with two tracker shells (vtable 0x880D6B70)
 * and two owned-object refs (vtable 0x880D75FC).
 * Order: own vtable 0x880D2484 and clear +0x3c; refs +0x178 and +0x164 (vt store, free if set); body +0x120
 * (8890F1E8); shell +0x118 vt; body +0xd4; shell +0xcc vt; free +0x20 if set; intrusive list +0x1c
 * (clear, free head); then the base dtor 88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc), the fam3 model with members as C++ subobjects. Three things are needed:
 *  - each shell is an 8-byte vt-only class; its 0x44-byte body is a separate member after it (a body inside
 *    the shell computes &shell then +8);
 *  - each ref frees through a one-field holder member, which keeps the target's dead `addi r11,&ref`;
 *  - the two refs are distinct classes whose identical vtables the linker folded (lbl_880D75FC_icf_b,
 *    kind icf). With one symbol cl keeps 0x880D75FC in r30 and materializes 0x880D6B70 twice (26 off).
 * An earlier, not byte-identical C draft of this function sits under #if 0 in cx43_o.c. */
#ifdef _MSC_VER
#define Q5S_TC_INL __forceinline
#else
#define Q5S_TC_INL inline
#endif
typedef unsigned char u8;
extern "C" {
extern const char lbl_880D2484[];
extern const char lbl_880D75FC[];
extern const char lbl_880D75FC_icf_b[];
extern const char ts4_vtbl_Ts4TrackerShell880D6B70[];
void ts4_destroy_owned_object(void *p);
void ts4_clear_intrusive_list(void *l);
void ts4_obj44_dtor_8890F1E8(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *o);
}
struct Q5sNmo9TcBuf { void *p; Q5S_TC_INL ~Q5sNmo9TcBuf() { if (p) ts4_destroy_owned_object(p); } };
struct Q5sNmo9TcRef { const void *vt; Q5sNmo9TcBuf h; Q5S_TC_INL ~Q5sNmo9TcRef() { vt = lbl_880D75FC; } };
struct Q5sNmo9TcRefB { const void *vt; Q5sNmo9TcBuf h; Q5S_TC_INL ~Q5sNmo9TcRefB() { vt = lbl_880D75FC_icf_b; } };
struct Q5sNmo9TcBody { char b[0x44]; Q5S_TC_INL ~Q5sNmo9TcBody() { ts4_obj44_dtor_8890F1E8(this); } };
struct Q5sNmo9TcShell { const void *vt; char pad4[4]; Q5S_TC_INL ~Q5sNmo9TcShell() { vt = ts4_vtbl_Ts4TrackerShell880D6B70; } };
struct Q5sNmo9TcList { void *head; Q5S_TC_INL ~Q5sNmo9TcList() { ts4_clear_intrusive_list(this); ts4_destroy_owned_object(head); } };
struct Q5sNmo9TcRoot { Q5S_TC_INL ~Q5sNmo9TcRoot() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); } };
struct Q5sNmo9TcObj : Q5sNmo9TcRoot {
    const void *vt;
    char pad4[0x18];
    Q5sNmo9TcList l1c;
    Q5sNmo9TcBuf b20;
    char pad24[0x18];
    u8 b3c;
    char pad3d[0x8f];
    Q5sNmo9TcShell scc;
    Q5sNmo9TcBody bd4;
    Q5sNmo9TcShell s118;
    Q5sNmo9TcBody b120;
    Q5sNmo9TcRefB r164;
    char pad16c[0xc];
    Q5sNmo9TcRef r178;
    ~Q5sNmo9TcObj();
};
Q5sNmo9TcObj::~Q5sNmo9TcObj()
{
    vt = lbl_880D2484;
    b3c = 0;
}
