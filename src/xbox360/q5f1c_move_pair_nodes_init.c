/* Movement helper: bind the owner and create its two typed nodes (Swing_DLL.xex 0x88691980, 0x1b8 bytes).
 * Stores the owner at +4, reserves two slots in the pointer vector at +8 (heap allocator, memmove, free of
 * the old buffer), then allocates two 0x14-byte nodes (vtables lbl_880F4858 and lbl_880F4860), tags them
 * 0xa42c93be and 0x063194fc, points each at the owner and appends it to the vector.
 * allocate and reserve are forceinline (the allocator is expanded twice). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1cNode { const void *vt; u8 active; char pad5[3]; int f8; u32 tag; void *owner; } Q5f1cNode;
typedef struct Q5f1cNodeVec { Q5f1cNode **first; Q5f1cNode **last; Q5f1cNode **end; } Q5f1cNodeVec;
typedef struct Q5f1cNodeHost { int f0; void *owner; Q5f1cNodeVec nodes; } Q5f1cNodeHost;
extern void *lbl_88D45B38;
extern const char lbl_880F4858[];
extern const char lbl_880F4860[];
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *heap);
void *ts4_node_alloc_for_owner_88613570(void *alloc, u32 size, u32 align, void *owner);
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, int a, int b);
void *fn_88562DC0(void *dst, const void *src, u32 n);
void ts4_destroy_owned_object(void *obj);
void ts4_u32_vec_push_back_881898E8(Q5f1cNodeVec *v, Q5f1cNode **value);
#ifdef _MSC_VER
#define Q5_INLINE static __forceinline
#define Q5_SOFT_INLINE static __inline
#else
#define Q5_INLINE static inline
#define Q5_SOFT_INLINE static inline
#endif

Q5_INLINE Q5f1cNode **allocate(Q5f1cNodeVec *v, u32 n)
{
    return (Q5f1cNode **)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, n * sizeof(Q5f1cNode *), 4, &v->end);
}

Q5_SOFT_INLINE void copy_elems(Q5f1cNode **first, Q5f1cNode **last, Q5f1cNode **dest)
{
    if (last != first) fn_88562DC0(dest, first, (char *)last - (char *)first);
}

Q5_INLINE void reserve(Q5f1cNodeVec *v, u32 n)
{
    Q5f1cNode **first = v->first;
    if ((u32)(v->end - first) < n) {
        Q5f1cNode **last = v->last;
        int size = v->last - v->first;
        if (first != 0) {
            Q5f1cNode **buffer = allocate(v, n);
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


Q5_INLINE Q5f1cNode *node_new(const void *vt)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, sizeof(Q5f1cNode), 4, 0, 2);
    Q5f1cNode *n;
    if (p != 0) {
        n = (Q5f1cNode *)p;
        n->tag = 0;
        n->vt = vt;
    } else {
        n = 0;
    }
    return n;
}
void ts4_move_pair_nodes_init_88691980(Q5f1cNodeHost *s, void *owner)
{
    s->owner = owner;
    reserve(&s->nodes, 2);
    {
        void *o = s->owner;
        Q5f1cNode *n = node_new(lbl_880F4858);
        Q5f1cNode *slot = n;
        slot->tag = 0xa42c93be;
        n->owner = o;
        n->active = 0;
        n->f8 = 0;
        ts4_u32_vec_push_back_881898E8(&s->nodes, &slot);
    }
    {
        void *o = s->owner;
        Q5f1cNode *n = node_new(lbl_880F4860);
        Q5f1cNode *slot = n;
        slot->tag = 0x063194fc;
        n->owner = o;
        n->active = 0;
        n->f8 = 0;
        ts4_u32_vec_push_back_881898E8(&s->nodes, &slot);
    }
}

