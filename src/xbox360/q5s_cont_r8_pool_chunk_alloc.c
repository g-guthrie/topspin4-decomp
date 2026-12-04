/* SGI/STLport node allocator _S_chunk_alloc (tail recursion as a loop) (cont, r8). */
typedef struct PoolNode { struct PoolNode *next; } PoolNode;
extern PoolNode *lbl_88D49310[16];      /* free lists */
extern char *lbl_88D49354;              /* _S_start_free */
extern char *lbl_88D49358;              /* _S_end_free */
extern unsigned lbl_88D4935C;           /* _S_heap_size */
extern void *lbl_88D45B38;              /* allocator hook */
#ifndef _MSC_VER
#define __declspec(x)
#endif
__declspec(noalias) __declspec(restrict) void *ts4_crt_nh_malloc_88565258(unsigned n);
void *ts4_node_dispatch_default_88613350(void *alloc, unsigned n);

static __inline void *pool_stl_new(unsigned n)
{
    if (lbl_88D45B38 == 0)
        return ts4_crt_nh_malloc_88565258(n);
    return ts4_node_dispatch_default_88613350(lbl_88D45B38, n);
}

/* 0x8815E1D8 */
char *ts4_pool_chunk_alloc_8815E1D8(unsigned size, int *nobjs)
{
    for (;;) {
        char *result;
        unsigned total = size * *nobjs;
        unsigned left = lbl_88D49358 - lbl_88D49354;
        if (left >= total) {
            result = lbl_88D49354;
            lbl_88D49354 += total;
            return result;
        } else if (left >= size) {
            *nobjs = (int)(left / size);
            total = size * *nobjs;
            result = lbl_88D49354;
            lbl_88D49354 += total;
            return result;
        } else {
            unsigned get = 2 * total + (((lbl_88D4935C >> 4) + 7) & ~7u);
            if (left > 0) {
                PoolNode **list = &lbl_88D49310[(left - 1) >> 3];
                ((PoolNode *)lbl_88D49354)->next = *list;
                *list = (PoolNode *)lbl_88D49354;
            }
            lbl_88D49354 = (char *)pool_stl_new(get);
            if (lbl_88D49354 == 0) {
                unsigned i;
                for (i = size; i <= 128; i += 8) {
                    PoolNode **list = &lbl_88D49310[(i - 1) >> 3];
                    PoolNode *p = *list;
                    if (p != 0) {
                        *list = p->next;
                        lbl_88D49354 = (char *)p;
                        lbl_88D49358 = lbl_88D49354 + i;
                        goto again;
                    }
                }
                lbl_88D49358 = 0;
                lbl_88D49354 = (char *)pool_stl_new(get);
            }
            lbl_88D4935C += get;
            lbl_88D49358 = lbl_88D49354 + get;
        }
    again:;
    }
}
