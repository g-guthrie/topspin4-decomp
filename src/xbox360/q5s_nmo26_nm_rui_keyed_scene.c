/* 0x8878C020 (0x100): look up a key in the manager's (key, string) table at
 * +0xAC..+0xB0. Start from the empty string (lbl_88D3E418 or ts4_if_get_u32_lbl_88D45B38_8819A938,
 * vt slot 4, +0x10); on a hit copy the entry's string (ts4_if_call_seq_u32_off0_8819B0C8). If the
 * result is not empty, build a text object from it and call
 * fn_887BFDA8(self, &text, 0, a, b) (the RUI scene switch, as in
 * 0x887C26D0). Then release the string inline. Called by the loading-start
 * code as ts4_rui_change_scene_by_key_8878C020(lbl_88D45A60, pending, 5, 0).
 * Route: ltcg, /Oc. Checked:
 *   python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo26_nm_rui_keyed_scene.c
 *     ts4_rui_change_scene_by_key_8878C020=0x8878C020 --flags /Oc  -> MATCH size 0x100
 * Levers: ts4_if_call_seq_u32_off0_8819B0C8, which receives &name, is __declspec(noalias) (DJ:
 * name stays in r31 across the calls); the loop reads end into a local and
 * tests `end != it` (cmplw end,it). */
#ifdef _MSC_VER
#define Q5S_NMO26_RP_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO26_RP_NOALIAS
#endif
typedef unsigned int q5s_nmo26_rp_u32;
#include "fam4_refstr.h"
typedef struct Q5sNmo26RpMgr Q5sNmo26RpMgr;
typedef struct Q5sNmo26RpMgrVt { void *f0, *f4, *f8, *fc; char *(*nil)(Q5sNmo26RpMgr *m); } Q5sNmo26RpMgrVt;
struct Q5sNmo26RpMgr { Q5sNmo26RpMgrVt *vt; };
typedef struct Q5sNmo26RpEntry { q5s_nmo26_rp_u32 key; char *str; } Q5sNmo26RpEntry;
typedef struct Q5sNmo26RpSelf { unsigned char pad[0xac]; Q5sNmo26RpEntry *begin; Q5sNmo26RpEntry *end; } Q5sNmo26RpSelf;
typedef struct Q5sNmo26RpText { char *p; q5s_nmo26_rp_u32 rest[2]; } Q5sNmo26RpText;
extern Q5sNmo26RpMgr *lbl_88D3E418;
extern Q5sNmo26RpMgr *ts4_if_get_u32_lbl_88D45B38_8819A938(void);
Q5S_NMO26_RP_NOALIAS extern void ts4_if_call_seq_u32_off0_8819B0C8(char **dst, char *const *src);
extern void ts4_assign_formatted_text(Q5sNmo26RpText *dst, const char *text);
extern void fn_887BFDA8(Q5sNmo26RpSelf *m, Q5sNmo26RpText *name, q5s_nmo26_rp_u32 a, q5s_nmo26_rp_u32 b, q5s_nmo26_rp_u32 c);

void ts4_rui_change_scene_by_key_8878C020(Q5sNmo26RpSelf *self, const q5s_nmo26_rp_u32 *key, q5s_nmo26_rp_u32 a, q5s_nmo26_rp_u32 b)
{
    Q5sNmo26RpMgr *m;
    char *name;
    Q5sNmo26RpEntry *it, *end;
    m = lbl_88D3E418 ? lbl_88D3E418 : ts4_if_get_u32_lbl_88D45B38_8819A938();
    name = m->vt->nil(m) + 0x10;
    end = self->end;
    for (it = self->begin; end != it; it++) {
        if (it->key == *key) {
            ts4_if_call_seq_u32_off0_8819B0C8(&name, &it->str);
            break;
        }
    }
    if (TS4_STR_REP(name)->length != 0) {
        Q5sNmo26RpText t;
        ts4_assign_formatted_text(&t, name);
        fn_887BFDA8(self, &t, 0, a, b);
    }
    ts4_str_release(name);
}
