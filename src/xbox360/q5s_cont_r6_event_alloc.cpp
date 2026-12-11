/* 0x88181240: allocate a 0x18-byte event payload plus a 0x1C-byte event record in one heap block.
 * The payload's target handle is a one-word class whose default ctor zeroes it; the payload ctor then
 * assigns a fresh EvTarget() again. The ctor-store and the assign are kept as two stores (+0x04 twice),
 * which is what the target does. A plain int field gives one store; a volatile pin gives the wrong order. */
#include "include/ts4/ts4.h"
#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#endif
extern "C" const float g_ts4_event_value; /* 0.0f, pooled at 0x8814B440 */
struct EvTarget {
    void *obj;
    EvTarget() : obj(0) {}
};
struct EvPayload {                /* 0x18 */
    unsigned int name_hash;       /* +0x00 */
    EvTarget target;              /* +0x04 */
    int arg_a;                    /* +0x08 */
    int arg_b;                    /* +0x0C */
    int arg_c;                    /* +0x10 */
    float value;                  /* +0x14 */
    EvPayload() { name_hash = 0; target = EvTarget(); arg_a = 0; arg_b = 0; arg_c = 0; value = g_ts4_event_value; }
};
struct EvRef { unsigned int size; EvPayload *payload; };
struct EvPair { int first; int second; };
struct Event {                    /* 0x1C */
    unsigned int name_hash;       /* +0x00 */
    EvRef data;                   /* +0x04 */
    EvPair extra;                 /* +0x0C */
    int f14;                      /* +0x14 */
    unsigned char f18;            /* +0x18 */
    Event(unsigned int h, EvRef d, EvPair e) : name_hash(h), data(d), extra(e), f14(0), f18(0) {}
};
struct EvQueue { char pad[0x2c]; void *heap; };
extern "C" void *ts4_node_dispatch_8860DCF8(void *heap, unsigned int size, unsigned int align, unsigned int flags);

extern "C" Event *ts4_event_alloc_88181240(EvQueue *q, unsigned int name_hash, EvPair extra)
{
    char *mem = (char *)ts4_node_dispatch_8860DCF8(q->heap, sizeof(EvPayload) + sizeof(Event), 4, 2);
    EvPayload *p = new (mem) EvPayload;
    EvRef r;
    r.size = sizeof(EvPayload);
    r.payload = p;
    return new (mem + sizeof(EvPayload)) Event(name_hash, r, extra);
}
