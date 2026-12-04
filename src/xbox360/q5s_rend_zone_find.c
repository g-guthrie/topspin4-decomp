/* Renderer: find the frustum zone that contains a point. LTCG route, /Oc; the frustum test stays a call
 * (context flags(/Ob1):q5s_rend_frustum.c). */
#include "vx1_vector.h"

typedef unsigned char u8;

typedef struct Ts4RendFrustum {
    __vector4 plane[6];     /* +0x00 V 886F13A0 */
} Ts4RendFrustum;
extern u8 ts4_rend_frustum_contains_point_886F13A0(const Ts4RendFrustum *f, const __vector4 *point);

/* 0x80-byte zone: a frustum at +0x20. */
typedef struct Ts4RendZone {
    char pad_0000[0x20];
    Ts4RendFrustum frustum; /* +0x20 V 886F1488 */
} Ts4RendZone;
typedef struct Ts4RendZoneSet {
    char pad_0000[0x20];
    Ts4RendZone *begin;     /* +0x20 V 886F1488 */
    Ts4RendZone *end;       /* +0x24 V 886F1488 */
    char pad_0028[0xC];
    u8 enabled;             /* +0x34 V 886F1488: zones are searched only when 1 */
} Ts4RendZoneSet;

/* 0x886F1488: index of the zone whose frustum contains the point, trying `hint` first; -1 when none. */
int ts4_rend_zone_find_point_886F1488(Ts4RendZoneSet *set, const __vector4 *point, int hint)
{
    if (set->enabled == 1) {
        Ts4RendZone *z;
        int i;
        if (hint != -1 && ts4_rend_frustum_contains_point_886F13A0(&set->begin[hint].frustum, point)) return hint;
        i = 0;
        for (z = set->begin; z < set->end; ++z, ++i) {
            if (ts4_rend_frustum_contains_point_886F13A0(&z->frustum, point)) return i;
        }
    }
    return -1;
}
