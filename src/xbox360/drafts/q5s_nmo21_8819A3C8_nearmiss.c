/* NEAR-MISS (nmo21): fn_8819A3C8 string-data Reallocate with bucketed pool (0x118).
 * Twin: fn_8819A820 (same source shape) is 23 off.
 * State: 22 differing instructions, all REG (saved-register numbering); size, control
 *   flow and relocs match.
 * Target regs: m r29, d r30, n r31, cs r28, old r25, size r27, b r26.
 * This source: m r31, n r29, old r27, size r26, b r25.
 * Check: TS4_LTCG_SCRATCH=work/q5/tmp_nm python3 tools/fn_check_ltcg.py \
 *   src/xbox360/drafts/q5s_nmo21_8819A3C8_nearmiss.c fn_8819A3C8=0x8819A3C8 --flags /Oc
 * Tried (no improvement):
 *   - tools/regalloc_mutate.py search: 356 candidates, best 22 (baseline).
 *   - Shared copy helper (inline clone): 33 off.
 *   - Shared tail via if/else with one exchange+return: 0x120, 51 off.
 *   - size expression inlined into memcpy arg: 62 off.
 *   - big-first branch order (alloc >= 0x200 first): 55 off.
 *   - alloc read into a local: 22 off.
 *   - C++ member Q5sNmo21SrMgr::reallocate with virtual allocate: 22 off.
 *   - /O1, /Os: 0x104, 53 off.
 *   - RAII slot guard struct (ctor exchange, dtor restore), C++ member: 33 off.
 * Next ideas: vary parameter use order (n/cs used before d), or the original
 *   string template shape.
 */
typedef unsigned int u32;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sNmo21SrData { void *mgr; int len; int alloc; int refs; } Q5sNmo21SrData;
typedef struct Q5sNmo21SrMgr Q5sNmo21SrMgr;
typedef struct Q5sNmo21SrMgrVt {
    void *f0;
    Q5sNmo21SrData *(*allocate)(Q5sNmo21SrMgr *m, int n, int cs);
} Q5sNmo21SrMgrVt;
typedef struct Q5sNmo21SrBucket { char b[0x38]; } Q5sNmo21SrBucket;
struct Q5sNmo21SrMgr { const Q5sNmo21SrMgrVt *vt; char pad[0x18]; u32 slot; Q5sNmo21SrBucket buckets[32]; };
extern u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
extern void ts4_if_get_RtlEnterCriticalSection_8818A4C8(Q5sNmo21SrBucket *b, void *p);
extern void ts4_handler_run_node_881992A8(u32 zero, void *ptr);
Q5sNmo21SrData *fn_8819A3C8(Q5sNmo21SrMgr *m, Q5sNmo21SrData *d, int n, int cs)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0(m->slot);
    int size = d->len * cs + (int)sizeof(Q5sNmo21SrData);
    Q5sNmo21SrData *nd;
    int keep;
    if (d->alloc < 0x200) {
        int b = d->alloc / 16;
        if (n <= b * 16 + 15) {
            ts4_thread_slot_word_exchange_88198CE0(old);
            return d;
        }
        nd = m->vt->allocate(m, n, cs);
        keep = nd->alloc;
        memcpy(nd, d, size);
        nd->alloc = keep;
        ts4_if_get_RtlEnterCriticalSection_8818A4C8(&m->buckets[b], d);
        ts4_thread_slot_word_exchange_88198CE0(old);
        return nd;
    }
    nd = m->vt->allocate(m, n, cs);
    keep = nd->alloc;
    memcpy(nd, d, size);
    nd->alloc = keep;
    ts4_handler_run_node_881992A8(0, d);
    ts4_thread_slot_word_exchange_88198CE0(old);
    return nd;
}
