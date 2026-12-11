/* nearmiss: 4 off (perm best 4, 306 candidates); blocker: two adjacent load pairs are swapped (pool
 * top/base of the second single push at 0x886A66BC, begin/end of the second vector at 0x886A6760);
 * LTCG /Oc gives the same 4. Tried: compare operand order, manual expansion, scoped loop variables. */
/* Swing_DLL.xex 0x886A65F8 (move): stops the running flow of a gameplay owner and gives its
 * objects back. When the flow flag (+0x324) is set: tags the hud record, notifies the debug sink,
 * returns the two single objects (+0x60, +0x5c) to the pool at +0x48 of the pool set (+0x64),
 * discards and shuts down every entry of the vector at +0x4, empties and returns every entry of
 * the vector at +0x10 to the pool set, and empties both vectors. Then emits one descriptor unless
 * either flow guard is set, and clears the hud word at +0x360. Plain route.
 * The name stays fn_: fk2_005.c refers to it by that name. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5F1O_INL static __forceinline
#else
#define Q5F1O_INL static inline
#endif
typedef struct Obj Obj;
typedef struct ObjVt { void (*slot[8])(Obj *self); } ObjVt;
struct Obj { const ObjVt *vt; };
typedef struct PtrVec { void **begin; void **end; void **cap; } PtrVec;
typedef struct Pool { void **base; char pad04[0x10]; void **top; } Pool;
typedef struct PoolSet { Pool items; char pad18[0x30]; Pool singles; } PoolSet;
typedef struct Flow { char pad000[0x324]; u8 running; char pad325[3]; u8 guard_328; u8 guard_329; } Flow;
typedef struct Hud { char pad000[0x34]; u32 tag; char pad038[0x328]; u32 word_360; } Hud;
typedef struct Debug { char pad000[0xf57]; u8 enabled; } Debug;
typedef struct Entry { const ObjVt *vt; char pad04[0xd]; u8 active; char pad12[0x52]; void *ring; } Entry;
typedef struct Item { char pad00[0x10]; PtrVec list; } Item;
typedef struct LinkOwner { char pad00[0x30]; Flow *flow; } LinkOwner;
typedef struct Link { u32 pad00; LinkOwner *owner; Obj *target; } Link;
typedef struct Desc { u32 w0; u32 w4; u32 w8; u32 hash; u32 w10; } Desc;
typedef struct Self {
    u32 pad00;
    PtrVec entries;   /* +0x04 */
    PtrVec items;     /* +0x10 */
    char pad1c[0xc];
    Debug *debug;     /* +0x28 */
    u32 pad2c;
    Flow *flow;       /* +0x30 */
    char pad34[0x10];
    Hud *hud;         /* +0x44 */
    char pad48[0x14];
    void *single_5c;
    void *single_60;
    PoolSet *pools;   /* +0x64 */
    u32 pad68;
    Link *link;       /* +0x6c */
    u32 pad70;
    Obj *sink;        /* +0x74 */
} Self;
extern void *lbl_88D45B08;
extern char *fn_88562DC0(char *dest, const char *src, unsigned n);
extern void fn_8869FE10(void *ring);
extern void ts4_desc_emit_88172DC8(void *self, Desc *d, int flag);

Q5F1O_INL void **q5f1o_copy(void **first, void **last, void **dest)
{
    if (first == last) {
        return dest;
    } else {
        unsigned n = (unsigned)((char *)last - (char *)first);
        dest = (void **)fn_88562DC0((char *)dest, (const char *)first, n);
        return (void **)((char *)dest + n);
    }
}
Q5F1O_INL void q5f1o_clear(PtrVec *v) { v->end = q5f1o_copy(v->end, v->end, v->begin); }
Q5F1O_INL void q5f1o_push(Pool *p, void *item)
{
    if (p->top != p->base) {
        p->top--;
        *p->top = item;
    }
}

void fn_886A65F8(Self *self)
{
    Link *link = self->link;
    if (!link->owner->flow->guard_328)
        link->target->vt->slot[5](link->target);
    if (self->flow->running) {
        void **it;
        void **begin;
        self->hud->tag = 0x23BAED9E;
        if (self->debug->enabled)
            self->sink->vt->slot[3](self->sink);
        self->flow->running = 0;
        q5f1o_push(&self->pools->singles, self->single_60);
        self->single_60 = 0;
        q5f1o_push(&self->pools->singles, self->single_5c);
        self->single_5c = 0;
        begin = self->entries.begin;
        it = self->entries.end;
        while (it != begin) {
            void **prev = it - 1;
            Entry *e = (Entry *)it[-1];
            if (e != 0 && e->active) {
                fn_8869FE10(e->ring);
                e->vt->slot[6]((Obj *)e);
            }
            it = prev;
        }
        q5f1o_clear(&self->entries);
        begin = self->items.begin;
        it = self->items.end;
        while (it != begin) {
            void **prev = it - 1;
            Item *m = (Item *)it[-1];
            if (m != 0) {
                q5f1o_clear(&m->list);
                q5f1o_push(&self->pools->items, m);
            }
            it = prev;
        }
        q5f1o_clear(&self->items);
    }
    if (!self->flow->guard_328 && !self->flow->guard_329) {
        Desc d;
        d.w0 = 0;
        d.w4 = 0;
        d.w8 = 0;
        d.hash = 0xBB9AEA01;
        d.w10 = 0;
        if (lbl_88D45B08 != 0)
            ts4_desc_emit_88172DC8(lbl_88D45B08, &d, 1);
    }
    self->hud->word_360 = 0;
}
