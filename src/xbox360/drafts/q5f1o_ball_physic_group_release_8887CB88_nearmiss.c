/* nearmiss: 2 off (perm best 2, 225 candidates); blocker: cmplw operand order in the layer-id find at
 * 0x8887CC80 / 0x8887CD38 (target compares self id (r8) against layer id (r9) with the layer id loaded first). */
/* Swing_DLL.xex 0x8887CB88 (ball): releases a physics group from the world wrapper (lbl_88D459C4).
 * Removes every body of the system (+0x18) from the world and drops its reference, unregisters and
 * deletes the entries of the two pointer vectors (+0x20 through the world layer whose id matches
 * +0x10, then +0x2c likewise), empties both vectors and drops the references to the system (+0x18)
 * and to the object at +0x14. Plain route. The name stays fn_: cx32_game_a.c calls it by that name. */
typedef unsigned int u32;
typedef unsigned short u16;
#ifdef _MSC_VER
#define Q5F1O_INL static __forceinline
#else
#define Q5F1O_INL static inline
#endif
typedef struct Ref Ref;
typedef struct RefVt { void (*destroy)(Ref *self, int flags); void *slot1; void (*shutdown)(Ref *self); } RefVt;
struct Ref { const RefVt *vt; u16 mem_size; short refs; };
typedef struct System { Ref base; u32 pad08; Ref **bodies; int body_count; } System;
typedef struct Layer { char pad00[0x14]; u32 id; } Layer;
typedef struct World { char pad00[0x40]; Layer **layers_begin; Layer **layers_end; } World;
typedef struct RefVec { Ref **begin; Ref **end; Ref **cap; } RefVec;
typedef struct Counted { char pad00[0x10]; int count; } Counted;
typedef struct Self {
    char pad00[0xc];
    int source;      /* +0x0c handle of a Counted, tested as a signed word */
    u32 id;
    Ref *owner;
    System *system;
    u32 pad1c;
    RefVec actions;
    RefVec listeners;
} Self;
extern World *lbl_88D459C4;
extern char *fn_88562DC0(char *dest, const char *src, unsigned n);
extern void ts4_world_set_release_by_key_8887B328(World *w, Ref *body, u32 *id);
extern void fn_88879B28(Layer *layer, Ref *item);
extern void fn_88879AA8(Layer *layer, Ref *item);
extern void fn_8887C4C0(Ref *item);

Q5F1O_INL void q5f1o_release(Ref *r)
{
    if (r->mem_size != 0) {
        r->refs--;
        if (r->refs == 0)
            r->vt->destroy(r, 1);
    }
}
Q5F1O_INL Ref **q5f1o_copy(Ref **first, Ref **last, Ref **dest)
{
    if (first == last) {
        return dest;
    } else {
        unsigned n = (unsigned)((char *)last - (char *)first);
        dest = (Ref **)fn_88562DC0((char *)dest, (const char *)first, n);
        return (Ref **)((char *)dest + n);
    }
}
Q5F1O_INL void q5f1o_clear(RefVec *v) { v->end = q5f1o_copy(v->end, v->end, v->begin); }
Q5F1O_INL int q5f1o_same_id(u32 a, u32 b) { return a == b; }
Q5F1O_INL void q5f1o_remove_action(World *w, Ref *item, const u32 *id)
{
    Layer **it = w->layers_begin;
    Layer **end = w->layers_end;
    for (; it != end; it++) {
        Layer *l = *it;
        if (l != 0 && l->id == *id) {
            fn_88879B28(l, item);
            break;
        }
    }
}
Q5F1O_INL void q5f1o_remove_listener(World *w, Ref *item, const u32 *id)
{
    Layer **it = w->layers_begin;
    Layer **end = w->layers_end;
    for (; it != end; it++) {
        Layer *l = *it;
        if (l != 0 && l->id == *id) {
            fn_88879AA8(l, item);
            break;
        }
    }
}
void fn_8887CB88(Self *self);
void fn_8887CB88(Self *self)
{
    World *w = lbl_88D459C4;
    Ref **it;
    int i, n;
    if (w == 0)
        return;
    if (self->source == 0 || ((Counted *)self->source)->count == 0)
        return;
    n = self->system->body_count;
    for (i = 0; i < n; i++) {
        Ref *b = self->system->bodies[i];
        if (b != 0) {
            ts4_world_set_release_by_key_8887B328(w, b, &self->id);
            q5f1o_release(b);
        }
    }
    for (it = self->actions.begin; it != self->actions.end; it++) {
        q5f1o_remove_action(w, *it, &self->id);
        fn_8887C4C0(*it);
        if (*it != 0)
            (*it)->vt->destroy(*it, 1);
    }
    q5f1o_clear(&self->actions);
    for (it = self->listeners.begin; it != self->listeners.end; it++) {
        q5f1o_remove_listener(w, *it, &self->id);
        (*it)->vt->shutdown(*it);
        if (*it != 0)
            (*it)->vt->destroy(*it, 1);
    }
    q5f1o_clear(&self->listeners);
    q5f1o_release(&self->system->base);
    q5f1o_release(self->owner);
}
