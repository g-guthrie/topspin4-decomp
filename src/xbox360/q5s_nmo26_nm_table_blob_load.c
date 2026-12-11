/* ts4_table_blob_load_88206D48: (re)load a table blob from a stream. Swaps the thread slot word,
 * frees the previous blob, copies the name, reads stream->size() bytes into a
 * new dispatch2 block (req {1000, 0}), logs lbl_880E9CA0 with the name on a
 * short read, then points recs/n2/tab/tail into the blob; the name is a
 * callee-released string passed by address.
 * Levers: ts4_log_format_881E4EC0's source (cw8_core_d.c) as --context gives
 * the 0xB0 frame; the walk is `cnt = *p++; recs = p; p += cnt * 12;
 * n2 = *p++` with self->n2 re-read for the tail (lwzux + clrrwi copy).
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_table_blob_load_88206D48=0x88206D48 --flags "/Oc" --context src/xbox360/cw8_core_d.c
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef struct Q5sNmo26LbStr { char *p; } Q5sNmo26LbStr;
typedef struct Q5sNmo26LbStream Q5sNmo26LbStream;
typedef struct Q5sNmo26LbStreamVt {
    void *s[9];
    u32 (*size)(Q5sNmo26LbStream *s);                                    /* +0x24 */
    u32 (*read)(Q5sNmo26LbStream *s, void *dst, u32 n, u32 off);          /* +0x28 */
} Q5sNmo26LbStreamVt;
struct Q5sNmo26LbStream { Q5sNmo26LbStreamVt *vt; };
typedef struct Q5sNmo26LbRec { u32 v[12]; } Q5sNmo26LbRec;
typedef struct Q5sNmo26LbBlob { u32 count; Q5sNmo26LbRec recs[1]; } Q5sNmo26LbBlob;
typedef struct Q5sNmo26LbObj {
    void *vt;
    u32 f4;
    Q5sNmo26LbStr name;          /* +0x08 */
    Q5sNmo26LbBlob *blob;        /* +0x0C */
    Q5sNmo26LbRec *recs;         /* +0x10 */
    u32 n2;                      /* +0x14 */
    u32 *tab;                    /* +0x18 */
    void *tail;                  /* +0x1C */
} Q5sNmo26LbObj;
extern void *ts4_thread_slot_word_exchange_88198CE0(void *v);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo26LbStr *dst, const Q5sNmo26LbStr *src);
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
extern void ts4_log_format_881E4EC0(const char *fmt, ...);
extern const char lbl_880E9CA0[];

u32 ts4_table_blob_load_88206D48(Q5sNmo26LbObj *self, Q5sNmo26LbStream *st, const Q5sNmo26LbStr *name, void *slot)
{
    void *old = ts4_thread_slot_word_exchange_88198CE0(slot);
    u32 n;
    if (self->blob)
        ts4_handler_run_node_881992A8(0, self->blob);
    ts4_if_call_seq_u32_off0_8819B0C8(&self->name, name);
    n = st->vt->size(st);
    {
        u32 req[2];
        req[0] = 1000;
        req[1] = 0;
        self->blob = (Q5sNmo26LbBlob *)ts4_dispatch2_88199068(0, n, req);
    }
    if (st->vt->read(st, self->blob, n, 0) != n)
        ts4_log_format_881E4EC0(lbl_880E9CA0, name->p);
    {
        u32 *p = (u32 *)self->blob;
        u32 cnt = *p++;
        self->recs = (Q5sNmo26LbRec *)p;
        p += cnt * 12;
        self->n2 = *p++;
        self->tab = p;
        self->tail = p + (self->n2 + 1);
    }
    ts4_thread_slot_word_exchange_88198CE0(old);
    ts4_str_release(name->p);
    return 1;
}
