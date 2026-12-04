/* nearmiss: 56 off, mostly one register shift (LTCG /Oc); 0x88703788 destroys the active entries and the child
 * objects of a group, erases the child vector and resets the list at +0x10. Blocker: the first loop test loads
 * active.last (+0x58) before active.first (+0x54) but compares (first, last), and the body re-reads first
 * through the vector pointer; a cached `last`, a one-word struct copy (recipe 4) and a for(;;) form all load
 * first before last and CSE the body read. The rest of the function (child loop, erase, tail) matches in shape. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4RendChild Ts4RendChild;
typedef struct Ts4RendChildVtbl {
    void (*destroy)(Ts4RendChild *self, int free_memory);   /* +0x00 */
    void *slot_04;
    void (*detach)(Ts4RendChild *self);                      /* +0x08 */
} Ts4RendChildVtbl;
struct Ts4RendChild { Ts4RendChildVtbl *vt; };
typedef struct Ts4RendChildVec { Ts4RendChild **first; Ts4RendChild **last; } Ts4RendChildVec;
typedef struct Ts4RendIter { int p; } Ts4RendIter;
typedef struct Ts4RendActiveVec { Ts4RendIter first; Ts4RendIter last; } Ts4RendActiveVec;
typedef struct Ts4RendGroup {
    char pad_0000[8];
    u8 ready;                   /* +0x08 */
    char pad_0009[7];
    char list_10[0x44];         /* +0x10 */
    Ts4RendActiveVec active;    /* +0x54 */
    char pad_005C[8];
    Ts4RendChildVec children;   /* +0x64 */
} Ts4RendGroup;
extern void ts4_object_finalize(void *p);
extern void *fn_88562DC0(void *dst, const void *src, unsigned int n);   /* memmove */
extern void ts4_vec204_move_tail_881B9148(void *list);
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI Ts4RendChild **ts4_rend_child_move(Ts4RendChild **dst, Ts4RendChild **first, Ts4RendChild **last)
{
    if (first != last) {
        u32 n = (u32)((char *)last - (char *)first);
        dst = (Ts4RendChild **)((char *)fn_88562DC0(dst, first, n) + n);
    }
    return dst;
}
TS4_REND_FI void ts4_rend_child_vec_erase(Ts4RendChildVec *v, Ts4RendChild **first, Ts4RendChild **last)
{
    v->last = ts4_rend_child_move(first, last, v->last);
}
void f(Ts4RendGroup *self)
{
    Ts4RendActiveVec *active = &self->active;
    Ts4RendChild **it;
    Ts4RendChild **end;
    for (;;) {
        Ts4RendChild *c;
        {
            Ts4RendIter last = self->active.last;
            if (active->first.p == last.p) break;
        }
        c = *(Ts4RendChild **)(unsigned long)(u32)active->first.p;
        c->vt->detach(c);
        c->vt->destroy(c, 1);
    }
    ts4_object_finalize(active);
    end = self->children.last;
    for (it = self->children.first; it != end; it++) {
        if (*it) (*it)->vt->destroy(*it, 1);
    }
    ts4_rend_child_vec_erase(&self->children, self->children.first, self->children.last);
    self->ready = 0;
    ts4_vec204_move_tail_881B9148(self->list_10);
}
