/* Ball model: shut down an item group (Swing_DLL.xex 0x888AF978, 0x1ac bytes).
 * Finalizes the member at +0xbc, then for each of the three item vectors (+0x1c, +0x28, +0x40) shuts every item
 * down (slot 5), deletes it (slot 0, flag 1) and empties the vector (end = copy(end, end, begin)); the owned
 * pointers are deleted between the first two. Finally clears the active byte (+8) and trims the +0x10 list.
 * Match (F1 2026-12-10, LTCG /Oc --auto-context): the three release loops share one function-scope `end`/`it`
 * pair (one inline helper per vector packs the registers differently: 26 off, registers only); the emptying is
 * an inline helper taking &self->vec. */
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5F1B_INL static __forceinline
#else
#define Q5F1B_INL static inline
#endif
typedef struct Q5f1bGsItem Q5f1bGsItem;
typedef struct Q5f1bGsItemVt {
    void (*destroy)(Q5f1bGsItem *self, int flags);
    void *slot1[4];
    void (*shutdown)(Q5f1bGsItem *self);
} Q5f1bGsItemVt;
struct Q5f1bGsItem { const Q5f1bGsItemVt *vt; };
typedef struct Q5f1bGsVec { Q5f1bGsItem **begin; Q5f1bGsItem **end; Q5f1bGsItem **cap; } Q5f1bGsVec;
typedef struct Q5f1bGsGroup {
    char pad00[8];
    u8 active;
    char pad09[7];
    char list10[0xc];
    Q5f1bGsVec first;
    Q5f1bGsVec second;
    char pad34[0xc];
    Q5f1bGsVec third;
    char pad4c[0x70];
    char objbc[4];
} Q5f1bGsGroup;

extern char *fn_88562DC0(char *dest, const char *src, unsigned n);
void ts4_object_finalize(void *o);
void ts4_delete_all_ptr_vec_888AD658(Q5f1bGsGroup *self);
void ts4_vec204_move_tail_881B9148(void *p);

Q5F1B_INL Q5f1bGsItem **q5f1b_gs_copy(Q5f1bGsItem **first, Q5f1bGsItem **last, Q5f1bGsItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        unsigned n = (unsigned)((char *)last - (char *)first);
        dest = (Q5f1bGsItem **)fn_88562DC0((char *)dest, (const char *)first, n);
        return (Q5f1bGsItem **)((char *)dest + n);
    }
}
Q5F1B_INL void q5f1b_gs_clear(Q5f1bGsVec *v) { v->end = q5f1b_gs_copy(v->end, v->end, v->begin); }
#define Q5F1B_GS_RELEASE(v) \
    end = (v)->end; \
    for (it = (v)->begin; it != end; it++) { \
        (*it)->vt->shutdown(*it); \
        if (*it != 0) \
            (*it)->vt->destroy(*it, 1); \
    } \
    q5f1b_gs_clear(v);
void ts4_ball_group_shutdown_888AF978(Q5f1bGsGroup *self)
{
    Q5f1bGsItem **end;
    Q5f1bGsItem **it;
    ts4_object_finalize(self->objbc);
    Q5F1B_GS_RELEASE(&self->first)
    ts4_delete_all_ptr_vec_888AD658(self);
    Q5F1B_GS_RELEASE(&self->second)
    Q5F1B_GS_RELEASE(&self->third)
    self->active = 0;
    ts4_vec204_move_tail_881B9148(self->list10);
}
