/* 0x88196D68: runner-side seek of the worker-thread file implementation (called directly by
 * ts4_tf_start_88193748 when lbl_88D45978 is set). Under the thread-slot word lbl_88D3E3A4 it first moves
 * the read-ahead window (+0x34 offset into the buffered range [+0x28, +0x28 + +0x30]) or, outside that
 * range, invalidates it and records the position (+0x20); then seeks the OS handle (+0x10) with
 * fn_8857BA40(h, pos, 0, 0), records the position and calls fn_8857BE98(h). A zero result from that call
 * takes an early return; that test is what keeps the target's otherwise dead `cmpwi r3,0`.
 * Name kept as fn_88196D68 because q5s_nmo18_nm_tp_runner_fwd.c already references it by that symbol.
 * Route: LTCG, /Oc. */
typedef unsigned int u32;
extern void *lbl_88D3E3A4;
extern void *ts4_thread_slot_word_exchange_88198CE0(void *);
extern u32 fn_8857BA40(int h, u32, u32, u32);
extern int fn_8857BE98(int h);
typedef struct Q5sNmo18SkImpl {
    u32 f0, f4, f8, fc;
    int h;
    u32 f14, f18, f1c;
    u32 pos;
    int f24;
    u32 base;
    u32 f2c;
    u32 len;
    int off;
} Q5sNmo18SkImpl;
static __inline void q5s_nmo18_sk_set(Q5sNmo18SkImpl *o, u32 a)
{
    void *s = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    if (o->f24 != 0 && o->off != -1) {
        if (a >= o->base && a <= o->len + o->base) {
            o->off = a - o->base;
            ts4_thread_slot_word_exchange_88198CE0(s);
            return;
        }
        o->off = -1;
    }
    o->pos = a;
    ts4_thread_slot_word_exchange_88198CE0(s);
}
void fn_88196D68(Q5sNmo18SkImpl *o, u32 a)
{
    void *saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    q5s_nmo18_sk_set(o, a);
    fn_8857BA40(o->h, a, 0, 0);
    o->pos = a;
    if (fn_8857BE98(o->h) == 0) { ts4_thread_slot_word_exchange_88198CE0(saved); return; }
    ts4_thread_slot_word_exchange_88198CE0(saved);
}
