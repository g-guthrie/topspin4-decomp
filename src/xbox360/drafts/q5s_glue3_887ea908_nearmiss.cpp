/* nearmiss: 62 off (LTCG /Oc; context pp1_pool_primer.c plus flags(/Ob1):src/xbox360/me_ts4_handle_is_valid_887E9D78.c so the callee stays a call and r4 survives it). Concrete blocker: the returned refcount pointer. The target keeps it in r11, stores it once to a stack temp (0x50) for the grow call and reloads it only after that call, and holds a function-wide zero in r28 with no entry store. An address-taken result local gives either an entry store of 0 (this file) or reloads after every field store; push_back by value keeps it in a saved register instead. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
struct GlueRefObj;
struct GlueRefCount { GlueRefObj *obj; u32 f4, f8; int refs; };
struct GlueRefObj { char pad[0xc]; GlueRefCount *rc; unsigned char dead; };
struct GlueSlot { u32 id; u32 f4; GlueRefObj *obj; u32 fc, f10; };
struct GlueRcVec {
    GlueRefCount **first, **last, **end;
    void push_back(GlueRefCount *const &v);
};
struct GlueSlotTable { char pad[0x20]; GlueRcVec refs; char pad2[0x4]; GlueSlot *slots; };
extern "C" unsigned char fn_887E9D78(GlueSlotTable *t, u32 h, unsigned char mode);
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern "C" void ts4_vector_grow_append_scalar4_88174A38(void *vec, void *where, const void *val);
extern "C" void *lbl_88D45B38;

__forceinline void GlueRcVec::push_back(GlueRefCount *const &v)
{
    if (last != end) {
        if (last) *last = v;
        ++last;
    } else {
        ts4_vector_grow_append_scalar4_88174A38(this, last, &v);
    }
}

static __forceinline GlueRefCount *new_refcount()
{
    GlueRefCount *m = (GlueRefCount *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x10, 4, 0, 2);
    GlueRefCount *p;
    if (m) { m->obj = 0; m->f4 = 0; m->f8 = 0; m->refs = 0; p = m; } else p = 0;
    return p;
}

extern "C" GlueRefCount *ts4_glue_handle_acquire_rc_887EA908(GlueSlotTable *t, u32 h)
{
    GlueRefCount *rc = 0;
    if (fn_887E9D78(t, h, 0) == 1) {
        GlueSlot *s = &t->slots[h & 0x3FFF];
        GlueRefObj *o = s->obj;
        if (!o->dead) {
            GlueRefCount *old = o->rc;
            if (old) {
                old->refs++;
                return old;
            }
            rc = new_refcount();
            if (rc) {
                rc->refs = 1;
                rc->obj = s->obj;
                o->rc = rc;
                t->refs.push_back(rc);
            }
        }
    }
    return rc;
}
