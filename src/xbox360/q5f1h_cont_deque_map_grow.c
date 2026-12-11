/* Swing_DLL.xex 0x8816EC48: std::deque<T>::_M_reallocate_map(1, false) (STLport shape; 0x80-byte node buffers,
 * node map on the lbl_88D45B38 owner allocator): make room for one more node at the back. Re-centre the node
 * pointers when the map is more than twice the needed size, else move them to a map of
 * map_size + max(map_size, 1) + 2 slots; then re-seat both iterators. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1hDequeIter { char *cur; char *first; char *last; char **node; } Q5f1hDequeIter;
typedef struct Q5f1hDeque {
    Q5f1hDequeIter start;                        /* +0x00 */
    Q5f1hDequeIter finish;                       /* +0x10 */
    void *owner;                                 /* +0x20 */
    char **map;                                  /* +0x24 */
    u32 pad28;                                   /* +0x28 */
    u32 map_size;                                /* +0x2C */
} Q5f1hDeque;
extern void *lbl_88D45B38;
void *fn_88562DC0(void *dst, const void *src, u32 n);
void *ts4_node_alloc_for_owner_88613570(void *alloc, u32 size, u32 align, void *owner);
void ts4_if_call_seq_fn_881F04B8_886131F0(void *g, void *p, void *h);
void fn_885651F8(void *p);

static __forceinline void q5f1h_dq_set_node(Q5f1hDequeIter *it, char **node)
{
    it->node = node;
    it->first = *node;
    it->last = it->first + 0x80;
}
static __forceinline void q5f1h_dq_copy(char **first, char **last, char **result)
{
    if (last != first) fn_88562DC0(result, first, (char *)last - (char *)first);
}
static __forceinline void q5f1h_dq_copy_backward(char **first, char **last, char **result)
{
    int n = (char *)last - (char *)first;
    if (n > 0) fn_88562DC0((char *)result - n, first, n);
}
static __forceinline char **q5f1h_dq_map_alloc(void **owner, u32 n)
{
    char **p = 0;
    if (n) p = (char **)ts4_node_alloc_for_owner_88613570(*owner, n * 4, 4, owner);
    return p;
}
static __forceinline const u32 *q5f1h_dq_max(const u32 *a, const u32 *b)
{
    return *a < *b ? b : a;
}
static __forceinline void q5f1h_dq_map_free(void **owner, char **p)
{
    if (p) {
        if (lbl_88D45B38) ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, p, *owner);
        else fn_885651F8(p);
    }
}
void ts4_deque_map_grow_back_8816EC48(Q5f1hDeque *self)
{
    u32 nodes_to_add = 1;
    u32 old_num_nodes = self->finish.node - self->start.node + 1;
    u32 new_num_nodes = old_num_nodes + nodes_to_add;
    char **new_nstart;
    if (self->map_size > 2 * new_num_nodes) {
        new_nstart = self->map + (self->map_size - new_num_nodes) / 2;
        if (new_nstart < self->start.node)
            q5f1h_dq_copy(self->start.node, self->finish.node + 1, new_nstart);
        else
            q5f1h_dq_copy_backward(self->start.node, self->finish.node + 1, new_nstart + old_num_nodes);
    } else {
        u32 new_map_size = self->map_size + *q5f1h_dq_max(&self->map_size, &nodes_to_add) + 2;
        char **new_map = q5f1h_dq_map_alloc(&self->owner, new_map_size);
        new_nstart = new_map + (new_map_size - new_num_nodes) / 2;
        q5f1h_dq_copy(self->start.node, self->finish.node + 1, new_nstart);
        q5f1h_dq_map_free(&self->owner, self->map);
        self->map = new_map;
        self->map_size = new_map_size;
    }
    q5f1h_dq_set_node(&self->start, new_nstart);
    q5f1h_dq_set_node(&self->finish, new_nstart + old_num_nodes - 1);
}
