/* nmo7 2026-12-02: nearmiss 4 off (LTCG /Oc); blocker: scheduling only - target emits
 *   lis r11(vtbl); li r10,0x14; lis r9; addi; addi; stw r8,0(r3); mr r31,r3; mtctr r10
 * ours puts li r10,0x14 before the first lis and mtctr before the vtable stw. Loop body, free, manager check
 * and base call all match.
 * Tried: count-down for/while/do loops (int and unsigned counters, pointer from &slots[20] / &m2dd0 / slots+20),
 * for i<20, reverse index loop, inline vector-dtor helpers (e=a+n;while(--n>=0), a+=n;while(n-->0), sizeof count),
 * and real C++ destructors (member dtors for m2dd0 / Slot[20] / Buf, inline base dtor with the manager check;
 * checked as ??1Q5sNmo7SlObj@@QAA@XZ) - all 4 off with the same two swaps; other loop shapes 5+ off.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_slot_owner_dtor_886227E0=0x886227E0 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
/* Destructor of a slot owner: own vtable, member vtable at +0x2DD0, reset 20 slots (0x210 each, at +0x490)
 * from last to first, free the buffer at +0x24, then the "current manager" base destructor inline. */
#include "include/ts4/ts4.h"
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern "C" const char lbl_880F7E40[];
extern "C" const char lbl_880F7940[];
extern "C" const char lbl_880D19F0[];
struct Q5sNmo7SlObj;
struct Q5sNmo7SlMgr { char pad[0x220]; Q5sNmo7SlObj *prev; Q5sNmo7SlObj *cur; };
extern "C" Q5sNmo7SlMgr *lbl_88D45B1C;
struct Q5sNmo7SlBuf {
    void *first, *last, *cap;
    void release() { if (first) ts4_destroy_owned_object(first); }
};
struct Q5sNmo7SlSlot {
    unsigned int w000;      /* +0x000 */
    unsigned char b004;     /* +0x004 */
    char pad005[0x1ff];
    unsigned int w204;      /* +0x204 */
    char pad208[4];
    unsigned int w20c;      /* +0x20C */
    void reset() { b004 = 0; w000 = 0; w204 = 0; w20c = 0; }
};
struct Q5sNmo7SlVt { const void *vtbl; };
struct Q5sNmo7SlObj {
    const void *vtbl;
    char pad04[0x20];
    Q5sNmo7SlBuf b24;               /* +0x24 */
    char pad30[0x490 - 0x30];
    Q5sNmo7SlSlot slots[20];        /* +0x490 */
    Q5sNmo7SlVt m2dd0;              /* +0x2DD0 */
};
static inline void q5s_nmo7_sl_vec_dtor(Q5sNmo7SlSlot *a, int n)
{
    Q5sNmo7SlSlot *e = a + n;
    while (--n >= 0) { --e; e->reset(); }
}
extern "C" void ts4_slot_owner_dtor_886227E0(Q5sNmo7SlObj *self);

/* 0x886227E0 */
void ts4_slot_owner_dtor_886227E0(Q5sNmo7SlObj *self)
{
    self->vtbl = lbl_880F7E40;
    self->m2dd0.vtbl = lbl_880D19F0;
    q5s_nmo7_sl_vec_dtor(self->slots, 20);
    self->b24.release();
    self->vtbl = lbl_880F7940;
    Q5sNmo7SlMgr *m = lbl_88D45B1C;
    if (self == m->cur)
        m->cur = m->prev;
    ts4_if_call_seq_lbl_880F7EE4_88617D28(self);
}
