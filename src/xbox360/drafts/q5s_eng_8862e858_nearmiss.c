/* nearmiss: 36 off; blocker: q/done register pair swapped (target q=r30, done=r31) and the execute-request call block placed at the function end with SetEvent falling through. Not fixed by: C vs C++ member form (?Pump@Q5sEngIoq), alias local, helper find forms. Check: tools/fn_check_ltcg.py <this> ts4_io_pump_8862E858=0x8862E858 --flags /Oc --include ts4_io_execute_request_8862E638 --context src/xbox360/q5s_eng_r9_io_request.cpp --context src/xbox360/pp1_pool_primer.c (auto-context fails: LNK2001 __imp_ExThreadObjectType) */
/* Q5S eng r15: IO request pump of the file-system accessor (0x8862E858). Under the accessor lock (+0x144C):
 * when idle, under the queue lock (+0x146C) release the finished request (status 0), pick the first pending
 * request (status 2) from the six sync slots, then from the three async slots, mark it running (status 1,
 * current at +0x14D4, busy flag +0x14AC), then run an async fire-and-forget request (op 1) here or wake the
 * waiter (completion event +0x210). When busy, only release the finished request. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sEngIoqLock;
typedef struct Q5sEngIoqLockVt {
    void (*slot0)(struct Q5sEngIoqLock *);
    void (*enter)(struct Q5sEngIoqLock *);
    void (*leave)(struct Q5sEngIoqLock *);
} Q5sEngIoqLockVt;
typedef struct Q5sEngIoqLock { const Q5sEngIoqLockVt *vt; } Q5sEngIoqLock;

typedef struct Q5sEngIoqReq {
    int status;          /* +0x000 */
    u8 async;            /* +0x004 */
    int op;              /* +0x008 */
    char path[0x200];
    void *result;        /* +0x20C */
    void *event;         /* +0x210 */
    u32 rest[10];
} Q5sEngIoqReq;

typedef struct Q5sEngIoq {
    u8 pad_000[0x30];
    Q5sEngIoqReq sync[6];        /* +0x030 */
    Q5sEngIoqReq async[3];       /* +0xD98 */
    Q5sEngIoqLock lock;          /* +0x144C */
    u8 pad_1450[0x146c - 0x1450];
    Q5sEngIoqLock qlock;         /* +0x146C */
    u8 pad_1470[0x14ac - 0x1470];
    u8 busy;                     /* +0x14AC */
    u8 pad_14ad[0x14d4 - 0x14ad];
    Q5sEngIoqReq *cur;           /* +0x14D4 */
} Q5sEngIoq;

void ts4_if_call_seq_NtSetEvent_8857C1F8(void *event);
void ts4_io_execute_request_8862E638(Q5sEngIoq *q, Q5sEngIoqReq *r);

static __inline Q5sEngIoqReq *q5s_eng_ioq_find_pending(Q5sEngIoq *q)
{
    Q5sEngIoqReq *p;
    for (p = q->sync; q->sync + 6 != p; ++p)
        if (p->status == 2) return p;
    for (p = q->async; q->async + 3 != p; ++p)
        if (p->status == 2) return p;
    return 0;
}

/* 0x8862E858 */
void ts4_io_pump_8862E858(Q5sEngIoq *q, Q5sEngIoqReq *done)
{
    Q5sEngIoqLock *lock = &q->lock;
    Q5sEngIoqReq *r = 0;
    lock->vt->enter(lock);
    if (!q->busy) {
        Q5sEngIoqLock *ql = &q->qlock;
        Q5sEngIoqReq *p;
        ql->vt->enter(ql);
        if (done)
            done->status = 0;
        p = q5s_eng_ioq_find_pending(q);
        if (!p) {
            q->busy = 0;
        } else {
            p->status = 1;
            r = p;
            q->cur = p;
            q->busy = 1;
        }
        ql->vt->leave(ql);
        if (r) {
            if (!r->async || r->op != 1)
                ts4_if_call_seq_NtSetEvent_8857C1F8(r->event);
            else
                ts4_io_execute_request_8862E638(q, r);
        }
    } else {
        Q5sEngIoqLock *ql = &q->qlock;
        ql->vt->enter(ql);
        if (done)
            done->status = 0;
        ql->vt->leave(ql);
    }
    lock->vt->leave(lock);
}
