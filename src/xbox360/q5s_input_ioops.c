/* Input/IO: asynchronous file-operation bodies of the save-device IO queue (Swing_DLL.xex).
 * Each operation record starts with {ctx, result*}; the result gets {code, value, done = 1}
 * and a failure also writes 0x9C1C9375 to the context's error word. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef int q5s_iptr;      /* pointer tested with a signed compare */
#else
typedef long q5s_iptr;
#endif

typedef struct Q5sIoRes { u32 code; u32 value; u8 done; } Q5sIoRes;
typedef struct Q5sIoCtx {
    char pad[0x1c];
    int pad_index;          /* +0x1C */
    u32 f20;                /* +0x20 */
    char pad24[0x22c];
    u32 *err;               /* +0x250 */
} Q5sIoCtx;
typedef struct Q5sPadRecId { char pad[0x10]; int id; } Q5sPadRecId;
typedef struct Q5sIoPair { u32 a; u32 b; } Q5sIoPair;
typedef struct Q5sIoOp5 {
    Q5sIoCtx *c;            /* +0x00 */
    Q5sIoRes *r;            /* +0x04 */
    const char *name;       /* +0x08 */
    Q5sIoPair *pair;        /* +0x0C */
    u32 f10;
    u32 f14;
    u32 f18;                /* +0x18 */
} Q5sIoOp5;

typedef struct Q5sPadEngine { char pad[0x234]; void *modules; } Q5sPadEngine;
extern Q5sPadEngine *lbl_88D45B1C;
void *ts4_pad_record_find_88614938(void *m, int pad);
u32 fn_8857B388(int id, const char *name, Q5sIoPair *pair, int mode, u32 *out, u32 *out2, int z);
void ts4_tailcall_fn_885827E0_88563110(int a);

/* 0x888871D0 (0xE8): fill the pair {ctx+0x20, f18} and run fn_8857B388(id, name, pair, 2, ...)
 * for the context's signed-in user (pad record +0x10, -1 when none). */
int ts4_io_op_pair_888871D0(Q5sIoOp5 *t)
{
    Q5sPadRecId *hd;
    int id;
    u32 rc;
    u32 one;
    u32 v50;
    u32 v54;
    t->pair->b = t->f18;
    t->pair->a = t->c->f20;
    hd = (Q5sPadRecId *)ts4_pad_record_find_88614938(lbl_88D45B1C->modules, t->c->pad_index);
    id = hd ? hd->id : -1;
    rc = fn_8857B388(id, t->name, t->pair, 2, &v50, &v54, 0);
    one = 1;
    if (rc != 0) {
        Q5sIoRes *rr = t->r;
        *t->c->err = 0x9C1C9375u;
        if (rr) rr->code = one;
    }
    t->r->code = rc;
    t->r->value = v50;
    t->r->done = (u8)one;
    ts4_tailcall_fn_885827E0_88563110(0);
    return 0;
}

/* ---- worker thread of the IO queue ("PamThread") ---- */
typedef struct Q5sThreadSlot { u32 handle; u32 thread_id; char data[0x200]; } Q5sThreadSlot;
extern Q5sThreadSlot lbl_88D3EB60[25];
extern void *lbl_88D45B38;
extern char lbl_880DEF64[];   /* "PamThread" */
void ts4_tsu_cleanup_end(void *p);
void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
int ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
int ts4_if_call_seq_u32_off8_88887060(void *arg);
int ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *arg, void *name, u32 stack);

typedef struct Q5sIoWorker Q5sIoWorker;
typedef struct Q5sIoThreadArg {
    Q5sIoWorker *owner;     /* +0x00 */
    void *job;              /* +0x04 */
    u8 *flag;               /* +0x08 owner+0x4D */
} Q5sIoThreadArg;
typedef struct Q5sIoJob { char pad[8]; u8 done; } Q5sIoJob;
struct Q5sIoWorker {
    char pad[0x44];
    int thread;             /* +0x44 */
    Q5sIoThreadArg *arg;    /* +0x48 */
    u8 f4c;
    u8 flag;                /* +0x4D */
};

/* 0x888870F0 (0xDC): start a new worker thread for `job`: replace the 0xC-byte thread argument,
 * clear job->done, forget and close the previous thread handle (unregistering it from the
 * thread table), then spawn ts4_if_call_seq_u32_off8_88887060 with a 0x20000-byte stack. */
void ts4_io_worker_start_888870F0(Q5sIoWorker *w, Q5sIoJob *job)
{
    u8 *flag = &w->flag;
    Q5sIoThreadArg *a;
    int h;
    if ((q5s_iptr)w->arg != 0)
        ts4_tsu_cleanup_end(w->arg);
    {
        Q5sIoThreadArg *mem = (Q5sIoThreadArg *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0xc, 4, 0, 2);
        if (mem) {
            mem->owner = w;
            mem->job = job;
            a = mem;
        } else {
            a = 0;
        }
    }
    w->arg = a;
    a->flag = flag;
    job->done = 0;
    h = w->thread;
    if (h) {
        Q5sThreadSlot *s;
        for (s = lbl_88D3EB60; s != lbl_88D3EB60 + 25; s++) {
            if ((u32)h == s->handle) {
                s->handle = 0;
                s->thread_id = 0;
                break;
            }
        }
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
    }
    w->thread = ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_if_call_seq_u32_off8_88887060, a, lbl_880DEF64, 0x20000);
}
