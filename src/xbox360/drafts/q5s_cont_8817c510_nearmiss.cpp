/* nmo4 2026-12-02: still 2 off. 0x8817C510 is in the LTCG range: LTCG /Oc + pp1 is also 2 off. Pointer-to-field / memcpy first store (levers N, D), pair pointer (12), arg local, comma-expression arg, walking table pointer: all 2. With the matched callee q5s_cont_r6_slot_reset.c as context (/Ob1 on the caller so it is not inlined) the subi r3 is scheduled before stw -4 exactly as in the target, but LTCG then knows the leaf callee keeps r8/r9, so the loop lives in volatile regs (48 off, size 0xdc). --include of the callee and nogl: do not restore the standard convention (nogl: is back to 2). */
/* nearmiss: 2 off (perm best 2, 138 candidates); the target computes `addi r3,r31,-0x12c` (the reset argument)
 * before the first clear store `stw r30,-4(r31)`, ours right after it. Tried: iterator pointer, &s->tables[i] at the
 * call, inline pair/word clear helpers (IV base moves, 12 off), word pointer at +0x12C. check: fn_check plain. */
/* World slot-table set shutdown (cont, r13). Set lbl_88D45CC0: +0 registry handle, +4 table count, +0xC tables
 * (0x19C each), +0x689 shut-down flag, +0x68C owned service object. */
typedef unsigned char u8;
typedef unsigned int u32;

struct Q5sContSlotSvc {
    virtual void destroy(int flags);  /* +0x00 scalar deleting destructor */
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void stop();              /* +0x14 */
};
struct Q5sContSlotPair { u32 a, b; };
struct Q5sContSlotTable {
    u8 f000[0x128];
    union { Q5sContSlotPair p[5]; struct { u32 f128; u32 w[9]; } q; };
    u8 f150[0x19c - 0x150];
};
struct Q5sContSlotSet {
    u32 registry;                     /* +0x000 */
    u32 count;                        /* +0x004 */
    u32 f8;
    Q5sContSlotTable tables[4];       /* +0x00C */
    u8 f67c[0x689 - 0x67c];
    u8 shut_down;                     /* +0x689 */
    u8 f68a[2];
    Q5sContSlotSvc *service;          /* +0x68C */
};
extern "C" Q5sContSlotSet lbl_88D45CC0;
extern "C" void ts4_registry_dispatch_888860A0(u32 handle);
extern "C" void ts4_slot_table_reset_8817BD20(Q5sContSlotTable *o);

/* 0x8817C510: stop and delete the service, release the registry handle, clear and reset every table. */
extern "C" void ts4_slot_set_shutdown_8817C510(void)
{
    Q5sContSlotSet *s = &lbl_88D45CC0;
    u32 i;
    s->service->stop();
    if (s->service) s->service->destroy(1);
    s->service = 0;
    ts4_registry_dispatch_888860A0(s->registry);
    for (i = 0; i < s->count; i++) {
        Q5sContSlotTable *t = &s->tables[i];
        t->p[0].a = 0; t->p[0].b = 0;
        t->p[2].a = 0; t->p[2].b = 0;
        t->p[1].a = 0; t->p[1].b = 0;
        t->p[3].a = 0; t->p[3].b = 0;
        t->p[4].a = 0; t->p[4].b = 0;
        ts4_slot_table_reset_8817BD20(t);
    }
    s->shut_down = 1;
}
