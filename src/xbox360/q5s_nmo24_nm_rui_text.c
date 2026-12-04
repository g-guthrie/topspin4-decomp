/* Script/UI text helpers around the RUI manager (lbl_88D45A60) that build a temporary engine string,
 * hand its characters to a setter and release it inline (q5s_nmo24). Route: LTCG, /Oc.
 * The temporary is `char *volatile`: the original reloads it straight into r31 (kept across the setter
 * call) and the release then decrements in r7/r10 with the trailing `mr r11,rN`. */
#include "fam4_refstr.h"
typedef unsigned int u32;

typedef struct Q5sNmo24RtMgr Q5sNmo24RtMgr;
typedef struct Q5sNmo24RtMgrVt {
    void *m0, *m4, *m8, *mc;
    struct ts4_str_rep *(*nil)(Q5sNmo24RtMgr *m);   /* slot 4 (+0x10): shared empty string header */
} Q5sNmo24RtMgrVt;
struct Q5sNmo24RtMgr { Q5sNmo24RtMgrVt *vt; };

extern void *lbl_88D45A60;
extern Q5sNmo24RtMgr *lbl_88D3E414;
extern Q5sNmo24RtMgr *fn_8819A9D8(void);
extern void fn_8879D798(char **out, void *rui, void *key, u32 flags);
extern void fn_8879D4E0(void *rui, char **s, void *key);
extern void fn_8816CAA0(void *dst, char *s);
extern void ts4_wstring_assign_cstr_881AAF10(void *dst, char *s);

/* 0x8879DC60: start from the empty string, let the RUI manager fill it for `key`, assign to dst as wide text. */
void ts4_rui_text_get_wide_8879DC60(void *key, void *dst)
{
    char *volatile tmp;
    char *p;
    Q5sNmo24RtMgr *m = lbl_88D3E414;
    if (!m)
        m = fn_8819A9D8();
    tmp = (char *)(m->vt->nil(m) + 1);
    fn_8879D4E0(lbl_88D45A60, (char **)&tmp, key);
    p = tmp;
    ts4_wstring_assign_cstr_881AAF10(dst, p);
    ts4_str_release(p);
}

/* 0x8879DD28: fetch the RUI text for `key` and pass it to fn_8816CAA0(dst, text). */
void ts4_rui_text_get_8879DD28(void *key, void *dst)
{
    char *volatile tmp;
    char *p;
    fn_8879D798((char **)&tmp, lbl_88D45A60, key, 0);
    p = tmp;
    fn_8816CAA0(dst, p);
    ts4_str_release(p);
}
