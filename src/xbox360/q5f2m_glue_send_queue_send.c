/* Swing_DLL.xex 0x8893CE58 (glue): send one message through the rate-limited queue's socket.
 * With a positive session packet-loss ratio (+0x48) a global-RNG unit sample below the ratio drops
 * the message. Otherwise the message is offered to the send queue (0x8893AC50); when it was not
 * queued it goes out with sendto(socket, msg data, msg size, 0, address, address length) and a
 * short send reports through the queue's vtable slot 8. Returns 0 on every other path.
 * Route: plain /Oc. Codegen notes: the unit scale (script constant +0xdc) is read into a local
 * before the generator steps (otherwise its load sinks below the state stores, 11 off); the
 * single `return 0` tail needs the nested-if form; the zero is the pooled g_ts4_event_value. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2mSsRng { u32 pad_00; u32 xs; u32 lcg; } Q5f2mSsRng;
typedef struct Q5f2mSsEng { u8 pad[0x228]; Q5f2mSsRng rng; } Q5f2mSsEng;
typedef struct Q5f2mSsSession { char pad00[0x48]; float loss; } Q5f2mSsSession;
typedef struct Q5f2mSsMsg Q5f2mSsMsg;
typedef struct Q5f2mSsMsgVt { void *s[3]; void *(*data)(Q5f2mSsMsg *); int (*size)(Q5f2mSsMsg *); } Q5f2mSsMsgVt;
struct Q5f2mSsMsg { Q5f2mSsMsgVt *vt; };
typedef struct Q5f2mSsAddr Q5f2mSsAddr;
typedef struct Q5f2mSsAddrVt { void *s[5]; void *(*addr)(Q5f2mSsAddr *); void *s18; int (*addr_len)(Q5f2mSsAddr *); } Q5f2mSsAddrVt;
struct Q5f2mSsAddr { Q5f2mSsAddrVt *vt; };
typedef struct Q5f2mSsQueue Q5f2mSsQueue;
typedef struct Q5f2mSsQueueVt { void *s[8]; u32 (*on_error)(Q5f2mSsQueue *); } Q5f2mSsQueueVt;
struct Q5f2mSsQueue { Q5f2mSsQueueVt *vt; u32 socket; };
extern Q5f2mSsSession *g_ts4_session_context;
extern Q5f2mSsEng *lbl_88D45B1C;
extern const float g_ts4_script_constants[];
extern const float g_ts4_event_value; /* 0.0f, pooled at 0x8814B440 */
extern u32 ts4_glue_send_queue_push_8893AC50(Q5f2mSsQueue *self, Q5f2mSsMsg *msg, Q5f2mSsAddr *to);
extern int ts4_tailcall_NetDll_sendto_884F0368(u32 s, void *buf, int len, int flags, void *to, int tolen);
static __inline float q5f2m_ss_unit(void)
{
    Q5f2mSsRng *r = &lbl_88D45B1C->rng;
    float k = g_ts4_script_constants[0xdc / 4];
    u32 x, l;
    x = r->xs;
    x ^= x >> 15;
    l = r->lcg * 0x10DCD;
    r->lcg = l;
    x ^= x << 17;
    r->xs = x;
    return (float)(l ^ x) * k;
}
u32 ts4_glue_send_queue_send_8893CE58(Q5f2mSsQueue *self, Q5f2mSsMsg *msg, Q5f2mSsAddr *to)
{
    float loss = g_ts4_session_context->loss;
    int tolen, len, sent;
    void *addr;
    if (!(loss > g_ts4_event_value && q5f2m_ss_unit() < loss)) {
        if (!(u8)ts4_glue_send_queue_push_8893AC50(self, msg, to)) {
            tolen = to->vt->addr_len(to);
            addr = to->vt->addr(to);
            len = msg->vt->size(msg);
            sent = ts4_tailcall_NetDll_sendto_884F0368(self->socket, msg->vt->data(msg), len, 0, addr, tolen);
            if (msg->vt->size(msg) != sent)
                return self->vt->on_error(self);
        }
    }
    return 0;
}
