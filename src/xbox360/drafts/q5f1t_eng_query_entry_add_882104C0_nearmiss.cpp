/* nearmiss: 72 off by count = 2 extra instructions (they shift the tail) + the re-arm store block order (perm not run); blockers:
 * (1) the ctor 0x882101A8 (q5s_nmo9_nm_query_entry_ctor.cpp) declares a `u32 unused` 9th argument; the game
 *     leaves that stack slot (0x5C) unwritten, so the real signature has no value there (an empty class by
 *     value, or the 12-byte triple is aligned to an even slot). Any u32 passed costs lwz/li + stw. A literal 0
 *     also breaks the register order (the create flag drops from r26 to r23); an uninitialized local keeps it.
 * (2) the kind-0x10 re-arm block: the game stores f24, fc, key, f2c, t (3 loads then 3 stores), f20, f28 in
 *     source order; the compiler here hoists the register-valued stores (fc before f24; f20/f28 before t).
 *     Memberwise t, a local copy of tt, an inline Rearm() member, 32-bit bitfields: no change. The ctor's
 *     solver hit the same reorder and used a volatile view, which this lane's rules forbid.
 * Levers that did work: drop me_ts4_vector_grow_append_scalar4_88174A38.c from the context (with its body the
 * compiler proves the pushed value is unchanged and drops the reload of r31 after the grow call); the push
 * helper copies the grown value back only on the grow path; flags(/Ob1) on clone_byte_with_object_context.c.
 * Check: fn_check_ltcg --flags /Oc, contexts fk5_000.c, flags(/Ob1):q5s_cont_r8_thread_slot_exchange.c,
 * flags(/Ob1):clone_byte_with_object_context.c, cl2_e.c, q5s_nmo9_nm_query_entry_ctor.cpp,
 * flags(/Ob1):fam5_nm6_000.c, pp1_pool_primer.c. */
/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): add or refresh a query entry of the entry manager
 * (eng subsystem, Q5 run F1t). Route: LTCG (/Oc). Spec: work/specs/Q5K/q5f1t_eng_query_entry_add.json.
 * The entry class is the one of src/xbox360/q5s_nmo9_nm_query_entry_ctor.cpp (0x882101A8).
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sNmo9QeStr;
extern "C" void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo9QeStr *dst, const Q5sNmo9QeStr *src);
struct Q5sNmo9QeStr {
    char *p;
    Q5sNmo9QeStr &operator=(const Q5sNmo9QeStr &s) { ts4_if_call_seq_u32_off0_8819B0C8(this, &s); return *this; }
};
struct Q5sNmo9QeTriple { u32 a, b, c; };
static __forceinline bool eng_qe_null(const Q5sNmo9QeTriple *h) { return h->a == 0 || h->b == 0xfffff; }
struct Q5sNmo9QeObj {
    u32 key;            /* +0x00 */
    u8 flag;            /* +0x04 */
    Q5sNmo9QeStr name;  /* +0x08 */
    int fc;             /* +0x0C */
    u32 f10;            /* +0x10 */
    Q5sNmo9QeTriple t;  /* +0x14 */
    u32 f20;            /* +0x20 */
    u32 f24;            /* +0x24 */
    u32 f28;            /* +0x28 */
    u32 f2c;            /* +0x2C */
    Q5sNmo9QeStr s30;   /* +0x30 */
    Q5sNmo9QeStr s34;   /* +0x34 */
    u32 f38;            /* +0x38 */
    u8 b3c;             /* +0x3C */
    u32 f40;            /* +0x40 */
    Q5sNmo9QeObj(const u32 &k, const Q5sNmo9QeStr &n, u32 c, const u32 &a10, u32 a38, const Q5sNmo9QeStr &a30,
                 const Q5sNmo9QeStr &a34, u8 fl, u32 unused, Q5sNmo9QeTriple tt, u32 a20, u32 a28);
};

struct EngQeLock {
    virtual void slot0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};
struct EngQeVec { Q5sNmo9QeObj **first; Q5sNmo9QeObj **last; Q5sNmo9QeObj **end; };
struct EngQeMgr {
    u32 f0;                                      /* +0x0 */
    EngQeVec entries;                            /* +0x4 */
    EngQeLock lock;                              /* +0x10 */
};

extern "C" void *lbl_88D41FC0;
extern "C" const u8 lbl_880C9599[];
extern "C" Q5sNmo9QeObj *ts4_loop_call_seq_u32_off8_88210738(EngQeMgr *m, const Q5sNmo9QeStr *name, u32 kind);
extern "C" void *ts4_thread_slot_word_exchange_88198CE0(void *);
extern "C" void ts4_clone_byte_with_object_context(void *wrapper, const u8 *value);
extern "C" void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
extern "C" void ts4_vector_grow_append_scalar4_88174A38(EngQeVec *v, Q5sNmo9QeObj **pos, Q5sNmo9QeObj **val);

struct EngQeTag { u32 a, b; };
inline void *operator new(u32 size, const EngQeTag &tag) { return ts4_dispatch2_88199068(0, size, (void *)&tag); }
inline void operator delete(void *, const EngQeTag &) {}

static inline void eng_qe_push(EngQeVec *v, Q5sNmo9QeObj *&e)
{
    Q5sNmo9QeObj *val = e;
    Q5sNmo9QeObj **last = v->last;
    if (last != v->end) {
        if (last) *last = val;
        v->last++;
    } else {
        ts4_vector_grow_append_scalar4_88174A38(v, last, &val);
        e = val;
    }
}

/* Swing_DLL.xex 0x882104C0: under the manager lock, look the name up as kind 0xE, then as kind 0x10. A kind
 * 0xE hit only clears state 2 when the new state is 0; a kind 0x10 hit is re-armed in place. With no hit a new
 * 0x44-byte entry is built and appended; otherwise the found entry takes the new strings and the larger of
 * its and the new state / stamp. */
extern "C" Q5sNmo9QeObj *ts4_query_entry_add_882104C0(EngQeMgr *m, const u32 &k, const Q5sNmo9QeStr &n, int c,
        const u32 &a10, u32 a38, const Q5sNmo9QeStr &a30, const Q5sNmo9QeStr &a34, u32 a20, u8 fl,
        Q5sNmo9QeTriple tt, u32 a28, u32 a2c)
{
    EngQeLock *lk = &m->lock;
    bool create;
    Q5sNmo9QeObj *e;

    lk->Lock();
    create = false;
    e = ts4_loop_call_seq_u32_off8_88210738(m, &n, 0xE);
    if (e) {
        if (e->fc == 2 && c == 0)
            e->fc = 0;
    } else {
        e = ts4_loop_call_seq_u32_off8_88210738(m, &n, 0x10);
        if (e) {
            e->f24 = 8;
            e->fc = c;
            e->key = a10;
            e->f2c = a2c;
            e->t = tt;
            e->f20 = a20;
            e->f28 = a28;
        } else {
            create = true;
        }
    }
    if (create) {
        void *old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D41FC0);
        if (!eng_qe_null(&tt))
            ts4_clone_byte_with_object_context(&tt, lbl_880C9599);
        EngQeTag tag;
        u32 unused;                              /* slot 9 of the ctor call: the game stores nothing there */
        tag.a = 1000;
        tag.b = 0;
        e = new (tag) Q5sNmo9QeObj(k, n, c, a10, a38, a30, a34, fl, unused, tt, a20, a28);
        e->f2c = a2c;
        eng_qe_push(&m->entries, e);
        ts4_thread_slot_word_exchange_88198CE0(old);
    } else if (e) {
        e->f38 = a38;
        e->s34 = a34;
        e->s30 = a30;
        if (c >= e->fc)
            e->fc = c;
        if (a2c >= e->f2c)
            e->f2c = a2c;
    }
    lk->Unlock();
    return e;
}
