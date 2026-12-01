/* Renderer: destructor body of the object with vtable lbl_880F20EC. It owns a 16-byte member at +0x11C
 * (cleared first, released last) and two engine-heap vectors at +0x12C and +0x13C, which are emptied and
 * then released last to first with the inline "heap free" (main heap lbl_88D45B38 when it exists, else
 * CRT free; CRT free is __declspec(noalias) as in the MSVC headers, see q5s_rend_dtor_heapbuf.c).
 * LTCG route, /Oc, no context. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#define TS4_REND_NOALIAS __declspec(noalias)
#else
#define TS4_REND_FI static inline
#define TS4_REND_NOALIAS
#endif

typedef struct Ts4RendHeapBuf {
    void *data;     /* +0x00 */
    void *end;      /* +0x04 */
    int size;       /* +0x08 third argument of the heap free */
} Ts4RendHeapBuf;

extern void *lbl_88D45B38;      /* main heap */
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);     /* heap free */
extern TS4_REND_NOALIAS void fn_885651F8(void *data);                                   /* CRT free */
extern void fn_8825FE68(void *v);                           /* clear the +0x11C member */
extern void ts4_if_call_seq_u32_off0_8825FEC8(void *v);     /* release the +0x11C member */
extern void ts4_object_finalize(void *v);
extern void ts4_vec10c_trim_882200D8(void *v);
extern char lbl_880F20EC[];

TS4_REND_FI void ts4_rend_heap_buf_free(Ts4RendHeapBuf *b)
{
    if (b->data) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b->data, b->size);
        else
            fn_885651F8(b->data);
    }
}

typedef struct Ts4RendVecPairObject {
    void *vt;               /* +0x000 V 88745F58: lbl_880F20EC */
    char p004[0x118];
    char m11c[0x10];        /* +0x11C V 88745F58 */
    Ts4RendHeapBuf v12c;    /* +0x12C V 88745F58 */
    char p138[4];
    Ts4RendHeapBuf v13c;    /* +0x13C V 88745F58 */
} Ts4RendVecPairObject;

void ts4_rend_vec_pair_object_dtor_88745F58(Ts4RendVecPairObject *o)
{
    o->vt = lbl_880F20EC;
    fn_8825FE68(o->m11c);
    ts4_object_finalize(&o->v12c);
    ts4_vec10c_trim_882200D8(&o->v13c);
    ts4_rend_heap_buf_free(&o->v13c);
    ts4_rend_heap_buf_free(&o->v12c);
    ts4_if_call_seq_u32_off0_8825FEC8(o->m11c);
}
