/*
 * q5s nmo: entry table set field (Swing_DLL.xex 0x8859B308, /Oc /Os).
 * For each of count (+0) 0x60-byte entries (array at +8): when bits 12-19 of the first word differ from
 * value, marks the entry dirty (+0x30 = 1) and stores value into those bits.
 * Matching form: an explicit byte-offset counter started inside the `i < count` guard, plus the entries
 * pointer copied through an address-taken local, gives the target's base-first `add`/`lwzx`; a plain
 * index (or a counter initialised before the loop) gives offset-first or moves the `li` ahead of the guard.
 */
typedef struct Q5sNmoEnt_Entry {
    unsigned int bits;
    char pad4[0x2c];
    int dirty;
    char pad34[0x60 - 0x34];
} Q5sNmoEnt_Entry;

typedef struct Q5sNmoEnt_Table {
    unsigned int count;
    int unk4;
    Q5sNmoEnt_Entry *entries;
} Q5sNmoEnt_Table;

void ts4_entry_table_set_field_8859B308(Q5sNmoEnt_Table *t, unsigned int value)
{
    unsigned int i, o;
    i = 0;
    if (i < t->count) {
        o = 0;
        do {
            Q5sNmoEnt_Entry *b;
            Q5sNmoEnt_Entry **pb = &b;
            Q5sNmoEnt_Entry *e;
            unsigned int w;
            *pb = t->entries;
            e = (Q5sNmoEnt_Entry *)((char *)b + o);
            w = e->bits;
            if (((w >> 12) & 0xff) != value) {
                e->dirty = 1;
                e->bits = (w & ~0xff000u) | ((value & 0xff) << 12);
            }
            i++;
            o += 0x60;
        } while (i < t->count);
    }
}
