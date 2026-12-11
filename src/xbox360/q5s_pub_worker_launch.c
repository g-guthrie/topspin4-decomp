/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): publisher worker launch (q5s pub).
 * Route: LTCG (/Oc); ts4_wstrncpy_886060D8 (src/xbox360/cx11_core_b.c) is inlined at all four copies.
 * Spec: work/specs/Q5S/q5s_pub_worker_launch.json.
 */
typedef unsigned int u32;
typedef unsigned short u16;

/* Launch block handed to the worker thread fn_88905910: a mode word and four bounded wide strings. */
typedef struct Q5sPubLaunch {
    u32 mode;           /* +0x000 */
    u16 name[0x200];    /* +0x004 */
    u16 arg1[0x100];    /* +0x404 */
    u16 arg2[0x100];    /* +0x604 */
    u16 arg3[0x100];    /* +0x804 */
} Q5sPubLaunch;

extern Q5sPubLaunch lbl_88D3D960;
extern char lbl_880D9344[];
extern void fn_88905910(void);
extern void ts4_wstrncpy_886060D8(u16 *dst, const u16 *src, u32 n);
extern void *ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *a, void *b, u32 c);
extern void ts4_resume_thread(void *t);

/* Swing_DLL.xex 0x88906708: fill the launch block (mode 0xFF, name, optional args) and start the worker. */
void ts4_pub_launch_worker_88906708(const u16 *name, const u16 *arg1, const u16 *arg2, const u16 *arg3)
{
    lbl_88D3D960.mode = 0xFF;
    ts4_wstrncpy_886060D8(lbl_88D3D960.name, name, 0x200);
    ts4_wstrncpy_886060D8(lbl_88D3D960.arg1, arg1, 0x100);
    if (arg2)
        ts4_wstrncpy_886060D8(lbl_88D3D960.arg2, arg2, 0x100);
    if (arg3)
        ts4_wstrncpy_886060D8(lbl_88D3D960.arg3, arg3, 0x100);
    ts4_resume_thread(ts4_loop_call_seq_fn_88563230_88884B20((void *)fn_88905910, &lbl_88D3D960, lbl_880D9344, 0x20000));
}
