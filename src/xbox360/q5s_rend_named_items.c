/* Renderer: 0x8877DF00 destroys every item of the pointer vector at +0x24 and empties the vector. An item
 * holds a reference-counted string at +4 (the text pointer sits 0x10 past its header; the count at header
 * +0xC is dropped with an interlocked decrement and the header is handed back to its allocator through
 * virtual slot 2 when it reaches zero). The item itself is returned to the engine heap: to the range owner
 * found for its address, else to the heap's fallback node at +0x24. The vector is then emptied
 * (erase(begin, end), which shows as copy(last, last, first)).
 * The end pointer is read through the object before the vector pointer is formed; reading it through the
 * vector pointer swaps the two loads. LTCG route, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
extern long _InterlockedDecrement(volatile long *value);
#pragma intrinsic(_InterlockedDecrement)
#else
#define TS4_REND_FI static inline
long _InterlockedDecrement(volatile long *value);
#endif

typedef struct Ts4RendHeapRoot { u8 p00[0x24]; void *fallback; /* +0x24 V 8877DF00 */ } Ts4RendHeapRoot;
extern Ts4RendHeapRoot *lbl_88D45B38;   /* main heap */
extern void *ts4_find_range_owner_8860D360(Ts4RendHeapRoot *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *owner, void *p);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);    /* CRT memmove */

typedef struct Ts4RendStrAlloc Ts4RendStrAlloc;
typedef struct Ts4RendStrAllocVt {
    void *slot0, *slot1;
    void (*release)(Ts4RendStrAlloc *a, void *rep);     /* +0x08 V 8877DF00 */
} Ts4RendStrAllocVt;
struct Ts4RendStrAlloc { Ts4RendStrAllocVt *vt; };
/* String header, 0x10 bytes before the text. */
typedef struct Ts4RendStrRep {
    Ts4RendStrAlloc *alloc;     /* +0x00 V 8877DF00 */
    u32 m04, m08;
    volatile long refs;         /* +0x0C V 8877DF00 */
} Ts4RendStrRep;
typedef struct Ts4RendNamedItem {
    u32 m00;
    char *text;                 /* +0x04 V 8877DF00 */
} Ts4RendNamedItem;
typedef struct Ts4RendNamedItemVec {
    Ts4RendNamedItem **begin;   /* +0x00 V 8877DF00 */
    Ts4RendNamedItem **end;     /* +0x04 V 8877DF00 */
} Ts4RendNamedItemVec;
typedef struct Ts4RendNamedItemOwner {
    u8 p00[0x24];
    Ts4RendNamedItemVec items;  /* +0x24 V 8877DF00 */
} Ts4RendNamedItemOwner;

TS4_REND_FI void ts4_rend_str_release(char *text)
{
    Ts4RendStrRep *r = (Ts4RendStrRep *)(text - 0x10);
    if (_InterlockedDecrement(&r->refs) == 0)
        r->alloc->vt->release(r->alloc, r);
}

TS4_REND_FI void ts4_rend_heap_return(void *p)
{
    Ts4RendHeapRoot *h = lbl_88D45B38;
    void *r = ts4_find_range_owner_8860D360(h, p);
    if (r)
        ts4_node_visit_8860DBC8(r, p);
    else
        ts4_node_visit_8860DBC8(h->fallback, p);
}

TS4_REND_FI Ts4RendNamedItem **ts4_rend_named_item_copy(Ts4RendNamedItem **first, Ts4RendNamedItem **last,
                                                        Ts4RendNamedItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Ts4RendNamedItem **)fn_88562DC0(dest, first, n);
        return (Ts4RendNamedItem **)((char *)dest + n);
    }
}

void ts4_rend_named_items_destroy_all_8877DF00(Ts4RendNamedItemOwner *s)
{
    Ts4RendNamedItem **end = s->items.end;
    Ts4RendNamedItemVec *v = &s->items;
    Ts4RendNamedItem **it;
    for (it = v->begin; it != end; ++it) {
        Ts4RendNamedItem *o = *it;
        if (o) {
            ts4_rend_str_release(o->text);
            ts4_rend_heap_return(o);
        }
    }
    v->end = ts4_rend_named_item_copy(v->end, v->end, v->begin);
}
