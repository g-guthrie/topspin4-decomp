/* Swing_DLL.xex 0x881F77B8: pop every node of a pooled list (head +0x7D4, tail +0x7D8,
 * count +0x7DC), destroy its payload and push the node on the free list at +0x0.
 * Codegen: `head = head->next` (not `n->next`) keeps the `if (n)` null test, which MSVC
 * otherwise drops after a dereference of n; the count re-read after the store gives clrrwi. */
typedef unsigned int u32;
extern void ts4_call_seq_u32_off8_881F7090(void *p);

typedef struct Ts4PoolNode { struct Ts4PoolNode *next; u32 pad; char payload[8]; } Ts4PoolNode;
typedef struct Ts4PoolList {
    Ts4PoolNode *free_head;
    char pad[0x7D0];
    Ts4PoolNode *head;
    Ts4PoolNode *tail;
    u32 count;
} Ts4PoolList;

void ts4_pool_list_clear_881F77B8(Ts4PoolList *l)
{
    while (l->count > 0) {
        Ts4PoolNode *n = l->head;
        l->head = l->head->next;
        ts4_call_seq_u32_off8_881F7090(n->payload);
        if (n) {
            n->next = l->free_head;
            l->free_head = n;
        }
        l->count--;
    }
    l->head = 0;
    l->tail = 0;
    l->free_head = 0;
}
