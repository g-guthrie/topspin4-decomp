/* nearmiss: 2 off (lis order only); nmo22 2026-12-03
 * 0x88193198 ts4_tf_read: file read through the worker runner (lbl_88D45974 set) or ReadFile-style
 * fn_8857BD30 with an OVERLAPPED {0,0,pos,0,0}; sibling of src/xbox360/q5s_nmo18_nm_tp_runner_fwd.c.
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> ts4_tf_read_88193198=0x88193198 --flags /Oc
 * Levers that got here: dead `cmpwi r3,0` after the read = `if (!ok) return *(volatile u32 *)&got;`;
 * OVERLAPPED internal_high stored before internal; first lbl_88D45974 read through a volatile cast fixes
 * n (r29) vs the 45974 base (r28). Residue: target emits `lis r28 (45974)` before `lis r27 (3E3A8)`.
 * Tried: volatile cast grid over all 4 global reads (16 combos), global-address pointer locals in both
 * declaration orders x volatile grid (32), extern order swap, C++ member, inline tell helper
 * (forceinline), branch-sense inversions, perm_auto --targeted 311 candidates. Pointer locals
 * (ps first) give the right lis order but swap r27/r28. */
typedef unsigned int u32;
extern int lbl_88D45974;
extern void *lbl_88D3E3A8;
extern void fn_88195368(void);
extern u32 ts4_if_call_seq_u32_lbl_88D3E3A4_88196660(void *);
extern u32 ts4_tf_runner_read_88196558(void *rn, void *buf, u32 n, u32 pos);
extern u32 fn_8857BA40(int h, u32, u32, u32);
typedef struct Q5sNmo22TfOv { u32 internal; u32 internal_high; u32 offset; u32 offset_high; void *event; } Q5sNmo22TfOv;
extern int fn_8857BD30(int h, void *buf, u32 n, u32 *got, Q5sNmo22TfOv *ov);
typedef struct Q5sNmo22TfRunner { void *impl; } Q5sNmo22TfRunner;
typedef struct Q5sNmo22TfObj {
    void *vt;
    u32 f4;
    int f8;
    u32 fc;
    char *name;
    int f14;
    u32 f18;
    u32 f1c;
    int f20;
    int f24;
    int h;
    Q5sNmo22TfRunner runner;
} Q5sNmo22TfObj;
u32 ts4_tf_read_88193198(Q5sNmo22TfObj *self, void *buf, u32 n)
{
    u32 pos;
    if (n == 0) return 0;
    if (self->f14 != 0 && self->f24 != -1) {
        pos = self->f18 + self->f24;
        self->f24 = -1;
        self->f18 = 0xFFFFFFFFu;
    } else if (*(volatile int *)&lbl_88D45974 != 0) {
        if (lbl_88D3E3A8 == 0) fn_88195368();
        pos = ts4_if_call_seq_u32_lbl_88D3E3A4_88196660(&self->runner);
    } else {
        pos = fn_8857BA40(self->h, 0, 0, 1);
    }
    if (lbl_88D45974 != 0) {
        if (lbl_88D3E3A8 == 0) fn_88195368();
        return ts4_tf_runner_read_88196558(&self->runner, buf, n, pos);
    }
    {
        u32 got;
        Q5sNmo22TfOv ov;
        int ok;
        ov.internal_high = 0;
        ov.internal = 0;
        ov.offset = pos;
        ov.offset_high = 0;
        ov.event = 0;
        ok = fn_8857BD30(self->h, buf, n, &got, &ov);
        if (!ok) return *(volatile u32 *)&got;
        return got;
    }
}
