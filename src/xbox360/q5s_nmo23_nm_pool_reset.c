/*
 * Pool reset: move every pending node (count at +0x1c, list at +0x14) back onto the free list at +0x00
 * one at a time, then clear +0x14/+0x18, free the block chain at +0x04 (ts4_node_list_run_8818A530)
 * and clear +0x04 and +0x00.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_pool_reset.c
 *          ts4_pool_reset_881EDB60=0x881EDB60 --flags /Oc   -> MATCH size 0x90 (ltcg)
 * Shape: the target pops unconditionally and keeps the later null test on the popped node. Reading
 * `n->next` through the local lets the compiler drop the null test (28 off); reading it again through
 * the field (`self->pend = self->pend->next`) keeps it. Guarding the pop instead is 5 off.
 */
typedef unsigned int u32;

typedef struct Q5sNmo23PlNode {
    struct Q5sNmo23PlNode *next;
} Q5sNmo23PlNode;

typedef struct Q5sNmo23PlPool {
    Q5sNmo23PlNode *head;   /* +0x00 free list */
    void *block;            /* +0x04 block chain */
    u32 pad8, padc, pad10;
    Q5sNmo23PlNode *pend;   /* +0x14 pending list */
    u32 f18;                /* +0x18 */
    u32 count;              /* +0x1c pending count */
} Q5sNmo23PlPool;

extern void ts4_node_list_run_8818A530(void *p);

void ts4_pool_reset_881EDB60(Q5sNmo23PlPool *self)
{
    while (self->count > 0) {
        Q5sNmo23PlNode *n = self->pend;
        self->pend = self->pend->next;
        if (n) {
            n->next = self->head;
            self->head = n;
        }
        self->count--;
    }
    self->pend = 0;
    self->f18 = 0;
    ts4_node_list_run_8818A530(self->block);
    self->block = 0;
    self->head = 0;
}
