/*
 * q5s nmo: render channel set bind (Swing_DLL.xex 0x8876FBD0).
 * Resizes the item vector to the definition's count, then fills item i from table[def[i]] (or null for -1)
 * and sets `animated` when a bound item's source is animated.
 * Match note: the item slots are reached through an accessor that copies the vector base into an
 * address-taken local (`at()`), which gives the target's (index, base) operand order on the three
 * stwx/lwzx; plain first[i] gives (base, index) (3 off).
 */
#include "include/ts4/ts4.h"
typedef unsigned char u8;
struct Q5sNmoChan_Source {
    char pad_0000[0x30];
    u8 animated;                        /* +0x30 */
};
struct Q5sNmoChan_Item {
    Q5sNmoChan_Source *source;          /* +0x00 */
};
struct Q5sNmoChan_ItemVec {
    Q5sNmoChan_Item **first;            /* +0x00 */
    Q5sNmoChan_Item **last;             /* +0x04 */
    Q5sNmoChan_Item *&operator[](int i) { return first[i]; }
    Q5sNmoChan_Item *&at(int i)
    {
        Q5sNmoChan_Item **f;
        Q5sNmoChan_Item ***pf = &f;
        *pf = first;
        return f[i];
    }
};
extern "C" void ts4_vec_resize_881609C8(Q5sNmoChan_ItemVec *v, unsigned int n);
struct Q5sNmoChan_SetB {
    void *vt;                           /* +0x00 */
    char pad_0004[4];
    Q5sNmoChan_ItemVec items;           /* +0x08 */
    char pad_0010[4];
    u8 prepared;                        /* +0x14 */
    char pad_0015[7];
    u8 animated;                        /* +0x1C some item's source is animated */
    void Bind(Ts4RelArray *def, Q5sNmoChan_ItemVec *table);
};

void Q5sNmoChan_SetB::Bind(Ts4RelArray *def, Q5sNmoChan_ItemVec *table)
{
    int n, i;
    prepared = 0;
    n = def->count;
    ts4_vec_resize_881609C8(&items, n);
    for (i = 0; i < n; i++) {
        int idx = *TS4_REL_AT(int, def, i);
        if (idx != -1) {
            items.at(i) = (*table)[idx];
            if (items.at(i) && items.at(i)->source->animated)
                animated = 1;
        } else {
            items.at(i) = 0;
        }
    }
}
