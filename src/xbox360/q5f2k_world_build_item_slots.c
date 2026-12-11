/* Swing_DLL.xex 0x888D2148 (world): append one 0x1C-byte slot per item of the owner's data block (self-relative
 * array of 0x24-byte items at data+0x80, count at +0x84) to the slot vector at +0xC: flags {1, 1}, position =
 * the item's integer (x, y) as floats, three zero floats; a slot whose item has kind 1 is switched off.
 * LTCG route, /Oc, context = the grow path with its /INCLUDE, NO pool primer (the zero is addressed directly).
 * Codegen notes: the slot's constant stores are hoisted into the loop pre-header only when the callee body is
 * in the link with /INCLUDE; the x read goes through a nested inline getter (get_x -> item_at) while y and kind
 * call item_at directly: this alone orders the x address as `add idx, off` (direct call gives `add off, idx`,
 * and no accessor spelling, local count or statement order changes that); the count is signed (first test
 * cmpwi) and compared unsigned in the loop. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2kBisSlot { u8 on, b1, b2, b3, b4, b5, b6, b7; float x, y; float f10, f14, f18; } Q5f2kBisSlot;
typedef struct Q5f2kBisSlotVec { Q5f2kBisSlot *begin; Q5f2kBisSlot *end; Q5f2kBisSlot *cap; } Q5f2kBisSlotVec;
typedef struct Q5f2kBisItem { int x, y; char p8[0x18]; u8 kind; char p21[3]; } Q5f2kBisItem;
typedef struct Q5f2kBisData { char p0[0x80]; int items; int count; } Q5f2kBisData;
typedef struct Q5f2kBisOwner { char p0[0x24]; Q5f2kBisData *data; } Q5f2kBisOwner;
typedef struct Q5f2kBisSelf { void *vt; Q5f2kBisOwner *owner; char p8[4]; Q5f2kBisSlotVec slots; } Q5f2kBisSelf;
extern void ts4_vector_grow_append_8817F368(Q5f2kBisSlotVec *v, Q5f2kBisSlot *where, const Q5f2kBisSlot *val);
static __inline Q5f2kBisItem *item_at(Q5f2kBisData *d, u32 i) { int *rel = &d->items; return (Q5f2kBisItem *)((char *)rel + *rel) + i; }
static __inline u32 vsize(const Q5f2kBisSlotVec *v) { return v->end - v->begin; }
static __inline Q5f2kBisSlot *vat(Q5f2kBisSlotVec *v, u32 i) { return &v->begin[i]; }
static __inline void push_back(Q5f2kBisSlotVec *v, const Q5f2kBisSlot *value)
{
    if (v->end != v->cap) {
        if (v->end) *v->end = *value;
        v->end = v->end + 1;
    } else {
        ts4_vector_grow_append_8817F368(v, v->end, value);
    }
}
static __inline int get_x(Q5f2kBisData *d, u32 i) { return item_at(d, i)->x; }
void ts4_world_build_item_slots_888D2148(Q5f2kBisSelf *self);
void ts4_world_build_item_slots_888D2148(Q5f2kBisSelf *self)
{
    if (self->owner->data->count) {
        u32 i;
        for (i = 0; i < (u32)self->owner->data->count; ++i) {
            Q5f2kBisSlot s;
            s.on = 1; s.b1 = 1; s.b2 = 0; s.b3 = 0; s.b4 = 0; s.b5 = 0; s.b6 = 0; s.b7 = 0;
            s.f10 = 0.0f; s.f14 = 0.0f; s.f18 = 0.0f;
            s.x = (float)get_x(self->owner->data, i);
            s.y = (float)item_at(self->owner->data, i)->y;
            push_back(&self->slots, &s);
            if (item_at(self->owner->data, i)->kind == 1) {
                if (vsize(&self->slots) > i)
                    vat(&self->slots, i)->on = 0;
            }
        }
    }
}
