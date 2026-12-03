/* DRAFT nmo30: fn_881DA660 (singleton pool getter + thread-slot guard), 7 instructions off.
 * Check: TS4_LTCG_SCRATCH=work/q5/tmp_nm TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py \
 *   src/xbox360/drafts/q5s_nmo30_881DA660_nearmiss.c fn_881DA660=0x881DA660 --flags "/Oc"
 * Keep the name fn_881DA660 (t1_000.c, q5s_nmo29_nm_pool_entry_release.c call it by that name).
 * Remaining: (1) r26/r27 swap: target puts the lis of lbl_88D41F98 in r27 and the saved exchange result in r26.
 *   (2) In the inlined guard ctor, target schedules `lis r11 (lbl_88D459B4)` before the second `stb r30,0x54(r1)`.
 * Tried without change: global pointer local (AW), lever N on saved, key local, r=p before store,
 *   old declared first. Worse: CW member test in guard (l3), early return `if (g) return g;` (10 off),
 *   allocation in a forceinline helper (10 off). Needed: __forceinline on pl_init and guard, return a local r.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30PlGuarded { u8 pad[0x6c]; u32 slots; } Q5sNmo30PlGuarded;
typedef struct Q5sNmo30PlGuard { Q5sNmo30PlGuarded *obj; u8 saved; } Q5sNmo30PlGuard;
typedef struct Q5sNmo30PlRec { u8 pad[1]; u8 flag; } Q5sNmo30PlRec;
typedef struct Q5sNmo30Pool { u32 f00, f04, f08, f0c, f10; u32 f14; } Q5sNmo30Pool;
extern Q5sNmo30Pool *lbl_88D41F98;
extern Q5sNmo30PlGuarded *lbl_88D41FC0;
extern void *lbl_88D459B4;
extern char lbl_880C1320[];
extern void *ts4_thread_slot_word_exchange_88198CE0(void *p);
extern Q5sNmo30PlGuard *ts4_guard_ctor_881E3930(Q5sNmo30PlGuard *self, Q5sNmo30PlGuarded *obj);
extern void ts4_guard_dtor_881E3988(Q5sNmo30PlGuard *self);
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
extern u32 ts4_input_thread_slot_data_88883CD0(void *key);
extern void fn_881DAA70(Q5sNmo30Pool *p, u32 n);
extern void fn_881DAC88(Q5sNmo30Pool *p);
extern u32 fn_881DAFA8(Q5sNmo30Pool *p, const char *name, u32 z);

static void q5s_nmo30_pl_set(Q5sNmo30PlRec *r, u8 v) { r->flag = v; }

static __forceinline Q5sNmo30PlGuard *q5s_nmo30_pl_guard(Q5sNmo30PlGuard *self, Q5sNmo30PlGuarded *obj)
{
    self->obj = obj;
    self->saved = 0;
    if (obj != 0) {
        u32 off;
        self->saved = 0;
        off = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4) + 0x18;
        q5s_nmo30_pl_set((Q5sNmo30PlRec *)(obj->slots + off), 0);
    }
    return self;
}

static __forceinline void q5s_nmo30_pl_init(Q5sNmo30Pool *p)
{
    void *old;
    Q5sNmo30PlGuard g;
    p->f00 = 0;
    p->f04 = 0;
    p->f08 = 0;
    p->f0c = 0;
    p->f10 = 0;
    old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D41FC0);
    q5s_nmo30_pl_guard(&g, lbl_88D41FC0);
    fn_881DAA70(p, 0x20);
    fn_881DAC88(p);
    p->f14 = fn_881DAFA8(p, lbl_880C1320, 0);
    ts4_guard_dtor_881E3988(&g);
    ts4_thread_slot_word_exchange_88198CE0(old);
}

Q5sNmo30Pool *fn_881DA660(void)
{
    Q5sNmo30Pool *r = lbl_88D41F98;
    if (r == 0) {
        void *old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D41FC0);
        Q5sNmo30PlGuard g;
        u32 req[2];
        Q5sNmo30Pool *p;
        ts4_guard_ctor_881E3930(&g, lbl_88D41FC0);
        req[0] = 1000;
        req[1] = 0;
        p = (Q5sNmo30Pool *)ts4_dispatch2_88199068(0, 0x18, req);
        if (p != 0)
            q5s_nmo30_pl_init(p);
        else
            p = 0;
        lbl_88D41F98 = p;
        ts4_guard_dtor_881E3988(&g);
        ts4_thread_slot_word_exchange_88198CE0(old);
        r = p;
    }
    return r;
}
