/* nmo3 2026-12-02: still 2 off (stw r4 home spill before the lock load). Tried LTCG /Oc,/O1,/Os and plain /O1,/Os,/Oc /O1; C++ RAII AutoLock guard (free function and member Obj2::Queue); Obj *__restrict o; one-word struct param (C struct and C++ with ctor); &value via pointer local; const param + const lock; forceinline/inline push(List*, u32 v) helper taking &v (21 off: v gets a local slot and r29). */
/* agP 2026-11-19: pointer-local lock load, value pointer, int result=0: still 2 off both routes. */
/* agentA2 2026-11-18: still 2: value pointer local (2), copy of value (3), volatile lock load (2), o->lock re-read (16). */
/* NEAR MISS 0x8864BAE8: 2 off, the parameter spill (stw r4,0x8c(r1)) is scheduled before the lock load;
 * target has it after. Open rule in matching-tips (parameter spill vs load). Sibling 0x8864BBB0 differs only in offsets
 * (lock at 0x24, list at 0xc). */
/* 0x8864BAE8 (hand match): queues a value on the owner's pending list while holding the owner's lock;
 * always reports success (0). Sibling 0x8864BBB0 is the same for another queue/lock pair. */
typedef struct Lock { void *cs; } Lock;
typedef struct List { void *head; void *tail; void *last; } List;
typedef struct Obj { char p[0x38]; List pending; char p2[0x48 - 0x44]; Lock *lock; } Obj;
void RtlEnterCriticalSection(void *cs);
void RtlLeaveCriticalSection(void *cs);
unsigned int ts4_if_call_seq_fn_8864DFF0_88278450(List *list, unsigned int *value);
static __forceinline void enter(Lock *l) { RtlEnterCriticalSection(l->cs); }
static __forceinline void leave(Lock *l) { RtlLeaveCriticalSection(l->cs); }
int ts4_queue_pending_value_8864BAE8(Obj *o, unsigned int value)
{
    Lock *lock = o->lock;
    enter(lock);
    ts4_if_call_seq_fn_8864DFF0_88278450(&o->pending, &value);
    leave(lock);
    return 0;
}
