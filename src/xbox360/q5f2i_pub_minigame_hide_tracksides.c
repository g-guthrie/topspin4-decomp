/* Swing_DLL.xex 0x888E31E8: for every trackside entry of the minigame (12-byte records at +0xBC) build the
 * node path "<prefix><entry name><suffix>", look the node up and, when it exists, write 0 to its 0x64A3FDE0
 * value (fetched through the fallback lookup when the direct child is missing). */
#ifndef _MSC_VER
#define __forceinline inline
#include <string.h>
#else
extern unsigned int strlen(const char *);
#endif
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5f2iHt_Svc;
typedef struct Q5f2iHt_Handle { struct Q5f2iHt_Svc *svc; u32 id; u32 serial; } Q5f2iHt_Handle;
typedef struct Q5f2iHt_SvcVt {
    void *s0[10];
    int *(*value)(struct Q5f2iHt_Svc *self, Q5f2iHt_Handle *h, u32 id, u32 size);   /* +0x28 */
} Q5f2iHt_SvcVt;
typedef struct Q5f2iHt_Svc { const Q5f2iHt_SvcVt *vt; } Q5f2iHt_Svc;
typedef struct Q5f2iHt_Entry { const char *name; u32 w4; u32 w8; } Q5f2iHt_Entry;
typedef struct Q5f2iHt_Vec { Q5f2iHt_Entry *first; Q5f2iHt_Entry *last; Q5f2iHt_Entry *end; } Q5f2iHt_Vec;
typedef struct Q5f2iHt_Self { char p0[0xbc]; Q5f2iHt_Vec sides; } Q5f2iHt_Self;

extern const char lbl_880D9FD0[];
extern const char lbl_880DA030[];
extern void ts4_crt_strncat_88564EF0(char *dst, const char *src, u32 room);
extern void ts4_if_set_u32_off0_8862C0E8(Q5f2iHt_Handle *out, const char *path);
extern Q5f2iHt_Handle *ts4_handle_forward_88150770(Q5f2iHt_Handle *out, Q5f2iHt_Handle *src, u32 *key);
extern Q5f2iHt_Handle *ts4_init_range_and_run_service_opt_881644F0(Q5f2iHt_Handle *out, Q5f2iHt_Handle *src, u32 *key, int flag);
void ts4_minigame_hide_unused_tracksides(Q5f2iHt_Self *self);

static __forceinline u8 q5f2i_ht_null(const Q5f2iHt_Handle *h)
{
    return h->svc == 0 || h->id == 0xFFFFF;
}
static __forceinline u32 q5f2i_ht_size(const Q5f2iHt_Vec *v) { return v->last - v->first; }

void ts4_minigame_hide_unused_tracksides(Q5f2iHt_Self *self)
{
    u32 i;
    for (i = 0; i < q5f2i_ht_size(&self->sides); i++) {
        char buf[256];
        Q5f2iHt_Handle h;
        const char *s = lbl_880D9FD0;
        char *d = buf;
        while (d != buf + 255) {
            char c = *s;
            if (!c) break;
            *d = c; d++; s++;
        }
        *d = 0;
        ts4_crt_strncat_88564EF0(buf, self->sides.first[i].name, 255 - strlen(buf));
        ts4_crt_strncat_88564EF0(buf, lbl_880DA030, 255 - strlen(buf));
        ts4_if_set_u32_off0_8862C0E8(&h, buf);
        if (!q5f2i_ht_null(&h)) {
            u32 key = 0x64A3FDE0;
            Q5f2iHt_Handle v;
            ts4_handle_forward_88150770(&v, &h, &key);
            if (q5f2i_ht_null(&v) == 1) {
                u32 key2 = 0x64A3FDE0;
                Q5f2iHt_Handle tmp;
                v = *ts4_init_range_and_run_service_opt_881644F0(&tmp, &h, &key2, 0);
            }
            if (!q5f2i_ht_null(&v))
                *v.svc->vt->value(v.svc, &v, v.id, 4) = 0;
        }
    }
}
