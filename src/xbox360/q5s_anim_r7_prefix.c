/*
 * Top Spin 4 (Swing_DLL.xex): find a named anim record after stripping a known name prefix
 * (q5s round 7, subsystem anim). Plain route (fn_check.py).
 */
#include "include/ts4/ts4.h"

extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

/* String manager behind Ts4StrHdr::alloc: slot 2 (+0x08) frees a header. */
typedef struct Ts4AnimStrMgrVt { void *v00; void *v04; void (*Free)(void *mgr, Ts4StrHdr *d); } Ts4AnimStrMgrVt;
typedef struct Ts4AnimStrMgr { Ts4AnimStrMgrVt *vt; } Ts4AnimStrMgr;

struct EngRecOwner;
struct EngRec50;
extern char lbl_880E8DB0[];                      /* 7-character name prefix */
extern char lbl_880E8DCC[];                      /* 10-character name prefix */
extern void *ts4_assign_text_from_c_string(Ts4String *out, const char *s);
extern void ts4_string_map_chars_8819BA08(Ts4String *s);
extern int ts4_if_call_seq_u32_off0_8819B940(Ts4String *s, const char *prefix);
extern struct EngRec50 *ts4_rec50_find_by_name_8863A8F0(struct EngRecOwner *self, const char *name);

static __inline void ts4_anim_str_release(Ts4StrHdr *d)
{
    if (_InterlockedDecrement((volatile long *)&d->refs) == 0) {
        Ts4AnimStrMgr *m = (Ts4AnimStrMgr *)d->alloc;
        m->vt->Free(m, d);
    }
}

/* 0x88640968: look up `name` with its prefix (lbl_880E8DB0, else lbl_880E8DCC) removed; 0 when neither prefix matches. */
struct EngRec50 *ts4_anim_find_rec_unprefixed_88640968(struct EngRecOwner *self, const char *name)
{
    Ts4String s;
    struct EngRec50 *r;
    ts4_assign_text_from_c_string(&s, name);
    r = 0;
    ts4_string_map_chars_8819BA08(&s);
    if (ts4_if_call_seq_u32_off0_8819B940(&s, lbl_880E8DB0) == 0)
        r = ts4_rec50_find_by_name_8863A8F0(self, name + 7);
    else if (ts4_if_call_seq_u32_off0_8819B940(&s, lbl_880E8DCC) == 0)
        r = ts4_rec50_find_by_name_8863A8F0(self, name + 10);
    ts4_anim_str_release(TS4_STR_HDR(&s));
    return r;
}
