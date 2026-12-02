/* nearmiss: 10 off = 2 issues: (1) self and the hoisted divisor 0x14 swap saved registers (target self r28, const r29); (2) zero-fill loop store is stwx r10,r11(offset),r9(base), ours has base first. Stable over index/pointer/inline-at store forms and perm_auto --targeted (98 candidates, best 10). Plain route. */
/* q5s anlz: allocate a slot handle: reuse the first free slot (handle 0) or
 * grow the slot vector, then stamp the slot with (serial << 14) | index. */
typedef unsigned int u32;

typedef struct Q5sAnlzSlot_Slot { u32 handle; char pad[0x10]; } Q5sAnlzSlot_Slot;
typedef struct Q5sAnlzSlot_Vec { Q5sAnlzSlot_Slot *first; Q5sAnlzSlot_Slot *last; Q5sAnlzSlot_Slot *cap; } Q5sAnlzSlot_Vec;
typedef struct Q5sAnlzSlot_Self {
    char pad[0x2c];
    u32 grow;
    Q5sAnlzSlot_Vec slots;
    u32 serial;
} Q5sAnlzSlot_Self;

extern void fn_881B91A0(Q5sAnlzSlot_Vec *vec, u32 count);

static __inline u32 q5s_anlz_slot_size(const Q5sAnlzSlot_Vec *v)
{
    return (u32)(v->last - v->first);
}

u32 ts4_anlz_slot_alloc_887EC968(Q5sAnlzSlot_Self *self)
{
    Q5sAnlzSlot_Vec *v = &self->slots;
    Q5sAnlzSlot_Slot *it;
    u32 index;
    u32 handle;
    Q5sAnlzSlot_Slot *base;
    for (it = self->slots.first; it != self->slots.last; it++) {
        if (it->handle == 0) {
            break;
        }
    }
    index = (u32)(it - self->slots.first);
    if (it == self->slots.last) {
        u32 i;
        u32 n;
        fn_881B91A0(v, q5s_anlz_slot_size(v) + self->grow);
        n = q5s_anlz_slot_size(v);
        for (i = index; i < n; i++) {
            v->first[i].handle = 0;
        }
    }
    base = v->first;
    self->serial = (self->serial + 2) | 1;
    handle = (self->serial << 14) | index;
    base[index].handle = handle;
    return handle;
}
