/* 0x887C4148: publishes the current mode word (lbl_88D45A60->x200 into
 * lbl_88D41FC0), notifies the service at lbl_88D41F80 (vt slot 2) with
 * x1fc, then hashes the item's name (+0x18, empty -> lbl_880EE778), cancels
 * the matching queued requests (kind 1) and hands over to fn_887BFF48.
 * Route: ltcg, /Oc. The name stays fn_887C4148 (behaviour only partly named).
 * Levers:
 *  - the service's vtable pointer is read into a local before the global
 *    store (`vt = o->vt; lbl_88D41FC0 = ...; vt->set(...)`); with the store
 *    first or a direct o->vt->set call the loads schedule differently (6-10 off);
 *  - the string callees are __declspec(noalias), so the name stays in r31
 *    after the one reload that follows the in-place assign. */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_rc_u32;

#ifdef _MSC_VER
#define Q5S_NMO25_RC_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO25_RC_NOALIAS
#endif

typedef struct Q5sNmo25RcSvc Q5sNmo25RcSvc;
typedef struct Q5sNmo25RcSvcVt {
    void *s0, *s1;
    void (*set)(Q5sNmo25RcSvc *o, q5s_nmo25_rc_u32 v);   /* +0x08 */
} Q5sNmo25RcSvcVt;
struct Q5sNmo25RcSvc { Q5sNmo25RcSvcVt *vt; };
typedef struct Q5sNmo25RcG {
    char pad[0x1fc];
    q5s_nmo25_rc_u32 x1fc;               /* +0x1FC */
    q5s_nmo25_rc_u32 x200;               /* +0x200 */
} Q5sNmo25RcG;
typedef struct Q5sNmo25RcReg { char pad[0x70]; void *w70; } Q5sNmo25RcReg;
typedef struct Q5sNmo25RcItem { char pad[0x18]; const char *name; } Q5sNmo25RcItem;

extern Q5sNmo25RcG *lbl_88D45A60;
extern Q5sNmo25RcSvc *lbl_88D41F80;
extern q5s_nmo25_rc_u32 lbl_88D41FC0;
extern Q5sNmo25RcReg *lbl_88D41FC4;
extern const char lbl_880EE778[];
extern Q5S_NMO25_RC_NOALIAS void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5S_NMO25_RC_NOALIAS void ts4_loop_call_seq_u8_off0_8819B148(char **dst, const char *src);
extern q5s_nmo25_rc_u32 ts4_crc32_cstr_seed_88608590(q5s_nmo25_rc_u32 seed, const char *s);
extern Q5S_NMO25_RC_NOALIAS void ts4_query_cancel_matching_882108C8(void *reg, q5s_nmo25_rc_u32 kind, q5s_nmo25_rc_u32 *key, q5s_nmo25_rc_u32 x);
extern void fn_887BFF48(void *self, Q5sNmo25RcItem *a, int x, int y);

/* 0x887C4148 */
void fn_887C4148(void *self, Q5sNmo25RcItem *a)
{
    char *s; q5s_nmo25_rc_u32 key;
    {
        Q5sNmo25RcG *g = lbl_88D45A60;
        Q5sNmo25RcSvc *o = lbl_88D41F80;
        Q5sNmo25RcSvcVt *vt = o->vt;
        lbl_88D41FC0 = g->x200;
        vt->set(o, g->x1fc);
    }
    ts4_assign_text_from_c_string(&s, a->name);
    if (TS4_STR_REP(s)->length == 0)
        ts4_loop_call_seq_u8_off0_8819B148(&s, lbl_880EE778);
    key = ts4_crc32_cstr_seed_88608590(0, s);
    ts4_query_cancel_matching_882108C8(lbl_88D41FC4->w70, 1, &key, 0);
    fn_887BFF48(self, a, 0, 0);
    ts4_str_release(s);
}
