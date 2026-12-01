/* Renderer: vector of 12-byte data handles ({begin, end, capacity}; storage from the pool lbl_88D45B38 or
 * the CRT heap). LTCG route, /Oc. */
typedef unsigned int u32;

typedef struct Ts4RendHandle12 { u32 node, offset, extra; } Ts4RendHandle12;
typedef struct Ts4RendHandleVec {
    Ts4RendHandle12 *begin; /* +0x00 V 886F79F8 */
    Ts4RendHandle12 *end;   /* +0x04 V 886F79F8 */
    u32 capacity;           /* +0x08 V 886F79F8: passed to the pool free */
} Ts4RendHandleVec;

extern void *lbl_88D45B38;  /* pool allocator, null before it exists */
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *pool, void *p, u32 n);
extern void fn_885651F8(void *p);   /* CRT free */

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI Ts4RendHandle12 *ts4_rend_handle_move(Ts4RendHandle12 *first, Ts4RendHandle12 *last, Ts4RendHandle12 *dst)
{
    int n;
    for (n = (int)(last - first); n > 0; n--) *dst++ = *first++;
    return dst;
}
TS4_REND_FI void ts4_rend_pool_free(void *p, u32 n)
{
    if (lbl_88D45B38) ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, p, n);
    else fn_885651F8(p);
}

/* 0x886F79F8: destroy the vector: erase [begin, end) (the tail move of zero elements is kept by the
 * compiler), then free the storage. */
void ts4_rend_handle_vec_destroy_886F79F8(Ts4RendHandleVec *v)
{
    v->end = ts4_rend_handle_move(v->end, v->end, v->begin);
    if (v->begin) ts4_rend_pool_free(v->begin, v->capacity);
}
