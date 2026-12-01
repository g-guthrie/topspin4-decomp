/* nearmiss: unmeasured; work in progress that does not compile as C89 yet (declarations after statements at line 35). Unreviewed solver draft. */
/* World subsystem, round 8 (solver w4): xdata handle list reset (LTCG, /Oc). */
#include "include/ts4/ts4.h"
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct W4Node W4Node;
typedef struct W4NodeVt {
    void *s0[0x28 / 4];
    int *(*field)(W4Node *self, Ts4RendHandle *ref, u32 offset, u32 size); /* +0x28 */
} W4NodeVt;
struct W4Node { W4NodeVt *vt; };
extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern Ts4RendHandle *ts4_init_range_and_run_service_opt_881644F0(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key, u32 count);
typedef struct W4Mgr {
    char p0[0x20];
    TS4_VECTOR(Ts4RendHandle) handles;   /* +0x20 */
    TS4_VECTOR(Ts4RendHandle) pending;   /* +0x2C */
    int f38;
    int f3c;                             /* +0x3C */
} W4Mgr;
static u8 w4_invalid(Ts4RendHandle *r) { return (u32)r->node == 0 || r->offset == 0xfffff; }
#define W4N(h) ((W4Node *)(unsigned long)(u32)(h)->node)

/* 0x888C9040: when the pending list (+0x2C) is non-empty and not longer than the handle list (+0x20), for each
   of the first n handles look up field 0x64A3FDE0 (creating a 4-byte one through 0x881644F0 when missing) and set
   it to -1; then clear +0x3C. A block-local copy of the list base gives the target's (offset, base) lwzx order. */
void ts4_world_reset_handles_888C9040(W4Mgr *self)
{
    int n = self->pending.end - self->pending.begin;
    if (n > 0 && n <= self->handles.end - self->handles.begin) {
        int i;
        for (i = 0; i < n; i++) {
            Ts4RendHandle h;
            h = self->handles.begin[i];
            Ts4RendHandle r;
            u32 k = 0x64a3fde0;
            ts4_handle_forward_88150770(&r, &h, &k);
            if (w4_invalid(&r)) {
                Ts4RendHandle tmp;
                u32 k2 = 0x64a3fde0;
                r = *ts4_init_range_and_run_service_opt_881644F0(&tmp, &h, &k2, 4);
            }
            *W4N(&r)->vt->field(W4N(&r), &r, r.offset, 4) = -1;
        }
    }
    self->f3c = 0;
}
