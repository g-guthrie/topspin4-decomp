/* Worker thread entry: publishes the thread record in TLS, optionally pins the
 * thread to a hardware thread, runs one job, signals completion and exits
 * through the thread-exit helper.
 * Route: ltcg, /O1 (the divw trap-check sequence for `%` is emitted only at /O1). */
typedef unsigned int q5s_nmo25_wt_u32;

extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

typedef struct Q5sNmo25WtJob {
    char pad[0xc];
    void *a;                            /* +0x0C */
    q5s_nmo25_wt_u32 c;                 /* +0x10 */
    q5s_nmo25_wt_u32 b;                 /* +0x14 */
    volatile long *pending;             /* +0x18 */
} Q5sNmo25WtJob;
typedef struct Q5sNmo25WtThread {
    int index;                          /* +0x00 */
    char pad[0x10];
    Q5sNmo25WtJob *job;                 /* +0x14 */
} Q5sNmo25WtThread;

extern q5s_nmo25_wt_u32 lbl_88C6E1A8;   /* TLS slot */
extern unsigned char lbl_88C6E1BD;      /* affinity disabled */
extern int lbl_88C6E1AC;                /* hardware thread count */
extern void KeTlsSetValue(q5s_nmo25_wt_u32 idx, void *v);
extern void fn_8857B598(int a, int b);
extern void fn_889D02D8(void *a, q5s_nmo25_wt_u32 b, q5s_nmo25_wt_u32 c);
extern void ts4_if_get_fn_889D1918_889D1A20(void);
extern void *ts4_get_u32_lbl_88D4E11C_88581A90(void);
extern void fn_88580EB8(void *a, int b, Q5sNmo25WtThread *t);

/* 0x889D1230 */
int ts4_worker_thread_proc_889D1230(Q5sNmo25WtThread *t)
{
    Q5sNmo25WtJob *j;
    KeTlsSetValue(lbl_88C6E1A8, t);
    j = t->job;
    if (!lbl_88C6E1BD)
        fn_8857B598(-2, t->index % lbl_88C6E1AC);
    fn_889D02D8(j->a, j->b, j->c);
    _InterlockedDecrement(j->pending);
    ts4_if_get_fn_889D1918_889D1A20();
    fn_88580EB8(ts4_get_u32_lbl_88D4E11C_88581A90(), 0, t);
    return 0;
}
