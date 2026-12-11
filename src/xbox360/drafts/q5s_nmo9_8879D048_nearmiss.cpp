/* nearmiss: 3 off; blocker: copy direction. The target loads the text pointer straight into r30 (`lwz r30,0x50(r1)`
 * then `mr r4,r30`, with `li r3,0` first); every form here loads r4 and copies to r30 (`lwz r4; li r3,0; mr r30,r4`).
 * Function 0x8879D048 (0x100, LTCG /Oc): dtor of an object with vtable 0x880EF930: build the text lbl_880C1320
 * (ts4_assign_text_from_c_string), key = crc32(0, text), unregister it with 882108C8(lbl_88D41FC4->+0x70, 2,
 * &key, 0), release the refcounted text (inline _InterlockedDecrement; manager vslot 2); then members: vector
 * +0x34 (88150310 erase, 88150378 destroy, free), shell +0x1c (vtable 0x880E165C); base dtor 88617D28.
 * The key reuses the text's stack slot (0x50), modelled with a union (5 off with separate locals: key at 0x54).
 * nmo9 2026-12-02 tried: the text as a C++ object with a release dtor (62 off: data reloaded after the calls);
 * plain struct with the pointer copied (5); name in its own scope or key in its own scope (5); union (3, this
 * file); a struct copy of the text, reading u.name.data for the crc arg, a header pointer local (16), a crc
 * helper, a `seed` local, assignment inside the argument, `s` declared first (all 3); assign's return value
 * (51); LTCG contexts q5s_eng_crc.c + q5s_eng_r10_query_cancel.cpp (+query) with or without --include
 * (crc gets inlined, 51-62 off).
 * Check: fn_check_ltcg '??1Q5sNmo9UqObj@@QAA@XZ=0x8879D048' --flags /Oc --context pp1_pool_primer.c. */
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
struct Q5sNmo9UqReg { char pad[0x70]; void *w70; };
extern Q5sNmo9UqReg *lbl_88D41FC4;
void ts4_assign_text_from_c_string(void *dst, const char *s);
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void fn_882108C8(void *reg, u32 kind, u32 *key, u32 x);
void fn_88150310(void *vec, void *first, void *last);
void fn_88150378(void *first, void *last);
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *o);
}
struct Q5sNmo9UqMgr;
struct Q5sNmo9UqHdr { Q5sNmo9UqMgr *alloc; u32 len; u32 cap; long refs; };
struct Q5sNmo9UqMgrVt { void *v00; void *v04; void (*free)(Q5sNmo9UqMgr *m, Q5sNmo9UqHdr *d); };
struct Q5sNmo9UqMgr { Q5sNmo9UqMgrVt *vt; };
struct Q5sNmo9UqText { char *data; };
static Q5S_UQ_INL void q5s_uq_release(char *data)
{
    Q5sNmo9UqHdr *d = (Q5sNmo9UqHdr *)data - 1;
    if (_InterlockedDecrement(&d->refs) == 0)
        d->alloc->vt->free(d->alloc, d);
}
struct Q5sNmo9UqVec {
    void *first; void *last; void *end;
    Q5S_UQ_INL ~Q5sNmo9UqVec()
    {
        fn_88150310(this, first, last);
        fn_88150378(first, last);
        if (first) ts4_destroy_owned_object(first);
    }
};
struct Q5sNmo9UqShell { const void *vt; Q5S_UQ_INL ~Q5sNmo9UqShell() { *(const void *volatile *)&vt = lbl_880E165C; } };
struct Q5sNmo9UqRoot { Q5S_UQ_INL ~Q5sNmo9UqRoot() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); } };
struct Q5sNmo9UqObj : Q5sNmo9UqRoot {
    const void *vt;
    char pad4[0x18];
    Q5sNmo9UqShell s1c;
    char pad20[0x14];
    Q5sNmo9UqVec v34;
    ~Q5sNmo9UqObj();
};
Q5sNmo9UqObj::~Q5sNmo9UqObj()
{
    vt = lbl_880EF930;
    {
        union { Q5sNmo9UqText name; u32 key; } u;
        char *s;
        ts4_assign_text_from_c_string(&u.name, lbl_880C1320);
        s = u.name.data;
        u.key = ts4_crc32_cstr_seed_88608590(0, s);
        fn_882108C8(lbl_88D41FC4->w70, 2, &u.key, 0);
        q5s_uq_release(s);
    }
}
