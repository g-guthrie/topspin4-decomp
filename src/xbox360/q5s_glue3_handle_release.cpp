/* 887EB4A0: under the owner lock, drops one reference from every live slot
 * named by the handle list (handle & 0x3FFF indexes the 20-byte slot table,
 * the slot id must equal the handle). The bool local compared == true gives
 * the target's clrlwi/cmplwi 1 test. */
typedef unsigned int u32;
struct GlueLock { virtual void v00(); virtual void lock(); virtual void unlock(); };
struct GlueLockHolder { u32 f0, f4; GlueLock lk; };
struct GlueRefCount { char pad[0xc]; int refs; };
struct GlueRefObj { char pad[0xc]; GlueRefCount *rc; };
struct GlueSlot { u32 id; u32 f4; GlueRefObj *obj; u32 fc, f10; };
struct GlueSlotVec {
    GlueSlot *first, *last;
    u32 size() const { return last - first; }
    GlueSlot &operator[](u32 i) const { return first[i]; }
};
struct GlueSlotTable { char pad[0x30]; GlueSlotVec slots; };
struct GlueHandleVec { u32 *begin, *end; };
struct GlueSlotOwner { char pad[0x1c]; GlueLockHolder *lockh; GlueSlotTable *table; };

extern "C" void ts4_glue_release_handles_887EB4A0(GlueSlotOwner *self, GlueHandleVec *hv)
{
    GlueLock *lk = &self->lockh->lk;
    lk->lock();
    for (u32 *it = hv->begin; it != hv->end; ++it) {
        u32 h = *it;
        GlueSlotTable *t = self->table;
        u32 idx = h & 0x3FFF;
        bool ok = idx < t->slots.size() && t->slots[idx].id == h;
        if (ok == true) {
            GlueRefCount *rc = t->slots[idx].obj->rc;
            if (rc != 0)
                rc->refs--;
        }
    }
    lk->unlock();
}
