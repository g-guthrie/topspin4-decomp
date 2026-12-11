/* Swing_DLL.xex 0x88906EE8 (pub): take over the main thread for a blocking error/worker screen; never
 * returns. With service 0xC36C4B3F present: under the root lock (+0x154) and critical section, register the
 * calling thread in lbl_88D3EB60, then start the dirty-disc thread (mode 0) or launch the worker (mode 1),
 * start ts4_pub_thread_main_889055A0 with the root's owner (+0x114) and spin. Without the service: register
 * the thread, start the dirty-disc thread, prepare and open the root (handle at +0x170) and run its loop.
 * Plain route.
 * Codegen notes: the service id goes as a one-word struct by value (a plain u32 builds it in r3: 3 off);
 * the critical-section leave is the shared inline (cf. q5s_nmo19_nm_crit_guard.c), eieio via __emit. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5f2i_fe_uptr;
void __emit(unsigned);
#pragma intrinsic(__emit)
#define q5f2i_fe_eieio() __emit(0x7c0006ac)
#define Q5F2I_NORETURN __declspec(noreturn)
#else
typedef unsigned long q5f2i_fe_uptr;
#define q5f2i_fe_eieio() ((void)0)
#define Q5F2I_NORETURN
#endif
typedef struct Q5f2iFeLock Q5f2iFeLock;
struct Q5f2iFeLockVt { void *s0; void (*enter)(Q5f2iFeLock *); void (*leave)(Q5f2iFeLock *); };
struct Q5f2iFeLock { struct Q5f2iFeLockVt *vt; };
typedef struct Q5f2iFeHandle { u32 a, b, c; } Q5f2iFeHandle;
typedef struct Q5f2iFeRoot Q5f2iFeRoot;
struct Q5f2iFeRootVt { void *s[4]; void (*open)(Q5f2iFeRoot *, Q5f2iFeHandle); void (*prepare)(Q5f2iFeRoot *); };
struct Q5f2iFeRoot {
    struct Q5f2iFeRootVt *vt;
    char p4[0x110];
    char *owner;
    char p118[0x1c];
    char cs[0x1c];
    int cnt;
    Q5f2iFeLock lock;
    char p158[0x15];
    u8 f16d;
    char p16e[2];
    Q5f2iFeHandle f170;
};
extern Q5f2iFeRoot *lbl_88D45A4C;
extern char lbl_88D3EB60[];
extern const char lbl_880D9334[], lbl_880D9354[];
extern u32 fn_8857C8C8(void);
typedef struct Q5f2iFeId { u32 v; } Q5f2iFeId;
extern void *ts4_find_service(Q5f2iFeId id);
extern void ts4_if_call_seq_u32_off150_887C79E8(Q5f2iFeRoot *c);
extern void ts4_loop_call_seq_u32_off0_888BFC80(void *list, u32 thread);
extern q5f2i_fe_uptr RtlLeaveCriticalSection(q5f2i_fe_uptr);
extern void *ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *arg, const char *name, u32 stack);
extern void ts4_resume_thread(void *h);
extern void ts4_dirty_disc_thread_888BFC20(void);
extern void ts4_pub_thread_main_889055A0(void);
extern void ts4_pub_launch_worker_88906708(u32 a, u32 b, u32 c, u32 d);
extern Q5F2I_NORETURN void ts4_run_loop_888C22D0(Q5f2iFeRoot *root);
void ts4_pub_takeover_main_thread_88906EE8(int mode, u32 a, u32 b, u32 c, u32 d);
static __inline void q5f2i_fe_leave(Q5f2iFeRoot *self)
{
    int n = self->cnt - 1;
    self->cnt = n;
    if (n < 0) return;
    if (n == 0) {
        char *o = self->owner;
        q5f2i_fe_eieio();
        *(volatile int *)(o + 0x2a88) = 0;
    }
    RtlLeaveCriticalSection((q5f2i_fe_uptr)(self->cs));
}
void ts4_pub_takeover_main_thread_88906EE8(int mode, u32 a, u32 b, u32 c, u32 d)
{
    Q5f2iFeId id;
    u32 thread = fn_8857C8C8();
    Q5f2iFeRoot *root = lbl_88D45A4C;
    char *owner = root->owner;

    id.v = 0xC36C4B3F;
    if (ts4_find_service(id)) {
        Q5f2iFeLock *lock = &lbl_88D45A4C->lock;
        lock->vt->enter(lock);
        ts4_if_call_seq_u32_off150_887C79E8(root);
        ts4_loop_call_seq_u32_off0_888BFC80(lbl_88D3EB60, thread);
        q5f2i_fe_leave(root);
        lock->vt->leave(lock);
        if (mode == 0)
            ts4_resume_thread(ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_dirty_disc_thread_888BFC20, 0, lbl_880D9334, 0x20000));
        else if (mode == 1)
            ts4_pub_launch_worker_88906708(a, b, c, d);
        ts4_resume_thread(ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_pub_thread_main_889055A0, owner, lbl_880D9354, 0x20000));
        for (;;) {}
    }
    ts4_loop_call_seq_u32_off0_888BFC80(lbl_88D3EB60, thread);
    ts4_resume_thread(ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_dirty_disc_thread_888BFC20, 0, lbl_880D9334, 0x20000));
    root->vt->prepare(root);
    root->f16d = 1;
    root->vt->open(root, root->f170);
    ts4_run_loop_888C22D0(root);
}
