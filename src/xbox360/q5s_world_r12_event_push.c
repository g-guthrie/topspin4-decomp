/* 0x888CC9D8: queue an event record (0x30 bytes) on the owner's event list. Stamps the record with
 * the owner's current tick and source id, drops the oldest record when the list is full, then
 * appends a copy. Returns whether a record was given. Plain route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldEvPush_Event {
    u32 a;          /* +0x00 */
    u32 hash;       /* +0x04 */
    u32 id;         /* +0x08 */
    int c;          /* +0x0C */
    u32 tick;       /* +0x10 */
    int source;     /* +0x14 */
    float f[3];     /* +0x18 */
    u8 b;           /* +0x24 */
    u32 g;          /* +0x28 */
    float w;        /* +0x2C */
} Q5sWorldEvPush_Event; /* 0x30 */
typedef struct Q5sWorldEvPush_Vec { Q5sWorldEvPush_Event *first, *last, *cap; } Q5sWorldEvPush_Vec;
typedef struct Q5sWorldEvPush_Queue {
    char pad_00[0x1c];
    Q5sWorldEvPush_Vec events;  /* +0x1C */
} Q5sWorldEvPush_Queue;
typedef struct Q5sWorldEvPush_Owner {
    char pad_00[0x1c];
    void *handler;              /* +0x1C */
    Q5sWorldEvPush_Queue *queue;/* +0x20 */
    char pad_24[0x28];
    u32 *tick;                  /* +0x4C */
    int source;                 /* +0x50 */
} Q5sWorldEvPush_Owner;

extern float g_ts4_event_value;
extern const float g_ts4_script_constants[];
extern Q5sWorldEvPush_Event *ts4_rec30_copy_881A9BE8(Q5sWorldEvPush_Event *first, Q5sWorldEvPush_Event *last, Q5sWorldEvPush_Event *dest);
extern void ts4_vector_push_back_copy_8817E2E0(Q5sWorldEvPush_Vec *v, const Q5sWorldEvPush_Event *item);
extern void *ts4_memset(void *p, int c, u32 n);

static __inline int q5s_world_evpush_size(const Q5sWorldEvPush_Vec *v) { return (int)(v->last - v->first); }
static __inline int q5s_world_evpush_capacity(const Q5sWorldEvPush_Vec *v) { return (int)(v->cap - v->first); }
static __inline void q5s_world_evpush_pop_front(Q5sWorldEvPush_Vec *v)
{
    Q5sWorldEvPush_Event *first = v->first;
    if (first + 1 != v->last)
        ts4_rec30_copy_881A9BE8(first + 1, v->last, first);
    v->last--;
}

int ts4_world_event_push_888CC9D8(Q5sWorldEvPush_Owner *self, Q5sWorldEvPush_Event *ev)
{
    if (self->handler && ev) {
        Q5sWorldEvPush_Event t;
        ev->a = 0;
        ev->tick = *self->tick;
        ev->source = self->source;
        if (q5s_world_evpush_size(&self->queue->events) >= q5s_world_evpush_capacity(&self->queue->events))
            q5s_world_evpush_pop_front(&self->queue->events);
        t.a = 0;
        t.hash = 0;
        t.id = 0;
        t.tick = 0;
        t.c = -1;
        t.source = -1;
        t.f[0] = g_ts4_event_value;
        t.f[1] = g_ts4_event_value;
        t.f[2] = g_ts4_event_value;
        t.b = 0;
        t.g = 0;
        t.w = g_ts4_script_constants[0];
        ts4_memset(&t, 0, sizeof(t));
        t.a = ev->a;
        t.hash = ev->hash;
        t.id = ev->id;
        t.c = ev->c;
        t.tick = ev->tick;
        t.source = ev->source;
        t.f[0] = ev->f[0];
        t.f[1] = ev->f[1];
        t.f[2] = ev->f[2];
        t.b = ev->b;
        t.g = ev->g;
        t.w = ev->w;
        ts4_vector_push_back_copy_8817E2E0(&self->queue->events, &t);
    }
    return 0 != ev;
}
