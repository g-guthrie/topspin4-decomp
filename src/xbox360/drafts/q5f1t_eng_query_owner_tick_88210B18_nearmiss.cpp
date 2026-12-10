/* nearmiss: 14 off (perm best 14); loop-2 svc->open virtual call: game loads args before the vtable and uses result temps r10/r9/r8 (mine r7/r6/r5) */
/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): per-frame tick of the query entry manager (eng subsystem, Q5 run F1t).
 * Route: LTCG (/Oc). Spec: work/specs/Q5K/q5f1t_eng_query_owner_tick.json.
 * Entry layout as in src/xbox360/q5s_nmo9_nm_query_entry_ctor.cpp; manager as in the 0x882104C0 draft.
 */
typedef unsigned int u32;
typedef unsigned char u8;

struct EngQtTriple { u32 a, b, c; };
struct EngQtEntry {
    u32 key;            /* +0x00 */
    u8 flag;            /* +0x04 */
    char *name;         /* +0x08 */
    int fc;             /* +0x0C */
    u32 f10;            /* +0x10 */
    EngQtTriple t;      /* +0x14 */
    u32 f20;            /* +0x20 */
    int state;          /* +0x24 */
    u32 f28;            /* +0x28 */
    u32 delay;          /* +0x2C */
    char *s30;          /* +0x30 */
    char *s34;          /* +0x34 */
    u32 f38;            /* +0x38 */
    u8 b3c;             /* +0x3C */
    u32 f40;            /* +0x40 */
};

struct EngQtLock {
    virtual void slot0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};
struct EngQtVec { EngQtEntry **first; EngQtEntry **last; EngQtEntry **end; };
struct EngQtMgr {
    u32 f0;                                      /* +0x0 */
    EngQtVec entries;                            /* +0x4 */
    EngQtLock lock;                              /* +0x10 */
    char pad14[0x30 - 0x14];
    u8 enabled;                                  /* +0x30 */
};

/* Service at lbl_88D41F80; the open request is vtable slot 29 (offset 0x74). */
struct EngQtSvc {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual EngQtTriple open(char *name, u32 a20, EngQtTriple t, u32 a28);
};

struct EngQtHandler {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05();
    virtual void run(EngQtEntry *e);             /* +0x18 */
};
typedef void (*EngQtTrace)(int ev, EngQtEntry *e, int z, EngQtHandler *h);
extern "C" EngQtTrace lbl_88D3E3AC;
/* The service pointer lbl_88D41F80 lies 0x3BD4 bytes after the trace callback; the game addresses both from
 * one base register. */
#define ENG_QT_SVC (*(EngQtSvc **)((char *)&lbl_88D3E3AC + 0x3BD4))

extern "C" void ts4_q_query_882102A8(EngQtEntry *self, u32 arg);
extern "C" void ts4_wait_host_poll_88210318(EngQtEntry *e);
extern "C" void ts4_call_seq_fn_881E1D70_88210D70(EngQtEntry *e);
extern "C" EngQtHandler *ts4_handler_find_best_88198E08(EngQtEntry *e);
extern "C" void ts4_query_owner_cancel_882107D0(EngQtMgr *self, u32 *key, u8 finish);
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);

static inline void eng_qt_run(EngQtEntry *e)
{
    EngQtHandler *h = ts4_handler_find_best_88198E08(e);
    if (h) {
        if (lbl_88D3E3AC) lbl_88D3E3AC(4, e, 0, h);
        h->run(e);
        if (lbl_88D3E3AC) lbl_88D3E3AC(5, e, 0, h);
    }
}

static inline void eng_qt_erase(EngQtVec *v, EngQtEntry **pos)
{
    EngQtEntry **next = pos + 1;
    if (next != v->last)
        fn_88562DC0(pos, next, (u32)((char *)v->last - (char *)next));
    v->last--;
}

/* Swing_DLL.xex 0x88210B18: when enabled and under the manager lock: (1) count down the delay of every
 * state-0x10 entry and send its query when it reaches zero; (2) open every state-2 entry through the service
 * (state 4, result triple stored); (3) poll every entry: a finished one (state 0x40) is completed, run on its
 * best handler and erased, a state-8 entry flagged for cancel is cancelled. */
extern "C" void ts4_query_owner_tick_88210B18(EngQtMgr *m)
{
    EngQtLock *lk;
    EngQtVec *v;
    EngQtEntry **it;
    EngQtEntry **first;
    u32 i;
    int op1_pad0 = 0, op1_pad1 = 0;              /* operand-order pads (add r3,first,i*4) */

    if (!m->enabled)
        return;
    lk = &m->lock;
    lk->Lock();
    v = &m->entries;
    for (it = m->entries.first; it != m->entries.last; ++it) {
        EngQtEntry *e = *it;
        if (e->state == 0x10) {
            if (e->delay != 0)
                e->delay--;
            else
                ts4_q_query_882102A8(e, e->flag);
        }
    }
    for (it = v->first; it != m->entries.last; ++it) {
        EngQtEntry *e = *it;
        if (e->state == 2) {
            e->state = 4;
            {
                EngQtTriple t = ENG_QT_SVC->open(e->name, e->f20, e->t, e->f28);
                u32 a = t.a, b = t.b, c = t.c;
                e->b3c = 0;
                e->t.a = a;
                e->t.b = b;
                e->t.c = c;
            }
        }
    }
    i = 0;
    first = v->first;
    if (i < (u32)(v->last - first)) {
        do {
            EngQtEntry *e = first[i];
            ts4_wait_host_poll_88210318(e);
            if (e->state == 0x40) {
                ts4_call_seq_fn_881E1D70_88210D70(e);
                eng_qt_run(e);
                eng_qt_erase(v, &v->first[i]);
            } else {
                if (e->state == 8 && e->b3c)
                    ts4_query_owner_cancel_882107D0(m, &e->key, 0);
                ++i;
            }
            first = v->first;
        } while (i < (u32)(v->last - first));
    }
    lk->Unlock();
    (void)op1_pad0; (void)op1_pad1;
}
