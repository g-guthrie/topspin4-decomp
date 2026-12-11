/* 0x882107D0: under the owner's lock (+0x10, virtual enter/leave), cancel
 * every queued query whose id matches *key. Running/finishing queries
 * (state 2 or 4) are only flagged (+0x3c); otherwise the query is either
 * marked state 0x10 (finish == 0) or completed, destroyed and erased. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1jQuery {
    u32 id;         /* 0x00 */
    u8 kind;        /* 0x04 */
    char pad05[0x1f];
    int state;      /* 0x24 */
    char pad28[0x14];
    u8 cancelled;   /* 0x3c */
} Q5f1jQuery;
typedef struct Q5f1jLock Q5f1jLock;
typedef struct Q5f1jLockVt {
    void (*dtor)(Q5f1jLock *);
    void (*enter)(Q5f1jLock *);
    void (*leave)(Q5f1jLock *);
} Q5f1jLockVt;
struct Q5f1jLock {
    Q5f1jLockVt *vt;
};
typedef struct Q5f1jQueryVec {
    Q5f1jQuery **first;
    Q5f1jQuery **last;
    Q5f1jQuery **end;
} Q5f1jQueryVec;
typedef struct Q5f1jQueryOwner {
    u32 pad0;
    Q5f1jQueryVec queries; /* 0x04 */
    Q5f1jLock lock;        /* 0x10 */
} Q5f1jQueryOwner;
extern void ts4_q_query_882102A8(Q5f1jQuery *self, u32 arg);
extern void ts4_call_seq_fn_881E1D70_88210D70(Q5f1jQuery *q);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern Q5f1jQuery **ts4_vec_erase_one_881AAE10(Q5f1jQueryVec *v, Q5f1jQuery **it);

void ts4_query_owner_cancel_882107D0(Q5f1jQueryOwner *self, u32 *key, u8 finish)
{
    Q5f1jLock *lock = &self->lock;
    Q5f1jQuery **it;
    lock->vt->enter(lock);
    it = self->queries.first;
    while (it != self->queries.last) {
        Q5f1jQuery *q = *it;
        Q5f1jQuery *d;
        if (q->id != *key) {
            ++it;
        } else if (q->state == 2 || q->state == 4) {
            q->cancelled = 1;
            ++it;
        } else if (!finish) {
            q->state = 0x10;
            ++it;
        } else {
            ts4_q_query_882102A8(q, q->kind);
                d = *it;
                if (d) {
                    ts4_call_seq_fn_881E1D70_88210D70(d);
                    ts4_handler_run_node_881992A8(0, d);
                }
                it = ts4_vec_erase_one_881AAE10(&self->queries, it);
        }
    }
    lock->vt->leave(lock);
}
