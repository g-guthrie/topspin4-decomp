/* nearmiss: 52 off, same size (no perm run; most of the 52 are the register shift from the one real blocker).
 * Blocker: the target keeps the registry id 0x85e88173 in a saved register across the first call
 * (`lis r29` before `lwz r30,heap`, `ori r29` before the bl, `mr r4,r29` after it); ours materialises it in r4
 * after the call. Tried for the id: inline ctor param, local in the caller, struct-wrapped id by value and by
 * pointer, const u32 pointer, extern (LTCG-inlined) ctor, `id != 0 ?` guard: all constant-propagate.
 * Smaller open points: the not-found path is `mr r9,r24` after the loop (found-var form used here gives
 * `mr r8,r24` before it; the return form is jump-threaded past the null test), the free-list pop has a dead
 * `mr r10,r9` (end re-read through an accessor), and `stb 1,0x1d` comes after the +0x10 store.
 * Check: fn_check_ltcg --flags /Oc --auto-context. */
/* Swing animation: queue a request for a client (Swing_DLL.xex 0x886CE170, 0x168 bytes).
 * Under the scoped service lock (guard vtable lbl_880F7AEC, owner = registry entry 0x85e88173) finds the
 * queued entry whose client (+4) is the given one; when there is none takes an entry from the back of the
 * free list (+0x10), appends it to the queue (+0x4) and fills client, the two values and the fresh flag.
 * The entry state becomes 3 when the client has a link (+0xc), else 0 with the +0x1c flag cleared; the client
 * is marked queued (+4 = 1) and the entry gets the user word. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5F1B_INL static __forceinline
#else
#define Q5F1B_INL static inline
#endif
typedef struct Q5f1bRqHeap Q5f1bRqHeap;
typedef struct Q5f1bRqGuard Q5f1bRqGuard;
typedef struct Q5f1bRqGuardVt {
    void (*f0)(Q5f1bRqGuard *g);
    void (*lock)(Q5f1bRqGuard *g);
    void (*unlock)(Q5f1bRqGuard *g);
} Q5f1bRqGuardVt;
struct Q5f1bRqGuard { const Q5f1bRqGuardVt *vt; void *ctx; void *owner; };
typedef struct Q5f1bRqClient { u32 f0; u32 queued; u32 f8; u32 link; } Q5f1bRqClient;
typedef struct Q5f1bRqEntry {
    int state;
    Q5f1bRqClient *client;
    u32 user;
    u32 a;
    u32 b;
    char pad14[8];
    u8 f1c;
    u8 fresh;
} Q5f1bRqEntry;
typedef struct Q5f1bRqVec { Q5f1bRqEntry **begin; Q5f1bRqEntry **end; Q5f1bRqEntry **cap; } Q5f1bRqVec;
typedef struct Q5f1bRqQueue { void *vt; Q5f1bRqVec queued; Q5f1bRqVec free_list; } Q5f1bRqQueue;

extern const Q5f1bRqGuardVt lbl_880F7AEC;
extern Q5f1bRqHeap *lbl_88D45B38;
extern void *ts4_if_call_seq_fn_88883CD0_8860D250(Q5f1bRqHeap *g);
extern void ts4_vector_realloc_insert_88263908(Q5f1bRqVec *vector, Q5f1bRqEntry **where, Q5f1bRqEntry *const *value, int count, int flag);

extern void *ts4_id_registry_find_88618998(Q5f1bRqHeap *g, u32 id);
Q5F1B_INL void q5f1b_rq_guard_init(Q5f1bRqGuard *g, u32 id)
{
    Q5f1bRqHeap *heap = lbl_88D45B38;
    g->vt = &lbl_880F7AEC;
    g->ctx = ts4_if_call_seq_fn_88883CD0_8860D250(heap);
    g->owner = ts4_id_registry_find_88618998(heap, id);
}
#define GINIT q5f1b_rq_guard_init(&g, 0x85e88173);
Q5F1B_INL Q5f1bRqEntry *q5f1b_rq_find(Q5f1bRqVec *v, Q5f1bRqClient *client)
{
    Q5f1bRqEntry **it;
    Q5f1bRqEntry *found = 0;
    for (it = v->begin; it != v->end; it++) {
        if (client == (*it)->client) { found = *it; break; }
    }
    return found;
}
Q5F1B_INL Q5f1bRqEntry *q5f1b_rq_pop(Q5f1bRqVec *v)
{
    Q5f1bRqEntry *e = v->end[-1];
    v->end--;
    return e;
}
Q5F1B_INL void q5f1b_rq_push(Q5f1bRqVec *v, Q5f1bRqEntry *const *value)
{
    if (v->end != v->cap) {
        if (v->end != 0)
            *v->end = *value;
        v->end++;
    } else {
        ts4_vector_realloc_insert_88263908(v, v->end, value, 1, 1);
    }
}

void ts4_swan_request_queue_886CE170(Q5f1bRqQueue *self, Q5f1bRqClient *client, u32 *a, u32 *b, u32 user)
{
    Q5f1bRqGuard g;
    Q5f1bRqEntry *e;
    GINIT
    g.vt->lock(&g);
    e = q5f1b_rq_find(&self->queued, client);
    if (e == 0) {
        Q5f1bRqEntry *fresh = q5f1b_rq_pop(&self->free_list);
        e = fresh;
        q5f1b_rq_push(&self->queued, &fresh);
        e->client = client;
        e->a = *a;
        e->b = *b;
        e->fresh = 1;
    }
    if (client->link == 0) {
        e->f1c = 0;
        e->state = 0;
    } else {
        e->state = 3;
    }
    client->queued = 1;
    e->user = user;
    g.vt->unlock(&g);
}
