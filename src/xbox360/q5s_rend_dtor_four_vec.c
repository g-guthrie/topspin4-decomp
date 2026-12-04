/* Renderer: 0x88755B50 destroys a block of four engine vectors at +0x00, +0x10, +0x20 and +0x30. The first
 * three are emptied through their out-of-line clear functions; the fourth holds 32-byte byte-aligned
 * elements and is emptied inline (erase(begin, end), which shows as copy(last, last, first) with one memcpy
 * call per element). The storage is then released last to first with the inline heap free (main heap
 * lbl_88D45B38 when it exists, else CRT free, declared noalias as in the MSVC headers); the +0x10 vector is
 * released by its own function. LTCG route, /Oc, no context. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#define TS4_REND_NOALIAS __declspec(noalias)
#else
#define TS4_REND_FI static inline
#define TS4_REND_NOALIAS
#endif

/* Engine vector: {begin, end, allocator word, capacity end}. */
typedef struct Ts4RendHeapVec {
    void *data;     /* +0x00 V 88755B50 */
    void *end;      /* +0x04 */
    int size;       /* +0x08 V 88755B50: third argument of the heap free */
    void *cap;      /* +0x0C */
} Ts4RendHeapVec;
/* The element is copied with a memcpy call, so it is byte aligned (a 32-byte character field). */
typedef struct Ts4RendName32 { char text[32]; } Ts4RendName32;
typedef struct Ts4RendName32Vec {
    Ts4RendName32 *data;    /* +0x00 V 88755B50 */
    Ts4RendName32 *end;     /* +0x04 V 88755B50 */
    int size;               /* +0x08 V 88755B50 */
    void *cap;              /* +0x0C */
} Ts4RendName32Vec;
typedef struct Ts4RendFourVecBlock {
    Ts4RendHeapVec v00;         /* +0x00 V 88755B50 */
    Ts4RendHeapVec v10;         /* +0x10 V 88755B50 */
    Ts4RendHeapVec v20;         /* +0x20 V 88755B50 */
    Ts4RendName32Vec names;     /* +0x30 V 88755B50 */
} Ts4RendFourVecBlock;

extern void *lbl_88D45B38;      /* main heap */
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);     /* heap free */
extern TS4_REND_NOALIAS void fn_885651F8(void *data);                                   /* CRT free */
extern void ts4_vec20_move_tail_88220998(Ts4RendHeapVec *v);        /* clear +0x00 */
extern void ts4_vec130_trim_882209F0(Ts4RendHeapVec *v);            /* clear +0x10 */
extern void ts4_vec24_move_tail_88220AA8(Ts4RendHeapVec *v);        /* clear +0x20 */
extern void ts4_if_call_seq_u32_off0_88261D00(Ts4RendHeapVec *v);   /* release +0x10 */

TS4_REND_FI void ts4_rend_heap_vec_free(Ts4RendHeapVec *b)
{
    if (b->data) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b->data, b->size);
        else
            fn_885651F8(b->data);
    }
}

TS4_REND_FI Ts4RendName32 *ts4_rend_name32_copy(Ts4RendName32 *f, Ts4RendName32 *l, Ts4RendName32 *d)
{
    int n;
    for (n = (int)(l - f); 0 < n; --n, ++f, ++d)
        *d = *f;
    return d;
}

TS4_REND_FI void ts4_rend_name32_vec_clear(Ts4RendName32Vec *v)
{
    v->end = ts4_rend_name32_copy(v->end, v->end, v->data);
}

void ts4_rend_four_vec_block_dtor_88755B50(Ts4RendFourVecBlock *s)
{
    ts4_vec20_move_tail_88220998(&s->v00);
    ts4_vec130_trim_882209F0(&s->v10);
    ts4_vec24_move_tail_88220AA8(&s->v20);
    ts4_rend_name32_vec_clear(&s->names);
    ts4_rend_heap_vec_free((Ts4RendHeapVec *)&s->names);
    ts4_rend_heap_vec_free(&s->v20);
    ts4_if_call_seq_u32_off0_88261D00(&s->v10);
    ts4_rend_heap_vec_free(&s->v00);
}
