/* Swing_DLL.xex 0x8893AC50 (glue): rate-limited send queue. When the queue's next-send time
 * (u16 at +0x44, compared as a signed 16-bit difference with the session clock) has been reached,
 * restart it from the clock plus (msg->size() + 0x96) * 1000 / session rate and return 0. Otherwise,
 * while fewer than session->max_queued entries are pending in the deque at +0x14, allocate a
 * 0x4c4-byte TS4Obj880D2A0C from the session heap, copy the message body into it, hand the
 * payload to the object's sink (+0x4c0, slot 4) and push the object pointer; return 1.
 * Route: LTCG /Oc. Codegen note: the quotient must be a named local so the final add is
 * `add next_time, quotient` (written inline the operands' registers swap, 2 off). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5f2k_size_t;
#else
typedef __SIZE_TYPE__ q5f2k_size_t;
#endif
struct Q5f2kSqPlace { void *p; };
inline void *operator new(q5f2k_size_t, Q5f2kSqPlace at) { return at.p; }
inline void operator delete(void *, Q5f2kSqPlace) {}
struct Q5f2kSqClock { char pad00[0x10]; u16 now; };
struct Q5f2kSqSession {
    void *vt;
    char pad04[8];
    void *heap;
    char pad10[0xc];
    Q5f2kSqClock *clock;
    char pad20[0x38];
    u32 rate;
    u32 max_queued;
};
struct Q5f2kSqSink { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void put(void *payload); };
struct Q5f2kSqMsg { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual int size(); u32 body; };
struct TS4Obj880D2A0C {
    void *vt;
    u8 pad04[0x4c0 - 4];
    Q5f2kSqSink *sink;
    TS4Obj880D2A0C();
};
struct Q5f2kSqIter { u32 *cur; u32 *first; u32 *last; u32 **node; };
struct Q5f2kSqDeque {
    Q5f2kSqIter start;
    Q5f2kSqIter finish;
    u32 size() const
    {
        return (u32)(((finish.node - start.node) - 1) * 32 + (finish.cur - finish.first) + (start.last - start.cur));
    }
};
struct Q5f2kSqQueue {
    char pad00[0x14];
    Q5f2kSqDeque pending;
    char pad34[0x10];
    u16 next_time;
};
extern "C" {
extern Q5f2kSqSession *g_ts4_session_context;
void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
void *ts4_copy_with_base_8816D2D0(void *dst, void *src);
void ts4_deque_u32_push_back_8816DBB8(Q5f2kSqDeque *d, const u32 *v);

u32 ts4_glue_send_queue_push_8893AC50(Q5f2kSqQueue *self, Q5f2kSqMsg *msg, void *payload)
{
    Q5f2kSqSession *s = g_ts4_session_context;
    u16 now = s->clock->now;
    if ((short)(self->next_time - now) <= 0) {
        u32 rate;
        self->next_time = now;
        rate = s->rate;
        if (rate != 0) {
            u32 q = (u32)(msg->size() + 0x96) * 1000 / rate;
            self->next_time = (u16)(self->next_time + q);
        }
        return 0;
    }
    if (self->pending.size() < s->max_queued) {
        Q5f2kSqPlace at;
        TS4Obj880D2A0C *obj;
        at.p = ts4_node_dispatch_8860DCF8(s->heap, 0x4c4, 4, 2);
        obj = new (at) TS4Obj880D2A0C;
        ts4_copy_with_base_8816D2D0(obj, &msg->body);
        obj->sink->put(payload);
        ts4_deque_u32_push_back_8816DBB8(&self->pending, (const u32 *)&obj);
    }
    return 1;
}
}
