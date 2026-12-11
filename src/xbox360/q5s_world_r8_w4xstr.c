/* World subsystem, round 8 (solver w4): xdata string field writer (LTCG, /Oc). */
#include "include/ts4/ts4.h"
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern unsigned int strlen(const char *);
#else
#include <string.h>
#endif
typedef struct W4Node W4Node;
typedef struct W4NodeVt {
    void *s0[3];
    u32 (*size)(W4Node *self, Ts4RendHandle *ref, u32 offset);          /* +0x0C */
    void *s10[(0x2c - 0x10) / 4];
    void (*write)(W4Node *self, Ts4RendHandle *ref, u32 offset, const char *data, u32 size); /* +0x2C */
} W4NodeVt;
struct W4Node { W4NodeVt *vt; };
extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern void ts4_handle_fwd_slot6c_8860A988(Ts4RendHandle *h, u32 *key);
extern Ts4RendHandle *ts4_init_range_and_run_service_opt_88165D80(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key, u32 count);

static u8 w4_invalid(Ts4RendHandle *r) { return (u32)r->node == 0 || r->offset == 0xfffff; }
#define W4N(h) ((W4Node *)(unsigned long)(u32)(h)->node)

/* 0x888CB140: write a C string (with terminator) into child `key` of an xdata handle. An existing field large
   enough (slot +0x0C size) is overwritten with its own size; a smaller one is removed (0x8860A988) and a field of
   the string's length is created (0x88165D80) and written (slot +0x2C). */
void ts4_xdata_set_string_888CB140(Ts4RendHandle *self, u32 key, const char *str)
{
    u32 n = strlen(str) + 1;
    Ts4RendHandle h;
    Ts4RendHandle tmp;
    Ts4RendHandle *p;
    ts4_handle_forward_88150770(&h, self, &key);
    if (!w4_invalid(&h)) {
        if (W4N(&h)->vt->size(W4N(&h), &h, h.offset) < n) {
            ts4_handle_fwd_slot6c_8860A988(self, &key);
        } else {
            u32 sz = W4N(&h)->vt->size(W4N(&h), &h, h.offset);
            W4N(&h)->vt->write(W4N(&h), &h, h.offset, str, sz);
            return;
        }
    }
    p = ts4_init_range_and_run_service_opt_88165D80(&tmp, self, &key, n);
    W4N(p)->vt->write(W4N(p), p, p->offset, str, n);
}
