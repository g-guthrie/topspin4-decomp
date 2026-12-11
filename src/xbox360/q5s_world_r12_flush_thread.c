/* 0x888C74F0: worker thread of the world slot tables. Records its argument in the thread slot data,
 * clears the heap's byte +0x20 when started with an argument, then until the set's quit byte
 * (+0x689) is raised: waits on the set's event (+0x684) and, every 16 ms, flushes each table whose
 * due time (+0x0C) has been reached by the clock at lbl_88D45B1C+0x270 and marks it idle (-1); it
 * goes back to waiting once every table is idle. Plain route. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sWorldFlushThr_Table {
    u8 f00[0xc];
    u32 due;                /* +0x0C; 0xFFFFFFFF = idle */
    u8 f10[0x18c];
} Q5sWorldFlushThr_Table;   /* 0x19C */
typedef struct Q5sWorldFlushThr_Set {
    u32 f0;
    u32 count;              /* +0x04 */
    u8 dirty;               /* +0x08 */
    u8 f9[3];
    Q5sWorldFlushThr_Table tables[4];   /* +0x0C */
    u8 f67c[8];
    u32 wake_event;         /* +0x684 */
    u8 f688;
    u8 quit;                /* +0x689 */
} Q5sWorldFlushThr_Set;
typedef struct Q5sWorldFlushThr_Clock { u8 f000[0x270]; u32 now; } Q5sWorldFlushThr_Clock;
typedef struct Q5sWorldFlushThr_Heap { u8 f00[0x20]; u8 f20; } Q5sWorldFlushThr_Heap;
typedef struct Q5sWorldFlushThr_SlotData { u32 f0; void *f4; u32 f8; void *fc; } Q5sWorldFlushThr_SlotData;

extern Q5sWorldFlushThr_Set lbl_88D45CC0;
extern Q5sWorldFlushThr_Clock *lbl_88D45B1C;
extern Q5sWorldFlushThr_Heap *lbl_88D45B38;
extern Q5sWorldFlushThr_SlotData *ts4_input_thread_slot_data_88883CD0(u32 key);
extern void ts4_tailcall_fn_88582F30_8857A128(u32 handle, u32 timeout);   /* wait for object */
extern void ts4_tailcall_fn_88584548_8857AFE8(u32 ms);                    /* sleep */
extern void ts4_copyset_flush_888C3678(Q5sWorldFlushThr_Table *t);

/* Swing_DLL.xex 0x888C74F0 */
u32 ts4_world_flush_thread_888C74F0(void *arg)
{
    Q5sWorldFlushThr_Heap *heap = lbl_88D45B38;
    Q5sWorldFlushThr_SlotData *d = ts4_input_thread_slot_data_88883CD0(0);
    Q5sWorldFlushThr_Set *s;
    if (d) {
        d->fc = arg;
        d->f4 = arg;
    }
    if (arg)
        heap->f20 = 0;
    s = &lbl_88D45CC0;
    while (!s->quit) {
        u8 busy;
        ts4_tailcall_fn_88582F30_8857A128(s->wake_event, 0xFFFFFFFF);
        do {
            u32 i;
            ts4_tailcall_fn_88584548_8857AFE8(0x10);
            busy = 0;
            for (i = 0; i < s->count; i++) {
                Q5sWorldFlushThr_Table *t = &s->tables[i];
                if (lbl_88D45B1C->now >= t->due) {
                    ts4_copyset_flush_888C3678(t);
                    t->due = 0xFFFFFFFF;
                }
                busy |= t->due != 0xFFFFFFFF;
            }
        } while (busy);
    }
    return 0;
}
