/* Swing_DLL.xex 0x8879D048 (0x100, LTCG /Oc): destructor of an object with vtable 0x880EF930: build the text
 * lbl_880C1320 (ts4_assign_text_from_c_string), key = crc32(0, text), unregister it with 882108C8(
 * lbl_88D41FC4->+0x70, 2, &key, 0), release the refcounted text (inline _InterlockedDecrement; manager vslot 2);
 * then members: vector +0x34 (88150310 erase, 88150378 destroy, free), shell +0x1c (vtable 0x880E165C); base
 * dtor 88617D28. The key reuses the text's stack slot (0x50): a union of the two locals.
 * Match (nmo10 2026-12-02): the text's data pointer field is volatile (lever AH), so MSVC loads it straight into
 * the nonvolatile r30 and copies to r4 (`lwz r30,0x50(r1)` / `mr r4,r30`). Former draft:
 * src/xbox360/drafts/q5s_nmo9_8879D048_nearmiss.cpp (3 off). */
#ifdef _MSC_VER
#define Q5S_UQ_INL __forceinline
#else
#define Q5S_UQ_INL inline
#endif
typedef unsigned int u32;
extern "C" {
long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern const char lbl_880EF930[];
extern const char lbl_880E165C[];
extern const char lbl_880C1320[];
struct Q5sNmo10UqReg { char pad[0x70]; void *w70; };
extern Q5sNmo10UqReg *lbl_88D41FC4;
void ts4_assign_text_from_c_string(void *dst, const char *s);
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void ts4_query_cancel_matching_882108C8(void *reg, u32 kind, u32 *key, u32 x);
void ts4_vector_erase_range_88150310(void *vec, void *first, void *last);
void ts4_loop_call_seq_u32_off0_88150378(void *first, void *last);
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *o);
}
struct Q5sNmo10UqMgr;
struct Q5sNmo10UqHdr { Q5sNmo10UqMgr *alloc; u32 len; u32 cap; long refs; };
struct Q5sNmo10UqMgrVt { void *v00; void *v04; void (*free)(Q5sNmo10UqMgr *m, Q5sNmo10UqHdr *d); };
struct Q5sNmo10UqMgr { Q5sNmo10UqMgrVt *vt; };
struct Q5sNmo10UqText { char *volatile data; };
static Q5S_UQ_INL void q5s_uq_release(char *data)
{
    Q5sNmo10UqHdr *d = (Q5sNmo10UqHdr *)data - 1;
    if (_InterlockedDecrement(&d->refs) == 0)
        d->alloc->vt->free(d->alloc, d);
}
struct Q5sNmo10UqVec {
    void *first; void *last; void *end;
    Q5S_UQ_INL ~Q5sNmo10UqVec()
    {
        ts4_vector_erase_range_88150310(this, first, last);
        ts4_loop_call_seq_u32_off0_88150378(first, last);
        if (first) ts4_destroy_owned_object(first);
    }
};
struct Q5sNmo10UqShell { const void *vt; Q5S_UQ_INL ~Q5sNmo10UqShell() { *(const void *volatile *)&vt = lbl_880E165C; } };
struct Q5sNmo10UqRoot { Q5S_UQ_INL ~Q5sNmo10UqRoot() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); } };
struct Q5sNmo10UqObj : Q5sNmo10UqRoot {
    const void *vt;
    char pad4[0x18];
    Q5sNmo10UqShell s1c;
    char pad20[0x14];
    Q5sNmo10UqVec v34;
    ~Q5sNmo10UqObj();
};
Q5sNmo10UqObj::~Q5sNmo10UqObj()
{
    vt = lbl_880EF930;
    {
        union { Q5sNmo10UqText name; u32 key; } u;
        char *s;
        ts4_assign_text_from_c_string(&u.name, lbl_880C1320);
        s = u.name.data;
        u.key = ts4_crc32_cstr_seed_88608590(0, s);
        ts4_query_cancel_matching_882108C8(lbl_88D41FC4->w70, 2, &u.key, 0);
        q5s_uq_release(s);
    }
}
