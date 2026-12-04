/* nearmiss: 6 off (frame 0x80 vs 0x70 and the slot of the searched key: 0x50(r1) vs the parameter home slot
 * 0x8C(r1)); everything else matches. Blocker: the target passes the address of the PARAMETER's home slot to
 * find/grow yet stores the value from a register copy made at entry (mr r30,r4). Taking &key directly makes
 * the store reload from the stack (28 off); `int k = key` leaves a dead `mr r11,r4` (25 off; also the older
 * draft me_886F6348_nearmiss_agAP.c); const parameter, one-word struct key and inline helpers do not change it.
 * With cw3_core_helpers.c in the link the value is kept in a register but in volatile ones (r7-r9). */
typedef unsigned int u32;
inline void *operator new(unsigned int, void *p) { return p; }
struct Ts4RendIntVec { int *first; int *last; u32 alloc; int *cap; };
struct Ts4RendIdOwner { char pad_0000[0x3C]; Ts4RendIntVec ids; /* +0x3C */ };
extern "C" int *cw3_find_int_881655A0(int *first, int *last, const int *val);
extern "C" void ts4_vector_grow_append_scalar4_8816DD48(Ts4RendIntVec *v, int *where, const int *val);
/* 0x886F6348: append id to the vector at +0x3C unless it is already there. */
extern "C" void ts4_rend_ids_add_unique_886F6348(Ts4RendIdOwner *s, int key)
{
    int tmp = key;
    int *e = s->ids.last;
    if (cw3_find_int_881655A0(s->ids.first, e, &tmp) == e) {
        Ts4RendIntVec *v = &s->ids;
        if (v->last != v->cap) { new (v->last) int(key); ++v->last; }
        else ts4_vector_grow_append_scalar4_8816DD48(v, v->last, &tmp);
    }
}
