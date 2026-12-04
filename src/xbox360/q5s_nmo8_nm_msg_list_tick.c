/* Swing_DLL.xex 0x889C5950 (0xD4): tick over the entry list at +0x14..+0x18. For each entry with id 0xA6732098,
 * bump the counter lbl_88D49368. When it reaches 30:
 *   - build a message (0x889C6600 with the id, 0, engine clock);
 *   - fill it from entry+0x10 (0x889C6888);
 *   - send it on entry->link->conn (the 0x889C6FB8 forward, inlined);
 *   - reset the counter;
 *   - release the message (0x888860A0) and clear the slot.
 * Match (nmo8 2026-12-02, plain /Oc):
 *   - the id goes as a one-word struct by value (AF);
 *   - the message slot whose address is passed out is declared `Msg *volatile` (lever AH). A plain slot loads
 *     the message into r4 and copies it to r31 (7 off); the volatile slot loads it straight into r31 and
 *     copies it to r4 at the call, as in the target. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8HbEngine { char pad[0x27c]; u32 f27c; } Q5sNmo8HbEngine;
typedef struct Q5sNmo8HbId { u32 value; } Q5sNmo8HbId;
typedef struct Q5sNmo8HbMsg { u32 len; } Q5sNmo8HbMsg;
typedef struct Q5sNmo8HbConn { u32 f0; void *sock; } Q5sNmo8HbConn;
typedef struct Q5sNmo8HbLink { Q5sNmo8HbConn *conn; } Q5sNmo8HbLink;
typedef struct Q5sNmo8HbEntry { u32 f0; Q5sNmo8HbLink *link; u32 id; u32 fc; u8 data[4]; } Q5sNmo8HbEntry;
typedef struct Q5sNmo8HbList { u8 pad[0x14]; Q5sNmo8HbEntry **begin; Q5sNmo8HbEntry **end; } Q5sNmo8HbList;

extern Q5sNmo8HbEngine *lbl_88D45B1C;
extern int lbl_88D49368;
extern void *ts4_if_call_seq_u32_off4_889C6600(Q5sNmo8HbMsg *volatile *out, Q5sNmo8HbId id, u32 x, u32 time);
extern void fn_889C6888(Q5sNmo8HbMsg *volatile *out, void *data);
extern void ts4_tailcall_NetDll_send_884F0350(void *sock, Q5sNmo8HbMsg *m, u32 len, u32 flags);
extern void ts4_registry_dispatch_888860A0(Q5sNmo8HbMsg *m);

void ts4_msg_list_tick_A6732098_889C5950(Q5sNmo8HbList *l)
{
    Q5sNmo8HbEntry **end = l->end;
    Q5sNmo8HbEntry **it;
    for (it = l->begin; it != end; it++) {
        Q5sNmo8HbEntry *e = *it;
        if (e->id == 0xA6732098u && ++lbl_88D49368 == 30) {
            Q5sNmo8HbMsg *volatile msg;
            Q5sNmo8HbId id;
            Q5sNmo8HbConn *c;
            id.value = 0xA6732098u;
            ts4_if_call_seq_u32_off4_889C6600(&msg, id, 0, lbl_88D45B1C->f27c);
            fn_889C6888(&msg, e->data);
            c = e->link->conn;
            {
                Q5sNmo8HbMsg *p = msg;
                if (c) {
                    ts4_tailcall_NetDll_send_884F0350(c->sock, p, p->len, 0);
                }
                lbl_88D49368 = 0;
                if (p) {
                    ts4_registry_dispatch_888860A0(p);
                    msg = 0;
                }
            }
        }
    }
}
