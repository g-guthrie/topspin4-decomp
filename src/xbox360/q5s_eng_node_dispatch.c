/* Handler chain: an enabled node offers an event to its own handler, then to its siblings
 * (eng subsystem, Q5S round 3). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Ts4HandlerNode;
typedef struct Ts4HandlerNodeVtbl {
    void *slots[37];
    u32 (*handle)(struct Ts4HandlerNode *self, u32 a, u32 b);   /* +0x94 */
} Ts4HandlerNodeVtbl;

typedef struct Ts4HandlerNode {
    const Ts4HandlerNodeVtbl *vt;
    char pad_004[0x3C];
    struct Ts4HandlerNode *next;                 /* +0x40 */
    char pad_044[0xA0];
    u8 enabled;                                  /* +0xE4 */
    char pad_0e5[0x8C];
    u8 visited;                                  /* +0x171 */
    u8 unhandled;                                /* +0x172 */
} Ts4HandlerNode;

/* 0x8860DC50: the `if (r == 0) continue; break;` loop keeps the back edge to the top null test. */
u32 ts4_handler_node_dispatch_8860DC50(Ts4HandlerNode *n, u32 a, u32 b)
{
    u32 r;
    if (!n->enabled)
        return 0;
    r = n->vt->handle(n, a, b);
    n->unhandled = r == 0;
    if (r == 0) {
        if (!n->visited)
            n->visited = 1;
        for (n = n->next; n; ) {
            r = ts4_handler_node_dispatch_8860DC50(n, a, b);
            n = n->next;
            if (r == 0)
                continue;
            break;
        }
    }
    return r;
}
