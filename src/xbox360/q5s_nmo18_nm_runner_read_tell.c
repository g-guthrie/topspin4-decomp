/* Runner side of the worker-thread file object (impl at runner +0; OS handle at impl +0x10, error flag
 * +0x18, position +0x20, read-ahead window [+0x28, +0x28 + +0x30] with offset +0x34, -1 when invalid).
 *   0x88196558 read(runner, buf, n, pos): under the thread-slot word lbl_88D3E3A4; with lbl_88D45978
 *              clear, queue a read request (ts4_if_get_u32_lbl_88D3E3A4_88195EE0), wait (fn_88194028),
 *              take its result word +0x1C and release it; else read directly with fn_8857BD30 (ReadFile
 *              wrapper, no OVERLAPPED), setting the error flag and returning 0 on failure.
 *   0x88196E20 tell(impl): window base + offset when the window is valid, else the stored position.
 * Route: LTCG, /Oc. The direct read keeps its result in a local before the slot-word restore; tell uses
 * one restore-and-return per branch. fn_88196E20 keeps its symbol name (fk2_000.c calls it by name). */
typedef unsigned int u32;
extern void *lbl_88D3E3A4;
extern int lbl_88D45978;
extern void *ts4_thread_slot_word_exchange_88198CE0(void *);
extern void ts4_if_get_u32_lbl_88D3E3A4_88195EE0(void *out, void *rn, void *buf, u32 n, u32 pos, int *g, u32 z);
extern void fn_88194028(void *);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *);
extern int fn_8857BD30(int h, void *buf, u32 n, u32 *nread, void *ov);
typedef struct Q5sNmo18RrImpl {
    u32 f0, f4, f8, fc;
    int h;
    u32 f14;
    int failed;
    u32 f1c;
    u32 pos;
    int f24;
    u32 base;
    u32 f2c;
    u32 len;
    int off;
} Q5sNmo18RrImpl;
typedef struct Q5sNmo18RrReq { u32 f0[7]; u32 result; } Q5sNmo18RrReq;
typedef struct Q5sNmo18RrRunner { Q5sNmo18RrImpl *impl; } Q5sNmo18RrRunner;
static __inline u32 q5s_nmo18_rr_impl_read(Q5sNmo18RrImpl *o, void *buf, u32 n)
{
    u32 nread;
    void *s;
    if (n == 0) return 0;
    s = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    if (!fn_8857BD30(o->h, buf, n, &nread, 0)) {
        o->failed = 1;
        ts4_thread_slot_word_exchange_88198CE0(s);
        return 0;
    }
    {
        u32 r = nread;
        ts4_thread_slot_word_exchange_88198CE0(s);
        return r;
    }
}
u32 ts4_tf_runner_read_88196558(Q5sNmo18RrRunner *rn, void *buf, u32 n, u32 pos)
{
    void *saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    int t = lbl_88D45978;
    u32 r;
    if (t == 0) {
        Q5sNmo18RrReq *out;
        int g = t;
        ts4_if_get_u32_lbl_88D3E3A4_88195EE0(&out, rn, buf, n, pos, &g, 0);
        fn_88194028(&out);
        r = out->result;
        ts4_if_atomic_interlocked_dec_881876D0(out);
    } else {
        r = q5s_nmo18_rr_impl_read(rn->impl, buf, n);
    }
    ts4_thread_slot_word_exchange_88198CE0(saved);
    return r;
}
u32 fn_88196E20(Q5sNmo18RrImpl *o)
{
    void *s = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    if (o->f24 != 0 && o->off != -1) {
        u32 r = o->base + o->off;
        ts4_thread_slot_word_exchange_88198CE0(s);
        return r;
    } else {
        u32 r = o->pos;
        ts4_thread_slot_word_exchange_88198CE0(s);
        return r;
    }
}
