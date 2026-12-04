/* nearmiss: 54 off (size 0xec vs 0xf8); blocker: the target loads the game heap lbl_88D45B38 once before the
 * element loop (r31) and reloads it only right after each ts4_node_visit_8860DBC8 call, never after
 * ts4_find_range_owner_8860D360 or fn_885651F8 (free). The candidate reads it inside every buffer free.
 * Function 0x8861F178 (0xf8, LTCG /Oc): dtor of an object with vtable 0x880F8BCC, 16 elements of 0x6c bytes at
 * +0x24 (each frees heap buffers {data,unk,size} at +0x5c then +0x50), and a shell at +0x6e4 (vt 0x880D19F0,
 * stored before the loop); then base dtor 88617D28.
 * nmo9 2026-12-02 tried:
 *  - fam3 members: data check first (55 off, 0xe4), heap read first (54, 0xec), a static forceinline free helper (54);
 *  - __declspec(noalias) on fn_885651F8 and/or 8860D360 (no change);
 *  - LTCG contexts cx11_core_c.c and d7w_node_visit_8860DBC8.cpp with --include of both (no change).
 * Check: fn_check_ltcg '??1Q5sNmo9TlObj@@QAA@XZ=0x8861F178' --flags /Oc --context pp1_pool_primer.c. */
#ifdef _MSC_VER
#define Q5S_TL_INL __forceinline
#else
#define Q5S_TL_INL inline
#endif
struct Q5sNmo9TlHeap { char pad[0x24]; void *f24; };
extern "C" {
extern const char lbl_880F8BCC[];
extern const char lbl_880D19F0[];
extern Q5sNmo9TlHeap *lbl_88D45B38;
void *ts4_find_range_owner_8860D360(Q5sNmo9TlHeap *heap, void *p);
void ts4_node_visit_8860DBC8(void *owner, void *p);
void fn_885651F8(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *o);
}
struct Q5sNmo9TlBuf {
    void *data; int unk4; int size;
    Q5S_TL_INL ~Q5sNmo9TlBuf()
    {
        Q5sNmo9TlHeap *h = lbl_88D45B38;
        void *d = data;
        if (d) {
            if (h) {
                void *own = ts4_find_range_owner_8860D360(h, d);
                if (own) ts4_node_visit_8860DBC8(own, d);
                else ts4_node_visit_8860DBC8(h->f24, d);
            } else {
                fn_885651F8(d);
            }
        }
    }
};
struct Q5sNmo9TlElem { char pad[0x50]; Q5sNmo9TlBuf b50; Q5sNmo9TlBuf b5c; char pad68[4]; };
struct Q5sNmo9TlShell { const void *vt; Q5S_TL_INL ~Q5sNmo9TlShell() { *(const void *volatile *)&vt = lbl_880D19F0; } };
struct Q5sNmo9TlRoot { Q5S_TL_INL ~Q5sNmo9TlRoot() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); } };
struct Q5sNmo9TlObj : Q5sNmo9TlRoot {
    const void *vt;
    char pad4[0x20];
    Q5sNmo9TlElem e[16];
    Q5sNmo9TlShell s;
    ~Q5sNmo9TlObj();
};
Q5sNmo9TlObj::~Q5sNmo9TlObj()
{
    vt = lbl_880F8BCC;
}
