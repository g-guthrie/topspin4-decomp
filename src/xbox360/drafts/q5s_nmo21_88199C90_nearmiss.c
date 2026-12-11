/* nearmiss: 38 off by count, but only the global-store addressing differs (LTCG /Oc). nmo21 2026-12-03.
 * 0x88199C90: ATL-style string-manager init. Allocate 0x20 bytes via ts4_dispatch2_88199068(0, 0x20, {1000, 0}),
 * inline ctor (vt lbl_880DD768; nil data: mgr=0, refs=2, len=0, alloc=0, two u16 0, +0x1C=0; then mgr=this),
 * publish to lbl_88D3E3BC, set the init flag lbl_88D45984, construct the CString at +4 (88199D60, null-checked
 * placement), call vtable slot 0x14 and pass its result to ts4_string_make_unique_8819B390.
 * Solved: the dead `mgr = 0` store survives through a pointer local (tip "singleton creators", pv trick);
 * a separate `void *p` for the allocation result puts `mr r30,r3` inside the branch and keeps 0 in r31.
 * Blocker: the target builds the full address of lbl_88D3E3BC (lis/subi) BEFORE the null test and stores
 * `stw r30,0(r11)` at the join (one extra instruction); ours stores `stw r30,lo(r10)` after the join.
 * Tried: pointer local to the global (top / before the if), array and struct globals, TU definition and
 * static definition, store in both branches (lis hoisted but stores stay split, 27 off, size 0xd0), store plus
 * reload, C++ base+derived ctors with placement new (23 off, adds addi r11,r3,8), C++ ternary / if-else forms.
 * check: fn_check_ltcg.py <this> fn_88199C90=0x88199C90 --flags /Oc */
typedef unsigned int u32; typedef unsigned short u16;
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
extern void *ts4_if_get_u32_lbl_88D45984_88199D60(void *self);
extern char *ts4_string_make_unique_8819B390(char **self);
extern char lbl_880DD768[];
struct Q5sNmo21DrSmMgr;
typedef struct Q5sNmo21DrSmVt { void *s[5]; char **(*slot14)(struct Q5sNmo21DrSmMgr *m); } Q5sNmo21DrSmVt;
typedef struct Q5sNmo21DrSmMgr {
    Q5sNmo21DrSmVt *vt; u32 str; struct Q5sNmo21DrSmMgr *self8; u32 fc; u32 f10; u32 f14; u16 h18; u16 h1a; u32 f1c;
} Q5sNmo21DrSmMgr;
typedef struct Q5sNmo21DrSmReq { u32 size; u32 flags; } Q5sNmo21DrSmReq;
extern Q5sNmo21DrSmMgr *lbl_88D3E3BC;
extern u32 lbl_88D45984;
void fn_88199C90(void)
{
    Q5sNmo21DrSmReq req;
    Q5sNmo21DrSmMgr *m;
    void *p;
    req.size = 1000;
    req.flags = 0;
    p = ts4_dispatch2_88199068(0, 0x20, &req);
    if (p) {
        m = (Q5sNmo21DrSmMgr *)p;
        m->vt = (Q5sNmo21DrSmVt *)lbl_880DD768;
        { struct Q5sNmo21DrSmMgr **pv = &m->self8; *pv = 0; }
        m->f14 = 2;
        m->fc = 0;
        m->f10 = 0;
        m->h18 = 0;
        m->h1a = 0;
        m->f1c = 0;
        m->self8 = m;
    } else {
        m = 0;
    }
    lbl_88D3E3BC = m;
    lbl_88D45984 = 1;
    if (&m->str != 0) ts4_if_get_u32_lbl_88D45984_88199D60(&m->str);
    ts4_string_make_unique_8819B390(m->vt->slot14(m));
}
