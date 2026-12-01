/* Slot table upkeep for a self-relative array of 0xB0-byte entries: release the slots of idle
 * entries, then hand free slots (-1) to idle entries in order (eng subsystem, Q5S round 3). */
#include "include/ts4/ts4.h"

typedef struct Ts4SlotEntry {
    char pad_00[0xC];
    int slot;                                    /* +0x0C */
    char pad_10[0x8];
    unsigned char busy_a;                        /* +0x18 */
    unsigned char busy_b;                        /* +0x19 */
    char pad_1A[0xB0 - 0x1A];
} Ts4SlotEntry;

typedef struct Ts4SlotOwner {
    char pad_00[0x30];
    int *slots;                                  /* +0x30 */
    int slot_count;                              /* +0x34 */
    Ts4RelArray *entries;                        /* +0x38 */
} Ts4SlotOwner;

/* 0x88614A40 */
void ts4_slot_owner_remap_88614A40(Ts4SlotOwner *self)
{
    Ts4RelArray *t = self->entries;
    unsigned int i;
    int next;
    for (i = 0; i < (unsigned int)t->count; i++) {
        Ts4SlotEntry *e = (Ts4SlotEntry *)((char *)t + (t->offset + i * sizeof(Ts4SlotEntry)));
        if (!e->busy_a && !e->busy_b) {
            int j;
            for (j = 0; j < self->slot_count; j++) {
                if (i == (unsigned int)self->slots[j]) {
                    self->slots[j] = -1;
                    break;
                }
            }
        }
    }
    next = 0;
    for (i = 0; i < (unsigned int)t->count; i++) {
        Ts4SlotEntry *e = (Ts4SlotEntry *)((char *)t + (t->offset + i * sizeof(Ts4SlotEntry)));
        if (!e->busy_a && !e->busy_b) {
            int j;
            for (j = next; j < self->slot_count; j++) {
                if (self->slots[j] == -1) {
                    e->slot = j;
                    next = j + 1;
                    break;
                }
            }
        }
    }
}
