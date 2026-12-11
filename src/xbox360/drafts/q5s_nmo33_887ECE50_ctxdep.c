/* nmo33 2026-12-03: 0x887ECE50 MATCHES (0xcc, LTCG /Oc) only with the callee 0x887E9A38's body in the link, so
 * LTCG knows it leaves r4 (the item) untouched:
 *   fn_check_ltcg src/xbox360/drafts/q5s_nmo33_887ECE50_ctxdep.c ts4_ws_start_887ECE50=0x887ECE50 --flags /Oc \
 *     --context "flags(/Ob1):src/xbox360/drafts/q5s_glue2_887e9a38_nearmiss.c"
 *   -> MATCH, RENAME fn_887E9A38 -> ts4_glue_msg_payload_887E9A38 (that callee is itself 8 off, so no spec).
 * Without the context the item is saved in r31 (48 off). Promote once 0x887E9A38 matches: point the context at
 * its new source (keep /Ob1 so it is not inlined) and rename the call.
 * Behaviour: c = msg_payload(item); if c->started == 0: started = 1, self->state(+0x4c) = 7, restart the worker;
 * else if state != 7: item->busy(+0x18) = 1 and, when c->ev is set, ev->set = 1, ev->state = state and signal
 * ev->event when ev->wait == 1; then stop the worker.
 * Levers: volatile byte/int temps (as in cx40_d.c); `*(volatile u8 *)&c->started` keeps the flag store ahead of
 * the int temp (3 off otherwise); reading self->state into a local before the volatile temp (9 -> 3).
 * 0x887E9A38 forms tried (all 8 off unless noted): || chain with return, ?:, bool local, !(...), a different-type
 * read on the else path, r-local if/else; __assume(cond), (void)cond, goto chains (26 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33WdEv { u8 set; u8 wait; char pad2[2]; int state; int ev; } Q5sNmo33WdEv;
typedef struct Q5sNmo33WdCtl { u8 started; char pad1[3]; Q5sNmo33WdEv *ev; } Q5sNmo33WdCtl;
typedef struct Q5sNmo33WdItem { char pad[0x18]; u8 busy; } Q5sNmo33WdItem;
typedef struct Q5sNmo33WdSelf { char pad[0x4c]; int state; } Q5sNmo33WdSelf;
extern Q5sNmo33WdCtl *ts4_glue_msg_payload_887E9A38(Q5sNmo33WdItem *it);
extern void ts4_worker_restart_887ECDA0(Q5sNmo33WdSelf *self);
extern void ts4_worker_stop_887EA648(Q5sNmo33WdSelf *self);
extern void ts4_if_call_seq_NtSetEvent_8857C1F8(int h);
void ts4_ws_start_887ECE50(Q5sNmo33WdSelf *self, Q5sNmo33WdItem *it)
{
    Q5sNmo33WdCtl *c = ts4_glue_msg_payload_887E9A38(it);
    if (!c->started) {
        {
            volatile u8 t = 1;
            *(volatile u8 *)&c->started = t;
        }
        {
            volatile int s = 7;
            self->state = s;
        }
        ts4_worker_restart_887ECDA0(self);
        return;
    }
    if (self->state != 7) {
        Q5sNmo33WdEv *e;
        it->busy = 1;
        e = c->ev;
        if (e) {
            int st = self->state;
            volatile u8 t = 1;
            e->set = t;
            e->state = st;
            if (e->wait == 1)
                ts4_if_call_seq_NtSetEvent_8857C1F8(e->ev);
        }
    }
    ts4_worker_stop_887EA648(self);
}
