/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - pub: bind two named services from a handle record.
 * Byte-matched with tools/fn_check.py (/Oc). Replaces the equivalence-tier copy
 * ts4_bind_services_888E6C78 in eq_q5_gameplay_small_d.c. */
typedef unsigned int u32;

typedef struct Q5f2lHandle { u32 node; u32 offset; u32 extra; } Q5f2lHandle;
typedef struct Q5f2lSvcRec { char pad[0x1c]; u32 svc_a; u32 svc_b; } Q5f2lSvcRec;
typedef struct Q5f2lSvcUser { char pad[0x28]; void *svc_a; void *svc_b; } Q5f2lSvcUser;
typedef struct Q5f2lEngine224 { char pad[0x224]; void *m224; } Q5f2lEngine224;

extern void *fn_88627EC0(void *object, Q5f2lHandle h);
extern void *ts4_glue_handle_resolve_88923530(u32 pool, Q5f2lHandle h, u32 type_hash);
extern void fn_888E6A28(void *self, void *arg);
extern void *ts4_find_service(u32 id);
extern Q5f2lEngine224 *lbl_88D45B1C;

/* Swing_DLL.xex 0x888E6C78: bind the handle (88627EC0), resolve its 0xF64CEFF6 record
 * (pool = h.extra), cache the two services the record names (+0x1c -> +0x28, +0x20 -> +0x2c),
 * then finish setup with the engine's +0x224 member.
 * `cur` is reused for the record and then the first service: that reuse gives the target's
 * r31 (`lwz r11,0x20(r31); mr r31,r3`). */
void ts4_bind_services_888E6C78(Q5f2lSvcUser *self, Q5f2lHandle h)
{
    void *cur;
    void *a;
    u32 id_b;
    fn_88627EC0(self, h);
    cur = ts4_glue_handle_resolve_88923530(h.extra, h, 0xf64ceff6);
    a = ts4_find_service(((Q5f2lSvcRec *)cur)->svc_a);
    id_b = ((Q5f2lSvcRec *)cur)->svc_b;
    cur = a;
    self->svc_b = ts4_find_service(id_b);
    self->svc_a = cur;
    fn_888E6A28(self, lbl_88D45B1C->m224);
}
