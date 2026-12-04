/* World session destructor (0x888B8D98), written as a C++ destructor with member subobjects:
 * the body installs the vtable and clears the instance pointer, then the members are
 * destroyed in reverse order (+0xbc owned ref, +0x60 tracker shell vtable, +0x54 owned raw,
 * +0x40/+0x34/+0x28/+0x1c owned refs) and the base destructor runs.
 * The instance pointer is a file static, so its store does not alias the object
 * (same layout trick as fam3_service_dtor.cpp). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
void ts4_destroy_owned_object(void *object);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern char lbl_880DC64C[];
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];

}
static void *lbl_88D45964; /* session instance pointer */
struct Q5WOwnedRef {
    void *p;
    __forceinline ~Q5WOwnedRef() { if (p) ts4_destroy_owned_object(p); }
};
struct Q5WOwnedRaw {
    void *p;
    __forceinline ~Q5WOwnedRaw() { ts4_destroy_owned_object(*(void *volatile *)&p); }
};
struct Q5WTrackerShell {
    void *vt;
    __forceinline ~Q5WTrackerShell() { *(void *volatile *)&vt = ts4_vtbl_Ts4TrackerShell880D6B70; }
};
struct Q5WSessionBase {
    __forceinline ~Q5WSessionBase() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5WSession : Q5WSessionBase {
    void *vt;
    char pad4[0x18];
    Q5WOwnedRef res_1c; char pad20[8];
    Q5WOwnedRef res_28; char pad2c[8];
    Q5WOwnedRef res_34; char pad38[8];
    Q5WOwnedRef res_40; char pad44[0x10];
    Q5WOwnedRaw res_54; char pad58[8];
    Q5WTrackerShell shell; char pad64[0xbc - 0x64];
    Q5WOwnedRef res_bc;
    __forceinline ~Q5WSession()
    {
        *(void *volatile *)&vt = lbl_880DC64C;
        lbl_88D45964 = 0;
    }
};
extern "C" void ts4_session_dtor_888B8D98(Q5WSession *self)
{
    self->Q5WSession::~Q5WSession();
}
