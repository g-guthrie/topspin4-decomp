/* Renderer xdata use counts on by-value 12-byte handles. LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern u8 *ts4_if_get_u32_off0_881B3C88(Ts4RendHandle *ref);            /* pointer to the referenced bytes */
extern int ts4_gp0_xdata_get_int32_88163D18(Ts4RendHandle *ref);
extern void ts4_get_u32_off0_8822AFE8(Ts4RendHandle *ref, int *value);  /* int32 write */

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return (u32)r->node == 0 || r->offset == 0xfffff;
}

/* 0x88701D68: 0 when the handle has no child 0x38B8CA10. When that child's first byte is set, the int child
 * 0xBF1EA684 must be positive and is decremented (else 0). Returns 1 otherwise. */
int ts4_rend_xdata_take_count_88701D68(Ts4RendHandle handle)
{
    u32 k_flag = 0x38b8ca10;
    u32 k_count;
    int next;
    Ts4RendHandle count;
    Ts4RendHandle flag;
    int result = 0;
    ts4_handle_forward_88150770(&flag, &handle, &k_flag);
    if (!ts4_rend_handle_invalid(&flag)) {
        if (*ts4_if_get_u32_off0_881B3C88(&flag)) {
            k_count = 0xbf1ea684;
            ts4_handle_forward_88150770(&count, &handle, &k_count);
            if (!ts4_rend_handle_invalid(&count)) {
                int n = ts4_gp0_xdata_get_int32_88163D18(&count);
                if (n > 0) {
                    next = n - 1;
                    ts4_get_u32_off0_8822AFE8(&count, &next);
                    result = 1;
                }
            }
        } else {
            result = 1;
        }
    }
    return result;
}
