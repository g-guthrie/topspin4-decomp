/* Renderer script glue: map an id to the value of one of four 0x20-byte slots of a service object.
 * LTCG route, /Oc. */
#include "include/ts4/ts4.h"

typedef unsigned int u32;

typedef struct Ts4RendSlot20 {
    char pad_0000[0xC];
    int value;              /* +0x0C V 8877C0F0 */
    char pad_0010[0xC];
    int id;                 /* +0x1C V 8877C0F0 */
} Ts4RendSlot20;
typedef struct Ts4RendSlotOwner {
    char pad_0000[0x214];
    Ts4RelArray slots;      /* +0x214 V 8877C0F0: self-relative array of four Ts4RendSlot20 */
} Ts4RendSlotOwner;
typedef struct Ts4RendSlotService Ts4RendSlotService;
typedef struct Ts4RendSlotServiceVtbl {
    void *slots_00[0x48 / 4];
    Ts4RendSlotOwner *(*owner)(Ts4RendSlotService *self, int index);    /* +0x48 V 8877C0F0 */
} Ts4RendSlotServiceVtbl;
struct Ts4RendSlotService {
    Ts4RendSlotServiceVtbl *vt;
};
extern Ts4RendSlotService *ts4_find_service(u32 id);

static __inline char *ts4_rend_rel_base(Ts4RelArray *a)
{
    return (char *)a + a->offset;
}

/* 0x8877C0F0: owner 0 of service 0x8C5A4922: value of the slot whose id matches, -1 when none of the four does. */
int ts4_rend_slot_value_for_id_8877C0F0(int id)
{
    Ts4RendSlotService *svc = ts4_find_service(0x8C5A4922);
    Ts4RendSlotOwner *o = svc->vt->owner(svc, 0);
    int i;
    for (i = 0; i < 4; i++) {
        Ts4RendSlot20 *e = (Ts4RendSlot20 *)ts4_rend_rel_base(&o->slots) + i;
        if (e->id == id) return ((Ts4RendSlot20 *)ts4_rend_rel_base(&o->slots))[i].value;
    }
    return -1;
}
