/* Renderer xdata vector reader: three float children of a by-value 12-byte handle into the x, y, z lanes of
 * a 16-byte aligned vector (w is kept); a missing component reads 0. Plain route, /Oc. */
#include "vx1_vector.h"
#include "include/ts4/render.h"

typedef unsigned int u32;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern float ts4_if_get_u32_off0_8816CCE0(Ts4RendHandle *ref);

static __inline float ts4_rend_handle_float(Ts4RendHandle *r, float missing)
{
    if (r->offset == 0xfffff) return missing;
    return ts4_if_get_u32_off0_8816CCE0(r);
}

/* 0x886F8B98 */
void ts4_rend_xdata_vector_xyz_886F8B98(Vx1Vec *out, Ts4RendHandle handle)
{
    u32 k_x = 0xb7b2364b;
    u32 k_y = 0xc0b506dd;
    u32 k_z = 0x59bc5767;
    Ts4RendHandle tmp;
    vx1_vec_set_x(out, ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_x), 0.0f));
    vx1_vec_set_y(out, ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_y), 0.0f));
    vx1_vec_set_z(out, ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_z), 0.0f));
}
