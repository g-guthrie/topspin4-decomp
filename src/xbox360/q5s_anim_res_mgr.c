/* Global resource manager creation (Swing_DLL.xex, LTCG route). */
typedef struct Q5sResManager {
    void *head;               /* +0x00 */
    void *tail;               /* +0x04 */
    int capacity;             /* +0x08 */
    int grow;                 /* +0x0C */
    int count;                /* +0x10 */
    int used;                 /* +0x14 */
    int pending;              /* +0x18 */
    int buckets;              /* +0x1C */
    float scale_a;            /* +0x20 */
    float scale_b;            /* +0x24 */
    float scale_c;            /* +0x28 */
    int max_entries;          /* +0x2C */
    int flags;                /* +0x30 */
    int reserved;             /* +0x34 */
} Q5sResManager;

extern void *lbl_88D45B38;              /* main heap */
extern Q5sResManager *lbl_88D45290;     /* global manager */
void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);

/* 0x88640748: allocate the 0x38-byte manager from the main heap, fill in its default limits
 * and tuning values and publish it in the global (null when the allocation fails).
 * The store order below is the target's emission order. */
void ts4_create_resource_manager_88640748(void)
{
    Q5sResManager *m = (Q5sResManager *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x38, 4, 0, 2);
    if (m != 0) {
        m->buckets = 0x11;
        m->head = 0;
        m->tail = 0;
        m->count = 0;
        m->used = 0;
        m->pending = 0;
        m->scale_a = 0.75f;
        m->reserved = 0;
        m->scale_b = 0.25f;
        m->max_entries = 0x26;
        m->scale_c = 2.25f;
        m->flags = 0;
        m->grow = 10;
        m->capacity = 0x10;
    } else {
        m = 0;
    }
    lbl_88D45290 = m;
}
