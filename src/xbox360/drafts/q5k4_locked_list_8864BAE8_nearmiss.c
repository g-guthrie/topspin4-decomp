typedef unsigned int u32;
extern void RtlEnterCriticalSection(void *section);
extern void RtlLeaveCriticalSection(void *section);
typedef struct Q5Lock { void *cs; } Q5Lock;
typedef struct Q5U32List { u32 *begin; u32 *end; u32 *cap; } Q5U32List;
typedef struct Q5K4LockedList { char p00[0x38]; Q5U32List list; char p44[4]; Q5Lock *lock; } Q5K4LockedList;
extern void ts4_if_call_seq_fn_8864DFF0_88278450(Q5U32List *list, const u32 *value);
/* nearmiss: 2 off (sister of ts4_locked_list_push_8864BBB0; same spill-order diff: target loads the lock (+0x48),
   copies self, then spills value; ours spills value first). Blocker: no source form tried moves the spill
   (pointer/alias locals, lock computed after the list address, /Ox /Os /Ot /GS- all keep the 2 off). */
int ts4_locked_list_push_8864BAE8(Q5K4LockedList *self, u32 value)
{
    Q5Lock *lock = self->lock;
    RtlEnterCriticalSection(lock->cs);
    ts4_if_call_seq_fn_8864DFF0_88278450(&self->list, &value);
    RtlLeaveCriticalSection(lock->cs);
    return 0;
}
