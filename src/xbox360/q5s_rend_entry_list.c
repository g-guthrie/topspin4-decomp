/* Renderer: keyed entry lists. An owner keeps a vector of 0x20-byte entry objects at +0x64; an entry is
 * looked up by its key (+4) and created on demand from the main heap, then set up through vtable slot 4.
 * The engine's null key (engine+0x27C) never gets an entry. Two instances differ only in the entry class
 * (constructor). LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef struct Ts4RendJob Ts4RendJob;
typedef struct Ts4RendJobVtbl {
    void *slots_00[4];
    void (*setup)(Ts4RendJob *self, void *arg);   /* +0x10 */
} Ts4RendJobVtbl;
struct Ts4RendJob { Ts4RendJobVtbl *vt; u32 key; };
typedef struct Ts4RendJobVec { Ts4RendJob **first; Ts4RendJob **last; void *alloc; Ts4RendJob **end; } Ts4RendJobVec;
typedef struct Ts4RendJobOwner { char pad_0000[0x64]; Ts4RendJobVec jobs; } Ts4RendJobOwner;
typedef struct Ts4Engine { char pad_0000[0x27C]; u32 null_key; } Ts4Engine;
extern Ts4Engine *lbl_88D45B1C;
extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
extern void ts4_vector_grow_append_scalar4_8816DD48(Ts4RendJobVec *v, Ts4RendJob **where, Ts4RendJob **val);
extern Ts4RendJob *ts4_call_seq_ts4_call_seq_lbl_880F2148_88736F30_887464A8(void *mem);
extern Ts4RendJob *ts4_call_seq_ts4_call_seq_lbl_880F2148_88736F30_88746500(void *mem);
static __inline int ts4_rend_display_heap_flags(void)
{
    Ts4RendDisplay *d = lbl_88D45AD4;
    int flags = 0;
    if (d) flags = d->heap_flags;
    return flags;
}
static __inline void ts4_rend_job_vec_push(Ts4RendJobVec *v, Ts4RendJob *job)
{
    if (v->last != v->end) {
        if (v->last) *v->last = job;
        v->last++;
    } else {
        ts4_vector_grow_append_scalar4_8816DD48(v, v->last, &job);
    }
}
/* Find the entry with `key`, or allocate, construct and append one; then call its setup slot with `arg`. */
#define GET_OR_CREATE(NAME, CTOR) \
Ts4RendJob *NAME(Ts4RendJobOwner *self, u32 key, void *arg) \
{ \
    Ts4RendJob **it; \
    Ts4RendJob **end; \
    Ts4RendJob *res; \
    Ts4RendJobVec *v; \
    Ts4RendJob *result = 0; \
    if (lbl_88D45B1C->null_key != key) { \
    end = self->jobs.last; \
    v = &self->jobs; \
    for (it = v->first; it != end; it++) { \
        if (key == (*it)->key) { res = *it; goto found; } \
    } \
    { \
        void *mem = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x20, 4, ts4_rend_display_heap_flags(), 2); \
        Ts4RendJob *job = mem ? CTOR(mem) : 0; \
        job->key = key; \
        res = job; \
        ts4_rend_job_vec_push(v, job); \
    } \
found: \
    res->vt->setup(res, arg); \
    result = res; \
    } \
    return result; \
}
/* 0x8874E3F8 */
GET_OR_CREATE(ts4_rend_owner_get_or_create_entry_8874E3F8, ts4_call_seq_ts4_call_seq_lbl_880F2148_88736F30_887464A8)
/* 0x8874E518 */
GET_OR_CREATE(ts4_rend_owner_get_or_create_entry_8874E518, ts4_call_seq_ts4_call_seq_lbl_880F2148_88736F30_88746500)
