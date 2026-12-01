/* Renderer item list: all-items flag query. LTCG route, /Oc. C++: the vector view's by-value
 * begin()/end()/size() members give the target's load-to-temp, then mr form. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern "C" u8 ts4_gp0_xdata_get_bool_88163C60(Ts4RendHandle *ref);

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return r->node == 0 || r->offset == 0xfffff;
}

/* Element of the pointer vector walked by 0x886FBFD0: its data handle at +0x14. */
struct Ts4RendXdataItem {
    char pad_0000[0x14];
    Ts4RendHandle data;     /* +0x14 V 886FBFD0 */
};

struct Ts4RendXdataItemVec {
    Ts4RendXdataItem **first;
    Ts4RendXdataItem **last;
    Ts4RendXdataItem **begin() { return first; }
    Ts4RendXdataItem **end() { return last; }
    u32 size() const { return (u32)(last - first); }
};

/* Object of 0x886FBFD0: a vector of item pointers at +0x84. */
struct Ts4RendXdataItemList {
    char pad_0000[0x84];
    Ts4RendXdataItemVec items;      /* +0x84 V 886FBFD0 */
};

/* 1 for an item with no data, else its bool child 0xB01F4F95. */
TS4_REND_FI u8 ts4_rend_item_flag(Ts4RendHandle *data)
{
    u32 k_flag;
    Ts4RendHandle tmp;
    if (!ts4_rend_handle_invalid(data)) {
        k_flag = 0xb01f4f95;
        return ts4_gp0_xdata_get_bool_88163C60(ts4_handle_forward_88150770(&tmp, data, &k_flag));
    }
    return 1;
}

/* 0x886FBFD0: 1 when the list is not empty and every item is flagged. */
extern "C" u8 ts4_rend_item_list_all_flagged_886FBFD0(Ts4RendXdataItemList *self)
{
    u8 all = 0 < self->items.size();
    Ts4RendXdataItem **it = self->items.begin();
    Ts4RendXdataItem **end = self->items.end();
    for (; it != end; ++it) {
        all = (ts4_rend_item_flag(&(*it)->data) && all) ? 1 : 0;
    }
    return all;
}
