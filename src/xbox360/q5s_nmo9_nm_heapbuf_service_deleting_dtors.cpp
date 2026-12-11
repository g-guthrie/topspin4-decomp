/* Swing_DLL.xex 0x8821C158, 0x8821C280, 0x8821C5F8, 0x8821C690 (0x94 each): scalar deleting destructors of four
 * singleton services that share the vtable lbl_880F3388 and own a heap buffer at +0x24 {data, unk, size}.
 * Each reinstalls the vtable, clears its own instance pointer (lbl_88D45AB0 / AB4 / AC4 / AC8), returns the buffer
 * to the game heap lbl_88D45B38 (0x886131F0) or frees it (0x885651F8) when there is no heap, and calls operator
 * delete (ts4_tsu_cleanup_end) when bit 0 of flags is set. Returns this.
 * The non-deleting destructors of the same services are in fam3_service_dtor.cpp (0x88720D50 etc.).
 * Match (nmo9 2026-12-02, LTCG /Oc): first try, the fam3_service_dtor.cpp SERVICE_DELETING_DTOR shape (member buffer
 * as a subobject, volatile vtable store), one class per service. With the instance pointer as a template argument
 * (`template <void **INSTANCE>`, `*INSTANCE = 0`) each is 6 off: the instance store moves. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
extern char lbl_880F3388[];
extern void *lbl_88D45AB0;
extern void *lbl_88D45AB4;
extern void *lbl_88D45AC4;
extern void *lbl_88D45AC8;
extern void *lbl_88D45B38; /* game heap */
void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);
void fn_885651F8(void *data);
void ts4_tsu_cleanup_end(void *object);
}
struct Q5sNmo9HdBuf {
    void *data;
    int unk4;
    int size;
    __forceinline ~Q5sNmo9HdBuf()
    {
        if (data) {
            if (lbl_88D45B38)
                ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, data, size);
            else
                fn_885651F8(data);
        }
    }
};
#define Q5S_NMO9_HD_DELETING_DTOR(A, INST) \
struct Q5sNmo9HdSvc##A { \
    void *vt; \
    char pad4[0x20]; \
    Q5sNmo9HdBuf m24; \
    __forceinline ~Q5sNmo9HdSvc##A() \
    { \
        *(void *volatile *)&vt = lbl_880F3388; \
        INST = 0; \
    } \
}; \
extern "C" Q5sNmo9HdSvc##A *ts4_heapbuf_service_deleting_dtor_##A(Q5sNmo9HdSvc##A *self, unsigned int flags) \
{ \
    self->Q5sNmo9HdSvc##A::~Q5sNmo9HdSvc##A(); \
    if (flags & 1) \
        ts4_tsu_cleanup_end(self); \
    return self; \
}
Q5S_NMO9_HD_DELETING_DTOR(8821C158, lbl_88D45AB0)
Q5S_NMO9_HD_DELETING_DTOR(8821C280, lbl_88D45AB4)
Q5S_NMO9_HD_DELETING_DTOR(8821C5F8, lbl_88D45AC4)
Q5S_NMO9_HD_DELETING_DTOR(8821C690, lbl_88D45AC8)
