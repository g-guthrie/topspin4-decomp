/* Input/IO: job queue of the save-device IO worker (Swing_DLL.xex 0x88885A78).
 * The queue keeps a ring of 8-byte {tag, job} entries at +0x1C and runs one job at a time
 * on a "PamThread" worker. */
typedef unsigned int u32;
typedef unsigned char u8;

extern char lbl_880DEF64[];   /* "PamThread" */
extern char lbl_88D3EB60[];   /* thread table, 25 x 0x208 */
extern void *lbl_88D45B38;

void ts4_tailcall_fn_88582F30_8857A128(int h, int ms);
void ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
int ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *arg, void *name, u32 stack);
int fn_88885820(void *q);

typedef struct Q5sJqSlot { u32 h; int v; char pad[0x200]; } Q5sJqSlot;
typedef struct Q5sJqEntry { u32 tag; void *job; } Q5sJqEntry;
typedef struct Q5sJqRing {
    u32 cap;            /* +0x1C */
    Q5sJqEntry *buf;    /* +0x20 */
    u32 head;           /* +0x24 */
    u32 tail;           /* +0x28 */
    u32 count;          /* +0x2C */
} Q5sJqRing;
typedef struct Q5sJobQueue {
    char pad[0x1c];
    Q5sJqRing ring;     /* +0x1C */
    u8 busy;            /* +0x30 */
    void *heap;         /* +0x34 */
    void *job;          /* +0x38 */
    int thread;         /* +0x3C */
    u8 started;         /* +0x40 */
} Q5sJobQueue;

static u32 q5s_jq_count(Q5sJqRing *r) { return r->count; }

static void *q5s_jq_pop(Q5sJqRing *r)
{
    void *job = r->buf[r->head].job;
    u32 h = r->head;
    r->head = (h + 1) % r->cap;
    return job;
}

static void q5s_jq_dec(Q5sJqRing *r) { --r->count; }

/* 0x88885A78 (0x140): reap a finished worker thread, then pop the next non-null job and
 * start a worker for it. */
void ts4_job_queue_kick_88885A78(Q5sJobQueue *q)
{
    void *job;
    if (q->started == 1) {
        Q5sJqSlot *e;
        int h;
        ts4_tailcall_fn_88582F30_8857A128(q->thread, -1);
        h = q->thread;
        e = (Q5sJqSlot *)lbl_88D3EB60;
        do {
            if ((u32)h == e->h) { e->h = 0; e->v = 0; break; }
            e++;
        } while (e != (Q5sJqSlot *)(lbl_88D3EB60 + 0x32c8));
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
        q->started = 0;
        q->thread = 0;
    }
    if (q5s_jq_count(&q->ring) > 0 && !q->busy) {
        job = 0;
        do {
            if (job)
                break;
            job = q5s_jq_pop(&q->ring);
            q5s_jq_dec(&q->ring);
        } while (q5s_jq_count(&q->ring) > 0);
        if (job) {
            q->job = job;
            q->busy = 1;
            q->heap = ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38);
            q->thread = ts4_loop_call_seq_fn_88563230_88884B20((void *)fn_88885820, q, lbl_880DEF64, 0x20000);
        }
    }
}
