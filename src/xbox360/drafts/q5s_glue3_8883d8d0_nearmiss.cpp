/* nearmiss: ~45 off (0x8883D8D0, LTCG /Oc, context pp1_pool_primer.c); concrete blocker: the key temporary's construction order.
 * Target stores id=0 (kept, not dead-store eliminated), slot.player=-1 and id=global->+0x27C all BEFORE the ts4_memset(&key.tag,0,8)
 * call. Every C++ ctor form tried either drops the zero store or puts the id store after the call; the halfword
 * tag copy (GlueSlotTag copy ctor through pointer bases) and push_back/grow_append shape already match.
 * Needs the real key class (probably a shared Ts4 id/tag type with its own ctors). */
typedef unsigned int u32;
typedef unsigned short u16;
extern "C" void *ts4_memset(void *d, int c, u32 n);
struct GlueSlotId { u32 v; GlueSlotId() : v(0) {} };
struct GlueSlotTag {
    u16 c[4];
    GlueSlotTag() {}
    GlueSlotTag(const GlueSlotTag &o)
    {
        for (int i = 0; i < 4; i++)
            c[i] = o.c[i];
    }
};
struct GlueSlotKey {
    GlueSlotId id;
    u16 kind;
    GlueSlotTag tag;
    GlueSlotKey(u32 v) { id.v = v; ts4_memset(&tag, 0, 8); }
};
struct GlueSlot {
    int player;
    GlueSlotKey key;
    GlueSlot(int p, const GlueSlotKey &k) : player(p), key(k) {}
};
struct GlueSlotVec { GlueSlot *first; GlueSlot *last; GlueSlot *end; };
struct GlueSlotOwner { char pad[0x68]; GlueSlotVec slots; };
struct GlueSlotSrc { char pad[0x27c]; u32 id; };
extern "C" {
extern GlueSlotSrc *lbl_88D45B1C;
void ts4_vec20_copy_tail_881AD9C8(GlueSlotVec *v);
void ts4_vector20_reserve_4_881AE378(GlueSlotVec *v);
void ts4_vector_grow_append_8827A650(GlueSlotVec *v, GlueSlot *where, const GlueSlot *val);
}
static inline void slot_push(GlueSlotVec *v, const GlueSlot &e)
{
    if (v->last != v->end) {
        if (v->last)
            *v->last = e;
        v->last++;
    } else {
        ts4_vector_grow_append_8827A650(v, v->last, &e);
    }
}

extern "C" void ts4_glue_slots_reset_8883D8D0(GlueSlotOwner *self)
{
    GlueSlotVec *v = &self->slots;
    ts4_vec20_copy_tail_881AD9C8(v);
    ts4_vector20_reserve_4_881AE378(v);
    for (int i = 0; i < 4; i++) {
        GlueSlotKey k(lbl_88D45B1C->id);
        slot_push(v, GlueSlot(-1, k));
    }
}
