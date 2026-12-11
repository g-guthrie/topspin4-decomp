/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - pub: lazily created service lookups.
 * Byte-matched with tools/fn_check.py. Replaces the equivalence-tier copies
 * ts4_get_service_9b6e0efe_888EC548 (eq_q5_gameplay_service.c) and
 * ts4_get_service_ad0c7318_888EC5F8 (q5h3_service.c). */
#include "ga3_types.h"
typedef unsigned int u32;

/* Null 12-byte handle {0, 0xFFFFF, 0} passed by value to the hash find. */
typedef struct Q5f2lHandle12 { u32 node, offset, extra; } Q5f2lHandle12;
typedef struct Q5f2lService Q5f2lService;
typedef struct Q5f2lServiceVt {
    void *s00[19];
    Q5f2lService *(*resolve)(Q5f2lService *self, u32 arg); /* +0x4c */
} Q5f2lServiceVt;
struct Q5f2lService { Q5f2lServiceVt *vt; };
/* Hash-table record: the lazily created service is at +0x0c. */
typedef struct Q5f2lServiceRec { u32 w00, w04, w08; Q5f2lService *service; /* +0x0c */ } Q5f2lServiceRec;
typedef struct Q5f2lGameCtx { char p000[0x2bc]; void *factory; /* +0x2bc */ } Q5f2lGameCtx;
extern void *lbl_88D458F0;
extern Q5f2lGameCtx *lbl_88D45B1C;
extern Q5f2lServiceRec *ts4_hash_find_881AB900(void *table, struct Ga3Id hash, Q5f2lHandle12 h);
/* Creates rec->service when it is still null (the callee re-checks +0x0c itself). */
extern void fn_8892F038(Q5f2lServiceRec *rec, u32 a, void *factory, u32 b, u32 c, u32 d);

/* Find record `hash` in the global table, create its service if needed, and return the service's
 * resolve(0) (virtual slot +0x4c), or 0 when there is still no service.
 * The result is preset to 0 AFTER the find call: that puts the zero in r30, shared with the null
 * handle built before the call (`li r30,0 ... mr r3,r30`). */
#define Q5F2L_GET_SERVICE(hash)                                               \
    struct Ga3Id id;                                                          \
    Q5f2lHandle12 h;                                                          \
    Q5f2lServiceRec *rec;                                                     \
    Q5f2lService *r;                                                          \
    Q5f2lService *svc;                                                        \
    id.value = (hash);                                                        \
    h.node = 0;                                                               \
    h.offset = 0xFFFFF;                                                       \
    h.extra = 0;                                                              \
    rec = ts4_hash_find_881AB900(lbl_88D458F0, id, h);                        \
    r = 0;                                                                    \
    if (!rec->service)                                                        \
        fn_8892F038(rec, 0, lbl_88D45B1C->factory, 0, 0, 0);                  \
    svc = rec->service;                                                       \
    if (svc)                                                                  \
        r = svc->vt->resolve(svc, 0);                                         \
    return r

/* Swing_DLL.xex 0x888EC548: service of record 0x9B6E0EFE. Callers use the fn_ name. */
Q5f2lService *fn_888EC548(void)
{
    Q5F2L_GET_SERVICE(0x9B6E0EFEu);
}

/* Swing_DLL.xex 0x888EC5F8: service of record 0xAD0C7318. Callers use the fn_ name. */
Q5f2lService *fn_888EC5F8(void)
{
    Q5F2L_GET_SERVICE(0xAD0C7318u);
}
