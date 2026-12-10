/* nearmiss: 13 off, plain and LTCG routes alike (perm_auto --targeted 240 s: best 13); the reserve(2) half matches.
 * Blocker: scheduling of the store prologue. The target materialises -1 (r8) before the two view addresses
 * (r7, r6), keeps `mr r11,r4` ahead of `li r30,0`, and emits `addi r3,r3,0x48` after the +8/+0xc/+0x10
 * stores (so those go through r3 and the later ones through r31); here the views come first (r8, r7, then -1
 * in r6) and the addi follows the id store. No effect: all 120 orders of the five store groups (flags+timer,
 * id, +8..+0x10, +0x14..+0x1c, ctx+views) (best stays this order), forceinline clear/bind helpers with id and
 * views as arguments, views through s->ctx, value locals, int pads. Worse: pointer locals for the two triples. */
/* Swan state block: reset and bind to its context (Swing_DLL.xex 0x886D26D0, 0x164 bytes).
 * Clears the flags and counters, sets the timer (+0x20) to -1.0f and the id (+4) to -1, records the context
 * and three views of it (+0x30, +0x270, the word at +0x18), reserves 100/100/5 slots in the three vectors at
 * +0x48/+0x54/+0x60 and 2 slots in the pointer vector at +0x3c (heap allocator, memmove, free of the old
 * buffer). allocate and reserve are __forceinline (the allocator is expanded twice). */
typedef unsigned char u8;
typedef struct Q5f1cPVec { void **first; void **last; void **end; } Q5f1cPVec;
typedef struct Q5f1cSwanCtx { char pad0[0x18]; void *f18; char pad1c[0x14]; char view30[0x240]; char view270[4]; } Q5f1cSwanCtx;
typedef struct Q5f1cSwanState {
    int f0;
    int id;
    int f8, fc, f10, f14, f18, f1c;
    float timer;
    u8 f24, f25, f26;
    Q5f1cSwanCtx *ctx;
    void *view30;
    void *view270;
    void *f34;
    int f38;
    Q5f1cPVec ptrs;
    char vec48[0xc];
    char vec54[0xc];
    char vec60[0xc];
} Q5f1cSwanState;
extern float g_ts4_script_constants[];
extern void *lbl_88D45B38;
extern void fn_881705B0(void *vec, unsigned int n);
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *heap);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned int size, unsigned int align, void *owner);
void *fn_88562DC0(void *dst, const void *src, unsigned int n);
void ts4_destroy_owned_object(void *obj);

#ifdef _MSC_VER
#define Q5_INLINE static __forceinline
#define Q5_SOFT_INLINE static __inline
#else
#define Q5_INLINE static inline
#define Q5_SOFT_INLINE static inline
#endif
Q5_INLINE void **allocate(Q5f1cPVec *v, unsigned int n)
{
    return (void **)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, n * sizeof(void *), 4, &v->end);
}

Q5_SOFT_INLINE void copy_elems(void **first, void **last, void **dest)
{
    if (last != first) fn_88562DC0(dest, first, (char *)last - (char *)first);
}

Q5_INLINE void reserve(Q5f1cPVec *v, unsigned int n)
{
    void **first = v->first;
    if ((unsigned int)(v->end - first) < n) {
        void **last = v->last;
        int size = v->last - v->first;
        if (first != 0) {
            void **buffer = allocate(v, n);
            copy_elems(first, last, buffer);
            first = buffer;
            ts4_destroy_owned_object(v->first);
        } else {
            first = allocate(v, n);
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}

void ts4_swan_state_init_886D26D0(Q5f1cSwanState *s, Q5f1cSwanCtx *ctx)
{
    s->f26 = 0;
    s->timer = g_ts4_script_constants[0x38 / 4];
    s->f24 = 0;
    s->f25 = 0;
    s->id = -1;
    s->f8 = 0;
    s->fc = 0;
    s->f10 = 0;
    s->f14 = 0;
    s->f18 = 0;
    s->f1c = 0;
    s->ctx = ctx;
    s->view30 = ctx->view30;
    s->view270 = ctx->view270;
    s->f34 = s->ctx->f18;
    fn_881705B0(s->vec48, 100);
    fn_881705B0(s->vec54, 100);
    fn_881705B0(s->vec60, 5);
    reserve(&s->ptrs, 2);
}
