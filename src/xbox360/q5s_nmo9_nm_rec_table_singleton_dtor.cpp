/* Swing_DLL.xex 0x887A0388 (0x10c): destructor of the singleton service lbl_88D45A60 (vtable 0x880EF9A8).
 * Body: destroy the owned object +0x324 (vslot 0, flags 1), clear the instance pointer, release the
 * refcounted handle +0x32c (881876D0) and clear it. Members, back to front: +0x308 (free if set), +0x2f4 and
 * +0x2e8 (free), +0x224 (free if set), shell +0x204 (vtable 0x880D19F0), a vector of 0x10-byte records at
 * +0x1ec (free each +4, then the block), a table at +0xb8 (88198068), a vector at +0xac (88219840 over
 * [first,last), then the block), +0x94 (free); then the base dtor 88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc): first try, the fam3 model (members as C++ subobjects, volatile shell
 * vtable store, (first, last) range helper for the record vector). */
#ifdef _MSC_VER
#define Q5S_RU_INL __forceinline
#else
#define Q5S_RU_INL inline
#endif
extern "C" {
extern const char lbl_880EF9A8[];
extern const char lbl_880D19F0[];
extern void *lbl_88D45A60;
void ts4_destroy_owned_object(void *p);
void ts4_loop_call_seq_u32_off4_88219840(void *first, void *last);
void ts4_cw5_obj_dtor_88198068(void *self);
long ts4_if_atomic_interlocked_dec_881876D0(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *o);
}
struct Q5sNmo9RuOwned;
struct Q5sNmo9RuOwnedVt { void (*destroy)(Q5sNmo9RuOwned *self, int flags); };
struct Q5sNmo9RuOwned { Q5sNmo9RuOwnedVt *vt; };
struct Q5sNmo9RuBuf { void *p; Q5S_RU_INL ~Q5sNmo9RuBuf() { if (p) ts4_destroy_owned_object(p); } };
struct Q5sNmo9RuStr { void *p; Q5S_RU_INL ~Q5sNmo9RuStr() { ts4_destroy_owned_object(p); } };
struct Q5sNmo9RuRecVec {
    void *first; void *last; void *end;
    Q5S_RU_INL ~Q5sNmo9RuRecVec() { ts4_loop_call_seq_u32_off4_88219840(first, last); if (first) ts4_destroy_owned_object(first); }
};
struct Q5sNmo9RuTable { char b[0x134]; Q5S_RU_INL ~Q5sNmo9RuTable() { ts4_cw5_obj_dtor_88198068(this); } };
struct Q5sNmo9RuElem { unsigned int a; void *p; unsigned int c, d; };
static Q5S_RU_INL void q5s_ru_destroy(Q5sNmo9RuElem *first, Q5sNmo9RuElem *last)
{
    for (; first != last; ++first)
        ts4_destroy_owned_object(first->p);
}
struct Q5sNmo9RuElemVec {
    Q5sNmo9RuElem *first; Q5sNmo9RuElem *last; Q5sNmo9RuElem *end;
    Q5S_RU_INL ~Q5sNmo9RuElemVec() { q5s_ru_destroy(first, last); if (first) ts4_destroy_owned_object(first); }
};
struct Q5sNmo9RuShell { const void *vt; Q5S_RU_INL ~Q5sNmo9RuShell() { *(const void *volatile *)&vt = lbl_880D19F0; } };
struct Q5sNmo9RuRoot { Q5S_RU_INL ~Q5sNmo9RuRoot() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); } };
struct Q5sNmo9RuObj : Q5sNmo9RuRoot {
    const void *vt;
    char pad4[0x90];
    Q5sNmo9RuStr s94;
    char pad98[0x14];
    Q5sNmo9RuRecVec vac;
    Q5sNmo9RuTable tb8;
    Q5sNmo9RuElemVec v1ec;
    char pad1f8[0xc];
    Q5sNmo9RuShell s204;
    char pad208[0x1c];
    Q5sNmo9RuBuf b224;
    char pad228[0xc0];
    Q5sNmo9RuStr s2e8;
    char pad2ec[0x8];
    Q5sNmo9RuStr s2f4;
    char pad2f8[0x10];
    Q5sNmo9RuBuf b308;
    char pad30c[0x18];
    Q5sNmo9RuOwned *p324;
    char pad328[4];
    void *p32c;
    ~Q5sNmo9RuObj();
};
Q5sNmo9RuObj::~Q5sNmo9RuObj()
{
    vt = lbl_880EF9A8;
    if (p324)
        p324->vt->destroy(p324, 1);
    lbl_88D45A60 = 0;
    if (p32c) {
        ts4_if_atomic_interlocked_dec_881876D0(p32c);
        p32c = 0;
    }
}
