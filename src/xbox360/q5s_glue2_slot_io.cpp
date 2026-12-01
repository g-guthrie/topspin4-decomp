/* q5s_glue2_slot_io.cpp - slot owner helpers and record-list serializers (Top Spin 4, Xbox 360).
 * 0x88870430: write the record count, then each 0x30 record whose pos is in [start, start+length), rebased.
 * 0x88870668: write the blob count, then id, byte size and bytes of each 0x50 blob.
 * 0x888705A0: copy key position (track, key) from the owner's tracks (slot 0) or slots[slot-1].
 * 0x88871A50: one-shot start: run the slot callback for slot idx while the pending flag is set.
 * Verified: fn_check_ltcg MATCH, MSVC 16.00.10224 /Oc LTCG, context fk_024.c (include
 * ts4_call_seq_fn_881A84E8_88871928) + pool primer. */
typedef unsigned int ts4_u32;
typedef unsigned char ts4_u8;

struct TS4GlueStream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void write(const void *data, unsigned int size); /* slot 4, +0x10 */
};

/* ---- 0x88870430 ---- */
struct TS4GlueRec30 { unsigned char pad0[0x10]; int pos; unsigned char pad14[0x1c]; };
struct TS4GlueRecList {
    TS4GlueRec30 *first;
    TS4GlueRec30 *last;
    TS4GlueRec30 *end;
    int count; /* +0xC */
};
extern "C" bool ts4_glue_reclist_save_range_88870430(TS4GlueRecList *self, TS4GlueStream *s, const int *start, const int *length)
{
    TS4GlueRec30 *it;
    TS4GlueRec30 *stop;
    int lo;
    int hi;
    self->count = self->last - self->first;
    s->write(&self->count, 4);
    hi = *length;
    it = self->first;
    lo = *start;
    stop = self->last;
    hi += lo;
    if (stop != it) {
        do {
            if (lo <= it->pos && hi > it->pos) {
                it->pos -= lo;
                s->write(it, 0x30);
            }
        } while (++it != stop);
    }
    return true;
}

/* ---- 0x88870668 ---- */
struct TS4GlueBlob50 {
    unsigned char *first;
    unsigned char *last;
    unsigned char pad8[0x44];
    unsigned int id; /* +0x4C */
};
struct TS4GlueBlobList {
    TS4GlueBlob50 *first;
    TS4GlueBlob50 *last;
    TS4GlueBlob50 *end;
    int count; /* +0xC */
};
extern "C" bool ts4_glue_bloblist_save_88870668(TS4GlueBlobList *self, TS4GlueStream *s)
{
    TS4GlueBlob50 *it;
    TS4GlueBlob50 *stop;
    self->count = self->last - self->first;
    s->write(&self->count, 4);
    it = self->first;
    stop = self->last;
    if (stop != it) {
        do {
            unsigned int id = it->id;
            unsigned int size;
            s->write(&id, 4);
            size = it->last - it->first;
            s->write(&size, 4);
            s->write(it->first, size);
        } while (++it != stop);
    }
    return true;
}

/* ---- 0x888705A0 ---- */
struct TS4GlueVec3f { float x, y, z; };
struct TS4GlueKey28 { TS4GlueVec3f pos; float rest[7]; };
struct TS4GlueTrack18 { ts4_u32 f0, f4, f8; TS4GlueKey28 *keys; ts4_u32 f10, f14; };
struct TS4GlueSlot84c { TS4GlueTrack18 *tracks; ts4_u8 pad4[0x80]; };
struct TS4GlueSlotVecC {
    TS4GlueSlot84c *first;
    TS4GlueSlot84c *last;
    ts4_u32 size() const { return last - first; }
    TS4GlueSlot84c &operator[](ts4_u32 i) { return first[i]; }
};
struct TS4GlueSlotOwnerC {
    TS4GlueTrack18 *tracks; /* +0x0 */
    ts4_u8 pad4[0x84 - 0x4];
    TS4GlueSlotVecC slots;  /* +0x84 */
};
static inline void ts4_glue_key_pos(TS4GlueVec3f *out, const TS4GlueTrack18 *tracks, int track, int key)
{
    const TS4GlueVec3f *p = &tracks[track].keys[key].pos;
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}
extern "C" int ts4_glue_slot_key_pos_888705A0(TS4GlueSlotOwnerC *o, TS4GlueVec3f *out, ts4_u32 slot, int track, int key)
{
    if (slot == 0) {
        ts4_glue_key_pos(out, o->tracks, track, key);
        return 1;
    }
    {
        ts4_u32 idx = slot - 1;
        if (idx < o->slots.size()) {
            ts4_glue_key_pos(out, o->slots[idx].tracks, track, key);
            return 1;
        }
    }
    return 0;
}

/* ---- 0x88871A50 ---- */
struct TS4GlueSlot84b { ts4_u8 pad0[0x84]; };
struct TS4GlueSlotVecB {
    TS4GlueSlot84b *first;
    TS4GlueSlot84b *last;
    ts4_u32 size() const { return last - first; }
    TS4GlueSlot84b &operator[](ts4_u32 i) { return first[i]; }
};
struct TS4GlueSlotOwnerB {
    ts4_u8 pad0[0x54];
    ts4_u8 started;        /* +0x54 */
    ts4_u8 pad55[0x78 - 0x55];
    ts4_u8 pending;        /* +0x78 */
    ts4_u8 pad79[0x84 - 0x79];
    TS4GlueSlotVecB slots; /* +0x84 */
};
typedef unsigned long ts4_glue_uptr;
extern "C" ts4_glue_uptr ts4_call_seq_fn_881A84E8_88871928(ts4_glue_uptr a0, ts4_glue_uptr a1);
extern "C" int ts4_glue_slot_start_88871A50(TS4GlueSlotOwnerB *o, ts4_u32 idx)
{
    if (o->started)
        return 1;
    o->started = 1;
    if (idx < o->slots.size() && o->pending) {
        ts4_call_seq_fn_881A84E8_88871928((ts4_glue_uptr)&o->slots[idx], (ts4_glue_uptr)o);
        o->pending = 0;
        return 1;
    }
    return 0;
}
