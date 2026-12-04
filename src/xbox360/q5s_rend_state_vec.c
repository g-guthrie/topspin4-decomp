/* Renderer: 0x88763C70 destroys every object of a pointer vector, last to first. Each object is first passed
 * to ts4_render_state_dispatch_88763B80 together with a scratch vector that lives for the whole walk, then
 * destroyed through virtual slot 1 with flags 1, and its slot is zeroed. Finally the vector is emptied
 * (erase(begin, end), which shows as copy(last, last, first)) and the scratch vector's storage is released
 * with the inline heap free (main heap lbl_88D45B38 when it exists, else CRT free, declared noalias as in
 * the MSVC headers). The walk is a reverse-iterator loop: the element is read through `it - 1`.
 * LTCG route, /Oc, no context. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#define TS4_REND_NOALIAS __declspec(noalias)
#else
#define TS4_REND_FI static inline
#define TS4_REND_NOALIAS
#endif
typedef unsigned int u32;
typedef struct Ts4RendStateObj Ts4RendStateObj;
typedef struct Ts4RendStateObjVt {
    void *slot0;
    void (*destroy)(Ts4RendStateObj *o, int flags);     /* +0x04 V 88763C70 */
} Ts4RendStateObjVt;
struct Ts4RendStateObj { Ts4RendStateObjVt *vt; };
/* Engine vector: {begin, end, allocator word, capacity end}. */
typedef struct Ts4RendStateVec {
    Ts4RendStateObj **begin;    /* +0x00 V 88763C70 */
    Ts4RendStateObj **end;      /* +0x04 V 88763C70 */
    u32 ctx;                    /* +0x08 V 88763C70: third argument of the heap free */
    Ts4RendStateObj **cap;      /* +0x0C */
} Ts4RendStateVec;

extern void *lbl_88D45B38;      /* main heap */
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, u32 size);     /* heap free */
extern TS4_REND_NOALIAS void fn_885651F8(void *data);                                   /* CRT free */
extern void ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(u32 *p);                          /* allocator word init */
extern void *fn_88562DC0(void *dst, const void *src, u32 n);                            /* CRT memmove */
extern void ts4_render_state_dispatch_88763B80(Ts4RendStateObj *o, Ts4RendStateVec *scratch);

TS4_REND_FI void ts4_rend_state_vec_init(Ts4RendStateVec *v)
{
    u32 tmp = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp);
    v->begin = 0;
    v->end = 0;
    v->ctx = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&v->ctx);
    v->cap = 0;
}

TS4_REND_FI void ts4_rend_state_vec_free(Ts4RendStateVec *v)
{
    if (v->begin) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, v->begin, v->ctx);
        else
            fn_885651F8(v->begin);
    }
}

TS4_REND_FI Ts4RendStateObj **ts4_rend_state_vec_copy(Ts4RendStateObj **first, Ts4RendStateObj **last,
                                                      Ts4RendStateObj **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Ts4RendStateObj **)fn_88562DC0(dest, first, n);
        return (Ts4RendStateObj **)((char *)dest + n);
    }
}

void ts4_rend_state_vec_destroy_all_88763C70(Ts4RendStateVec *s)
{
    Ts4RendStateVec scratch;
    Ts4RendStateObj **it, **first;
    ts4_rend_state_vec_init(&scratch);
    it = s->end;
    first = s->begin;
    while (it != first) {
        Ts4RendStateObj **p = it - 1;
        ts4_render_state_dispatch_88763B80(*p, &scratch);
        if (*p)
            (*p)->vt->destroy(*p, 1);
        *p = 0;
        it = p;
    }
    s->end = ts4_rend_state_vec_copy(s->end, s->end, s->begin);
    ts4_rend_state_vec_free(&scratch);
}
