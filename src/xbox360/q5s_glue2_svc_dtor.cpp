/* q5s_glue2_svc_dtor.cpp - glue service destructor (Top Spin 4, Xbox 360).
 * 0x887EB6F0: resets vtable to lbl_880E4C20, clears singleton lbl_88D45A04,
 * clears/frees the wide-text buffer at +0x2C, then runs the base teardown.
 * Verified: fn_check_ltcg MATCH, MSVC 16.00.10224 /Oc LTCG. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
void ts4_destroy_owned_object(void *object);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern char lbl_880E4C20[];
extern void *lbl_88D45A04;
}

/* Wide-character buffer {first, last}: cleared (first char zeroed, last = first), then freed. */
struct TS4GlueWBuf {
    unsigned short *first;
    unsigned short *last;
    __forceinline void clear()
    {
        if (first != last) {
            *first = 0;
            last = first;
        }
    }
    __forceinline ~TS4GlueWBuf()
    {
        clear();
        ts4_destroy_owned_object(*(unsigned short *volatile *)&first);
    }
};

struct TS4GlueSvcBase887EB6F0 {
    __forceinline ~TS4GlueSvcBase887EB6F0() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};

struct TS4GlueSvc887EB6F0 : TS4GlueSvcBase887EB6F0 {
    void *vt;
    char pad4[0x28];
    TS4GlueWBuf text; /* +0x2C */
    __forceinline ~TS4GlueSvc887EB6F0()
    {
        *(void *volatile *)&vt = lbl_880E4C20;
        lbl_88D45A04 = 0;
    }
};

extern "C" void ts4_glue_svc_dtor_887EB6F0(TS4GlueSvc887EB6F0 *self)
{
    self->TS4GlueSvc887EB6F0::~TS4GlueSvc887EB6F0();
}
