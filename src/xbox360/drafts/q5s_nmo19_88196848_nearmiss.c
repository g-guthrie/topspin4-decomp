/* nearmiss: 93 off (size 0x208 vs 0x218); blockers: (1) the share-mode switch on mode & 0x70 {0x20:1, 0x30:2, 0x40:3, else 0}:
 * the target keeps a binary tree (cmplwi 0x20; bgt; bne default) with the default as `mr r5,r27` (shared zero register);
 * every switch/if form tried here if-converts the 0x40 case into `subic/subfe/and` with the disposition's `li r7,3`.
 * (2) the free-buffer arm reloads f->buf (lwz r4,0x24) after the first `cmpwi buf,0` test; here it is CSE'd.
 * Everything else lines up (thread-slot exchange, size select, alloc arm, access switch with `access = 0` preset,
 * CreateFile call, critical-section list append with cs/list in saved registers).
 * Tried: switch with default / preset / case 0x10 / cases 0x00+0x10 / 0x50..0x70 / if-tree; (int), *(int *)&, union for the
 * first buf test; a shared `if (buf) free; buf = nb;` tail (no duplication, 115 off); .cpp build.
 * Check: tools/fn_check_ltcg.py <this> ts4_file_handle_open_88196848=0x88196848 --flags /Oc
 * (nmo19 2026-12-03) */
typedef unsigned int u32;
typedef struct { u32 a, b; } Q5sNmo19FhReq;
typedef struct Q5sNmo19FhNode { struct Q5sNmo19FhNode *next; struct Q5sNmo19FhNode *prev; void *file; } Q5sNmo19FhNode;
typedef struct { char cs[0x24 - 0x8]; } Q5sNmo19FhCs;
typedef struct {
    char pool[0x14];               /* +0x00 */
    Q5sNmo19FhNode *head;          /* +0x14 */
    Q5sNmo19FhNode *tail;          /* +0x18 */
    u32 count;                     /* +0x1c */
} Q5sNmo19FhList;
typedef struct {
    u32 f0, f4;
    char cs[0x1c];                 /* +0x08 */
    Q5sNmo19FhList list;           /* +0x24 */
} Q5sNmo19FhSys;
typedef struct { u32 f0; Q5sNmo19FhSys *sys; } Q5sNmo19FhOwner;
typedef struct {
    u32 f0, f4, f8, fc;
    int handle;                    /* +0x10 */
    const char *path;              /* +0x14 */
    u32 f18, f1c;
    u32 f20;                       /* +0x20 */
    void *buf;                     /* +0x24 */
    u32 f28;
    u32 bufsize;                   /* +0x2c */
    u32 f30;
    int f34;
} Q5sNmo19FhFile;
extern u32 lbl_88D3E3A4;
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
void ts4_handler_run_node_881992A8(void *a, void *p);
Q5sNmo19FhNode *ts4_node_pool_alloc_8818F1D8(void *pool);
int fn_8857B848(const char *path, u32 access, u32 share, void *sec, u32 disp, u32 attrs, void *tmpl);
void RtlEnterCriticalSection(void *cs);
void RtlLeaveCriticalSection(void *cs);

int ts4_file_handle_open_88196848(Q5sNmo19FhOwner *owner, Q5sNmo19FhFile *f, u32 mode)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    u32 size;
    u32 access, share, disp;
    int h;
    void *cs;
    Q5sNmo19FhList *list;
    Q5sNmo19FhNode *n, *tail;
    if (f->bufsize == (u32)-1)
        size = 0x8000;
    else
        size = f->bufsize;
    if ((int)f->buf == 0 || f->bufsize != size) {
        if (size != 0 && size != (u32)-1) {
            Q5sNmo19FhReq req;
            void *b;
            req.a = 1000;
            req.b = 0;
            b = ts4_dispatch2_88199068(0, size, &req);
            if (f->buf != 0)
                ts4_handler_run_node_881992A8(0, f->buf);
            f->buf = b;
        } else {
            if (f->buf != 0)
                ts4_handler_run_node_881992A8(0, f->buf);
            f->buf = 0;
        }
        f->bufsize = size;
        f->f30 = 0;
        f->f34 = -1;
    }
    access = 0;
    switch (mode & 3) {
    case 0: access = 0x80000000; break;
    case 1: access = 0x40000000; break;
    case 2: access = 0xC0000000; break;
    }
    switch (mode & 0x70) {
    case 0x10: default: share = 0; break;
    case 0x20: share = 1; break;
    case 0x30: share = 2; break;
    case 0x40: share = 3; break;
    }
    if (mode & 0x1000)
        disp = (mode & 0x2000) ? 4 : 2;
    else
        disp = 3;
    h = fn_8857B848(f->path, access, share, 0, disp, 0x80, 0);
    if (h == -1) {
        ts4_thread_slot_word_exchange_88198CE0(old);
        return 2;
    }
    f->handle = h;
    f->f20 = 0;
    cs = owner->sys->cs;
    RtlEnterCriticalSection(cs);
    list = &owner->sys->list;
    tail = list->tail;
    n = ts4_node_pool_alloc_8818F1D8(list->pool);
    if (n != 0)
        n->file = f;
    n->prev = tail;
    n->next = 0;
    list->count++;
    if (list->tail != 0)
        list->tail->next = n;
    else
        list->head = n;
    list->tail = n;
    RtlLeaveCriticalSection(cs);
    ts4_thread_slot_word_exchange_88198CE0(old);
    return 0;
}
