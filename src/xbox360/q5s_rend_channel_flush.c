/* Renderer: four-channel value pusher (class with vtable lbl_880EFD3C). Slot 2 writes the pending float
 * of each bound channel item into the data handle bound to that channel and clears the item's dirty
 * flag. LTCG route, /Oc. */
#include "include/ts4/render.h"

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

typedef struct Ts4RendDataNode Ts4RendDataNode;
typedef struct Ts4RendDataNodeVt {
    void *slot_00[10];
    /* slot 10 (+0x28): address of `size` bytes of the value at `offset` */
    void *(*value_ptr)(Ts4RendDataNode *self, Ts4RendHandle *h, unsigned int offset, int size);
} Ts4RendDataNodeVt;
struct Ts4RendDataNode {
    Ts4RendDataNodeVt *vt;      /* +0x00 V 88770C70 */
};

/* Channel item: holds the value to push. */
typedef struct Ts4RendChannelItem {
    char pad_0000[8];
    float value;                /* +0x08 V 88770C70 */
    char pad_000C[0x5D];
    unsigned char dirty;        /* +0x69 V 88770C70: cleared after the push */
} Ts4RendChannelItem;

typedef struct Ts4RendChannelSet Ts4RendChannelSet;
typedef struct Ts4RendChannelSetVt {
    void *slot_00[9];
    void (*prepare)(Ts4RendChannelSet *self);   /* slot 9 (+0x24) */
} Ts4RendChannelSetVt;
struct Ts4RendChannelSet {
    Ts4RendChannelSetVt *vt;            /* +0x00 V 88770C70 */
    char pad_0004[4];
    Ts4RendChannelItem **items;         /* +0x08 V 88770C70: four item pointers */
    char pad_000C[8];
    unsigned char prepared;             /* +0x14 V 88770C70 */
    unsigned char locked;               /* +0x15 V 88770C70 */
    char pad_0016[0xE];
    Ts4RendHandle handles[4];           /* +0x24 V 88770C70: one data handle per channel */
};

TS4_REND_FI unsigned char ts4_rend_handle_invalid(Ts4RendHandle *h)
{
    return h->node == 0 || h->offset == TS4_REND_HANDLE_NO_OFFSET;
}

TS4_REND_FI float *ts4_rend_handle_float_ptr(Ts4RendHandle *h)
{
    Ts4RendDataNode *n = (Ts4RendDataNode *)(unsigned long)h->node;
    return (float *)n->vt->value_ptr(n, h, h->offset, 4);
}

TS4_REND_FI void ts4_rend_handle_set_float(Ts4RendHandle *h, float v)
{
    *ts4_rend_handle_float_ptr(h) = v;
}
/* 0x88770C70 */
void ts4_rend_channel_set_flush_88770C70(Ts4RendChannelSet *s)
{
    int i;
    if (!s->locked && !s->prepared)
        s->vt->prepare(s);
    for (i = 0; i < 4; i++) {
        if (s->items[i]) {
            Ts4RendHandle *h = &s->handles[i];
            if (!ts4_rend_handle_invalid(h)) {
                ts4_rend_handle_set_float(h, s->items[i]->value);
                s->items[i]->dirty = 0;
            }
        }
    }
}
