/* Input/IO: save-device job launcher with a 0x2A-byte title (Swing_DLL.xex 0x888874E8).
 * Sister of ts4_start_job_with_two_names_888872B8: clears the 0x134-byte job record, stores
 * the title at +0x108, then hands a 0x1C-byte node to a new "PamThread" worker. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memset(void *p, int c, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
#else
#include <string.h>
#endif

extern char lbl_880DEF64[];   /* "PamThread" */
extern char lbl_88D3EB60[];   /* thread table, 25 x 0x208 */
extern void *lbl_88D45B38;

void ts4_tsu_cleanup_end(void *p);
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a, u32 b);
void ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
int ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *arg, void *name, u32 stack);
u32 ts4_if_call_seq_u32_off10_888873E8(u32 a0);
void ts4_copy_bytes(void *dst, const void *src, u32 n);
int ts4_enumerate_content_result_888876F0(void *t);
void *ts4_pad_record_find_88614938(void *a, int b);
extern struct Q5sJobEngine { char pad[0x234]; void *modules; } *lbl_88D45B1C;

typedef struct Q5sJobSlot { u32 h; int v; char pad[0x200]; } Q5sJobSlot;
typedef struct Q5sJobSvc { char pad[0x1c]; int pad_index; int f20; char pad24[0x20]; int h44; long node48; } Q5sJobSvc;
typedef struct Q5sJobOut { char pad[8]; u8 b8; } Q5sJobOut;
typedef struct Q5sJobNode {
    Q5sJobSvc *svc;     /* +0x00 */
    Q5sJobOut *out;     /* +0x04 */
    void *job;          /* +0x08 */
    char *label;        /* +0x0C svc+0x4D */
    int one;            /* +0x10 */
    int f20;            /* +0x14 svc->f20 */
    int zero;           /* +0x18 */
} Q5sJobNode;

/* 0x888874E8 (0x128) */
void ts4_start_job_with_title_888874E8(Q5sJobSvc *s, Q5sJobOut *o, void *j, const char *title)
{
    Q5sJobNode *node;
    void *m;
    int h;
    int f20 = s->f20;
    char *label = (char *)s + 0x4d;
    char buf[0x80];
    ts4_copy_bytes(buf, title, 0x2b);
    memset(j, 0, 0x134);
    memcpy((char *)j + 0x108, buf, 0x2a);
    if (s->node48) ts4_tsu_cleanup_end((void *)s->node48);
    m = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x1c, 4, 0, 2);
    if (m) {
        ((Q5sJobNode *)m)->svc = s;
        node = (Q5sJobNode *)m;
        node->out = o;
    } else {
        node = 0;
    }
    s->node48 = (long)node;
    node->job = j;
    node->label = label;
    node->one = 1;
    node->f20 = f20;
    node->zero = 0;
    o->b8 = 0;
    h = s->h44;
    if (h != 0) {
        Q5sJobSlot *e = (Q5sJobSlot *)lbl_88D3EB60;
        do {
            if ((u32)h == e->h) { e->h = 0; e->v = 0; break; }
            e++;
        } while (e != (Q5sJobSlot *)(lbl_88D3EB60 + 0x32c8));
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
    }
    s->h44 = ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_if_call_seq_u32_off10_888873E8, node, lbl_880DEF64, 0x20000);
}

/* ---- enumerate-content launcher ---- */
typedef struct Q5sJobRes { u32 code; u32 value; u8 done; } Q5sJobRes;
typedef struct Q5sJobPadRec { char pad[0x1c]; u32 enum_h; } Q5sJobPadRec;
typedef struct Q5sEnumNode {
    Q5sJobSvc *svc;     /* +0x00 */
    Q5sJobRes *out;     /* +0x04 */
    void *buf;          /* +0x08 */
    int count;          /* +0x0C 0x32 */
    int one;            /* +0x10 */
    int f20;            /* +0x14 svc->f20 */
} Q5sEnumNode;

/* 0x888877F8 (0x130): with no enumerator in the signed-in pad's record report {0, 0, done};
 * otherwise start a "PamThread" worker on ts4_enumerate_content_result_888876F0 (50 entries). */
void ts4_start_enumerate_888877F8(Q5sJobSvc *s, Q5sJobRes *o, void *buf)
{
    Q5sEnumNode *node;
    void *m;
    int h;
    int f20;
    Q5sJobPadRec *r = (Q5sJobPadRec *)ts4_pad_record_find_88614938(lbl_88D45B1C->modules, s->pad_index);
    if (!r->enum_h) {
        o->code = 0;
        o->value = 0;
        o->done = 1;
        return;
    }
    f20 = s->f20;
    if (s->node48) ts4_tsu_cleanup_end((void *)s->node48);
    m = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x18, 4, 0, 2);
    if (m) {
        ((Q5sEnumNode *)m)->svc = s;
        node = (Q5sEnumNode *)m;
        node->out = o;
    } else {
        node = 0;
    }
    s->node48 = (long)node;
    node->buf = buf;
    node->f20 = f20;
    node->count = 0x32;
    node->one = 1;
    o->done = 0;
    h = s->h44;
    if (h != 0) {
        Q5sJobSlot *e = (Q5sJobSlot *)lbl_88D3EB60;
        do {
            if ((u32)h == e->h) { e->h = 0; e->v = 0; break; }
            e++;
        } while (e != (Q5sJobSlot *)(lbl_88D3EB60 + 0x32c8));
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
    }
    s->h44 = ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_enumerate_content_result_888876F0, node, lbl_880DEF64, 0x20000);
}
