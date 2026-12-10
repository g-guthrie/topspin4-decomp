/* Q5 F1l: Swing_DLL.xex 0x8816DBB8 (0xE0): std::deque<u32>::push_back (STLport shape, 0x80-byte node buffers).
 * Fast path: construct at finish.cur and advance. Slow path (_M_push_back_aux): copy the value, grow the node
 * map when fewer than two slots remain after finish.node, allocate the next node buffer from the node allocator
 * at +0x28, construct, then move finish to the new node. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1lDequeIter { u32 *cur; u32 *first; u32 *last; u32 **node; } Q5f1lDequeIter;
typedef struct Q5f1lDeque {
    Q5f1lDequeIter start;                        /* +0x00 */
    Q5f1lDequeIter finish;                       /* +0x10 */
    void *owner;                                 /* +0x20 */
    u32 **map;                                   /* +0x24 */
    void *node_alloc;                            /* +0x28 */
    u32 map_size;                                /* +0x2C */
} Q5f1lDeque;
void ts4_deque_map_grow_back_8816EC48(Q5f1lDeque *d);
void *ts4_node_alloc_for_owner_88613570(void *alloc, u32 size, u32 align, void *owner);

static __forceinline void q5f1l_dq_construct(u32 *p, const u32 *v)
{
    if (p != 0) *p = *v;
}
static __forceinline void q5f1l_dq_set_node(Q5f1lDequeIter *it, u32 **node)
{
    it->node = node;
    it->first = *node;
    it->last = it->first + 0x20;
}
void ts4_deque_u32_push_back_8816DBB8(Q5f1lDeque *d, const u32 *v)
{
    if (d->finish.cur != d->finish.last - 1) {
        q5f1l_dq_construct(d->finish.cur, v);
        d->finish.cur++;
    } else {
        u32 copy = *v;
        if (d->map_size - (u32)(d->finish.node - d->map) < 2)
            ts4_deque_map_grow_back_8816EC48(d);
        d->finish.node[1] = (u32 *)ts4_node_alloc_for_owner_88613570(d->node_alloc, 0x80, 4, &d->node_alloc);
        q5f1l_dq_construct(d->finish.cur, &copy);
        q5f1l_dq_set_node(&d->finish, d->finish.node + 1);
        d->finish.cur = d->finish.first;
    }
}
