/* eng r10: 0x882108C8 walks the pending queries of an owner under its lock and cancels (or restarts)
   the ones of a given kind and, when a key is given, of that key. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sEngQcQuery {
    u8 pad0[4];
    u8 arg;          /* +0x04 */
    u8 pad5[7];
    int kind;        /* +0x0c */
    u32 key;         /* +0x10 */
    u8 pad14[0x10];
    int mode;        /* +0x24 */
    u8 pad28[0x14];
    u8 cancelled;    /* +0x3c */
};
struct Q5sEngQcLock {
    virtual void v00();
    virtual void lock();
    virtual void unlock();
};
struct Q5sEngQcOwner {
    u32 f00;
    Q5sEngQcQuery **first;   /* +0x04 */
    Q5sEngQcQuery **last;    /* +0x08 */
    Q5sEngQcQuery **cap;
    Q5sEngQcLock lock;       /* +0x10 */
};
struct Q5sEngQcKey { u32 value; };
extern "C" void ts4_q_query_882102A8(Q5sEngQcQuery *self, u32 arg);

extern "C" void ts4_query_cancel_matching_882108C8(Q5sEngQcOwner *self, int kind, const Q5sEngQcKey *key, bool restart)
{
    self->lock.lock();
    for (Q5sEngQcQuery **it = self->first; it != self->last; ++it) {
        Q5sEngQcQuery *q = *it;
        bool same = key->value == 0 || q->key == key->value;
        if (q->kind == kind && same) {
            if (q->mode == 2 || q->mode == 4)
                q->cancelled = 1;
            else if (!restart)
                q->mode = 0x10;
            else
                ts4_q_query_882102A8(q, q->arg);
        }
    }
    self->lock.unlock();
}
