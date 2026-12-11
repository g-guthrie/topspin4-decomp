/* 0x881800D8: sister of 0x88181240 (q5s_cont_r6_event_alloc.cpp): one heap block holding a 0x30-byte payload and
 * the 0x1C-byte event record. Two one-word handle classes give the double stores at +0x04/+0x08. The 1.0f at +0x2C
 * must be the literal (pooled with g_ts4_script_constants[0]); reading the global keeps its load late. */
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
struct EvPayload2 {               /* 0x30 */
    unsigned int name_hash;       /* +0x00 */
    EvTarget target_a;            /* +0x04 */
    EvTarget target_b;            /* +0x08 */
    int index_a;                  /* +0x0C */
    int arg;                      /* +0x10 */
    int index_b;                  /* +0x14 */
    float x, y, z;                /* +0x18 */
    bool flag;                    /* +0x24 */
    int count;                    /* +0x28 */
    float scale;                  /* +0x2C */
    EvPayload2()
    {
        name_hash = 0; target_a = EvTarget(); target_b = EvTarget(); index_a = -1; arg = 0; index_b = -1;
        x = g_ts4_event_value; y = g_ts4_event_value; z = g_ts4_event_value; flag = false; count = 0;
        scale = 1.0f;
    }
};
struct EvRef { unsigned int size; void *payload; };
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

extern "C" Event *ts4_event_alloc_payload30_881800D8(EvQueue *q, unsigned int name_hash, EvPair extra)
{
    char *mem = (char *)ts4_node_dispatch_8860DCF8(q->heap, sizeof(EvPayload2) + sizeof(Event), 4, 2);
    EvPayload2 *p = new (mem) EvPayload2;
    EvRef r;
    r.size = sizeof(EvPayload2);
    r.payload = p;
    return new (mem + sizeof(EvPayload2)) Event(name_hash, r, extra);
}
