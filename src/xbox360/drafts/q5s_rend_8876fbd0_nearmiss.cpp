/* nearmiss: 3 off (LTCG /Oc, as C++ member ?Bind@Ts4RendChannelSetB@@QAAXPAUTs4RelArray@@PAUTs4RendChannelItemVec@@@Z); blocker: the three
 * stwx/lwzx on items.first[i] take (base, index); the target has (index, base) with the strength-reduced i*4.
 * A base local used twice flips a site but removes the clrrwi reload; pads 0-9 and named single-use locals are inert. */
#include "include/ts4/ts4.h"
typedef unsigned char u8;
struct Ts4RendChannelSource {
    char pad_0000[0x30];
    u8 animated;                        /* +0x30 V 8876FBD0 */
};
struct Ts4RendChannelItemB {
    Ts4RendChannelSource *source;       /* +0x00 V 8876FBD0 */
};
struct Ts4RendChannelItemVec {
    Ts4RendChannelItemB **first;        /* +0x00 V 8876FBD0 88770C70 */
    Ts4RendChannelItemB **last;         /* +0x04 */
    Ts4RendChannelItemB *&operator[](int i) { return first[i]; }
};
extern "C" void ts4_vec_resize_881609C8(Ts4RendChannelItemVec *v, unsigned int n);
struct Ts4RendChannelSetB {
    void *vt;                           /* +0x00 */
    char pad_0004[4];
    Ts4RendChannelItemVec items;        /* +0x08 V 8876FBD0 */
    char pad_0010[4];
    u8 prepared;                        /* +0x14 V 8876FBD0 88770C70 */
    char pad_0015[7];
    u8 animated;                        /* +0x1C V 8876FBD0: some item's source is animated */
    void Bind(Ts4RelArray *def, Ts4RendChannelItemVec *table);
};
void Ts4RendChannelSetB::Bind(Ts4RelArray *def, Ts4RendChannelItemVec *table)
{
    int n, i;
    prepared = 0;
    n = def->count;
    ts4_vec_resize_881609C8(&items, n);
    for (i = 0; i < n; i++) {
        int idx = *TS4_REL_AT(int, def, i);
        if (idx != -1) {
            items[i] = (*table)[idx];
            if (items[i] && items[i]->source->animated)
                animated = 1;
        } else {
            items[i] = 0;
        }
    }
}
