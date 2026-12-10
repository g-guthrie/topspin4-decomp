/* Q5 F1k: Swing_DLL.xex 0x886290B0 (eng): constructor of a text sink with a 0x1000-byte inline buffer.
 * Sets the vtable lbl_880DC520, empties the word vector at +4, points the cursor (+0x1010) at the inline buffer
 * (+0x10) and terminates it, clears +0x1014 / +0x101C / flag +0x1020, then reserves 0x40 slots in the vector
 * (heap allocator, memmove, free of the old buffer; same forceinline reserve as ts4_move_pair_nodes_init_88691980). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1kWordVec { u32 *first; u32 *last; u32 *end; } Q5f1kWordVec;
typedef struct Q5f1kTextSink {
    const void *vt;        /* +0x0000 */
    Q5f1kWordVec words;    /* +0x0004 */
    char buf[0x1000];      /* +0x0010 */
    char *cur;             /* +0x1010 */
    u32 f1014;             /* +0x1014 */
    u32 f1018;             /* +0x1018 */
    u32 f101c;             /* +0x101C */
    u8 f1020;              /* +0x1020 */
} Q5f1kTextSink;
extern void *lbl_88D45B38;
extern const char lbl_880DC520[];
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *heap);
void *ts4_node_alloc_for_owner_88613570(void *alloc, u32 size, u32 align, void *owner);
void *fn_88562DC0(void *dst, const void *src, u32 n);
void ts4_destroy_owned_object(void *obj);
#ifdef _MSC_VER
#define Q5F1K_INLINE static __forceinline
#define Q5F1K_SOFT_INLINE static __inline
#else
#define Q5F1K_INLINE static inline
#define Q5F1K_SOFT_INLINE static inline
#endif

Q5F1K_INLINE u32 *q5f1k_allocate(Q5f1kWordVec *v, u32 n)
{
    return (u32 *)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, n * sizeof(u32), 4, &v->end);
}
Q5F1K_SOFT_INLINE void q5f1k_copy_elems(u32 *first, u32 *last, u32 *dest)
{
    if (last != first) fn_88562DC0(dest, first, (char *)last - (char *)first);
}
Q5F1K_INLINE void q5f1k_reserve(Q5f1kWordVec *v, u32 n)
{
    u32 *first = v->first;
    if ((u32)(v->end - first) < n) {
        u32 *last = v->last;
        int size = v->last - v->first;
        if (first != 0) {
            u32 *buffer = q5f1k_allocate(v, n);
            q5f1k_copy_elems(first, last, buffer);
            first = buffer;
            ts4_destroy_owned_object(v->first);
        } else {
            first = q5f1k_allocate(v, n);
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}
Q5F1K_SOFT_INLINE void q5f1k_vec_init(Q5f1kWordVec *v)
{
    v->first = 0;
    v->last = 0;
    v->end = 0;
}

Q5f1kTextSink *ts4_text_sink_ctor_886290B0(Q5f1kTextSink *self)
{
    self->vt = lbl_880DC520;
    q5f1k_vec_init(&self->words);
    self->cur = self->buf;
    *self->cur = 0;
    self->f1014 = 0;
    self->f1020 = 0;
    self->f101c = 0;
    q5f1k_reserve(&self->words, 0x40);
    return self;
}
