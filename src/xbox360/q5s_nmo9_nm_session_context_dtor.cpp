/* Swing_DLL.xex 0x88935DF8 (0x78): destructor of the session-context singleton (vtable lbl_880D5D30).
 * Reinstalls the vtable, clears the instance pointer g_ts4_session_context, returns the heap buffer at +0x20
 * {data, unk, size} to the game heap lbl_88D45B38 (0x886131F0) or frees it (0x885651F8), then runs the base
 * destructor 0x88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc): first try, the fam3_service_dtor.cpp SERVICE_DTOR shape (buffer as a member
 * subobject, volatile vtable store, base destructor in an empty base class). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
extern char lbl_880D5D30[];
extern void *g_ts4_session_context;
extern void *lbl_88D45B38; /* game heap */
void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);
void fn_885651F8(void *data);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
}
struct Q5sNmo9ScBuf {
    void *data;
    int unk4;
    int size;
    __forceinline ~Q5sNmo9ScBuf()
    {
        if (data) {
            if (lbl_88D45B38)
                ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, data, size);
            else
                fn_885651F8(data);
        }
    }
};
struct Q5sNmo9ScBase {
    __forceinline ~Q5sNmo9ScBase() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo9ScSvc : Q5sNmo9ScBase {
    void *vt;
    char pad4[0x1c];
    Q5sNmo9ScBuf m20;
    __forceinline ~Q5sNmo9ScSvc()
    {
        *(void *volatile *)&vt = lbl_880D5D30;
        g_ts4_session_context = 0;
    }
};
extern "C" void ts4_session_context_dtor_88935DF8(Q5sNmo9ScSvc *self)
{
    self->Q5sNmo9ScSvc::~Q5sNmo9ScSvc();
}
