// DRAFT nmo30: fn_881D1350 (script handler: text of arg 0 -> ref slot of the target object), far (113 off, size 0x204 vs 0x1f0).
// Check: TS4_LTCG_SCRATCH=work/q5/tmp_nm TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
//   src/xbox360/drafts/q5s_nmo30_881D1350_nearmiss.cpp ts4_text_target_set_881D1350=0x881D1350 --flags "/Oc"
// Structure is right (conditional C++ temporaries with r31 flags 1/2, `mr r4,r3` copy from the helper's return,
// counted ref with fallback lbl_88D41FC4->+0x6c->+0x50 via ts4_counted_ptr_assign_881C38D0, globals swap/restore,
// inline string release). Blockers: (1) frame 0xb0 vs 0xa0: target packs the else temp and the ref into 0x50 and
// the then temp and the fallback ref temp into 0x58 (text at 0x54, saved globals at 0x60); MSVC here gives every
// object its own slot. Tried: manual flags in a block scope, C++ temporaries, ref / text through __forceinline
// helpers returning by value (no packing). (2) target keeps arg count in r10 across the type test (mine reloads
// +0x384) and loads g_ts4_default_script_value into r8. (3) the final ref release has no null test in target
// (dereferenced r.p before), check after (1) is fixed.
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" long _InterlockedIncrement(volatile long *value);
extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
#endif
struct Q5sNmo30TtVal { int type; u32 reserved; double value; u8 payload[0x28]; };
struct Q5sNmo30TtArgs { u8 reserved[0x380]; Q5sNmo30TtVal *items; u32 count; };
struct Q5sNmo30TtCounted { u32 f0; long refs; u8 pad8[0x50]; void *slot_key; /* +0x58 */ };
struct Q5sNmo30TtSelf { u32 f0; Q5sNmo30TtCounted *target; u8 pad8[8]; Q5sNmo30TtArgs *args; /* +0x10 */ };
struct Q5sNmo30TtSaved { u32 f0; u32 f4; u32 f8; float fc; };
struct Q5sNmo30TtSub { u8 pad[0x50]; Q5sNmo30TtCounted *def; };
struct Q5sNmo30TtGlobals { u8 pad[0x6c]; Q5sNmo30TtSub *sub; u8 pad70[0x3c]; u32 fac; u32 fb0; u32 fb4; float fb8; };
struct Q5sNmo30TtMgr;
struct Q5sNmo30TtMgrVt { void *m0; void *m4; void (*free)(Q5sNmo30TtMgr *m, void *hdr); };
struct Q5sNmo30TtMgr { Q5sNmo30TtMgrVt *vt; };
struct Q5sNmo30TtHdr { Q5sNmo30TtMgr *mgr; int len; int alloc; long refs; };
extern "C" Q5sNmo30TtVal *g_ts4_default_script_value;
extern "C" Q5sNmo30TtGlobals *lbl_88D41FC4;
extern "C" const char lbl_880C1320[];
extern "C" char **fn_8818EB10(char **out, void *src);
extern "C" char **ts4_assign_text_from_c_string(char **out, const char *s);
extern "C" void ts4_call_seq_u32_off0_8819AD80(char **p);
extern "C" void ts4_counted_ptr_assign_881C38D0(Q5sNmo30TtCounted **dst, Q5sNmo30TtCounted **src);
extern "C" void ts4_if_atomic_interlocked_dec_881876D0(Q5sNmo30TtCounted *p);
extern "C" Q5sNmo30TtSaved *ts4_globals_swap_b_881E3E50(Q5sNmo30TtSaved *out, Q5sNmo30TtSelf *src);
extern "C" void *ts4_refslot_get_or_create_881CECD0(void *key);
extern "C" void fn_881C31D0(void *slot, char **text, int flags);

struct Q5sNmo30TtStr {
    char *p;
    Q5sNmo30TtStr() {}
    ~Q5sNmo30TtStr() { ts4_call_seq_u32_off0_8819AD80(&p); }
};
static inline char **q5s_nmo30_tt_copy(const Q5sNmo30TtStr &t, void *src) { return fn_8818EB10((char **)&t.p, src); }
static inline char **q5s_nmo30_tt_assign(const Q5sNmo30TtStr &t, const char *s) { return ts4_assign_text_from_c_string((char **)&t.p, s); }
struct Q5sNmo30TtText {
    char *p;
    Q5sNmo30TtText(char **o) { fn_8818EB10(&p, o); }
    ~Q5sNmo30TtText() {
        Q5sNmo30TtHdr *h = (Q5sNmo30TtHdr *)(p - 0x10);
        if (_InterlockedDecrement(&h->refs) == 0)
            h->mgr->vt->free(h->mgr, h);
    }
};
struct Q5sNmo30TtRef {
    Q5sNmo30TtCounted *p;
    Q5sNmo30TtRef(Q5sNmo30TtCounted *q) : p(q) { if (p) _InterlockedIncrement(&p->refs); }
    ~Q5sNmo30TtRef() { if (p) ts4_if_atomic_interlocked_dec_881876D0(p); }
    Q5sNmo30TtRef &operator=(const Q5sNmo30TtRef &o) { ts4_counted_ptr_assign_881C38D0(&p, (Q5sNmo30TtCounted **)&o.p); return *this; }
};

static inline Q5sNmo30TtVal *q5s_nmo30_tt_arg0(Q5sNmo30TtArgs *a)
{
    if (a->count != 0)
        return &a->items[0];
    return g_ts4_default_script_value;
}

extern "C" int ts4_text_target_set_881D1350(Q5sNmo30TtSelf *self)
{
    Q5sNmo30TtGlobals *g = lbl_88D41FC4;
    Q5sNmo30TtText text(q5s_nmo30_tt_arg0(self->args)->type == 2
                            ? q5s_nmo30_tt_copy(Q5sNmo30TtStr(), q5s_nmo30_tt_arg0(self->args)->payload)
                            : q5s_nmo30_tt_assign(Q5sNmo30TtStr(), lbl_880C1320));
    Q5sNmo30TtRef r(self->target);
    if (r.p == 0)
        r = Q5sNmo30TtRef(g->sub->def);
    Q5sNmo30TtSaved s;
    ts4_globals_swap_b_881E3E50(&s, self);
    fn_881C31D0(ts4_refslot_get_or_create_881CECD0(r.p->slot_key), &text.p, 0);
    {
        Q5sNmo30TtGlobals *g2 = lbl_88D41FC4;
        g2->fb8 = s.fc;
        g2->fb4 = s.f8;
        g2->fac = s.f4;
        g2->fb0 = s.f0;
    }
    return 0;
}
