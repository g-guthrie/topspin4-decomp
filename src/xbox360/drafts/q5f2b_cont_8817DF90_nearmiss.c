/* nearmiss: 71 off, size 0x130 vs 0x140 (perm not run; structure open); plain route /Oc. Blocker: loop induction form. The target keeps s+0xc (r31), d+8 (r29), the index (r28) and the pointer difference s-d (r25), and loads only the float at +8 through lfsx r25,r29; a,b,d.. go through r31. Two plain pointers give bases s+0/d+0 and no difference register. `it` iterator plus d[i]/s[i] indexing (it != end) gives the difference register and the s+0xc base, but d+4 with the +4 word through lwzx, and a separate it register (frame 0xa0). Also tried: d[i] only, &s[i] != end, i != n, float[2] inner loop, inline set_at/v2copy helpers. memcpy must be a real call (#pragma function). */
/* Swing_DLL.xex 0x8817DF90: assign for a self-relative array of 0x24-byte elements {rel, count, cap}: overwrite the first dst->count elements field by field, append the rest with memcpy while count < cap, then count = max(count, n). */
typedef unsigned int u32; typedef unsigned char u8;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#else
#include <string.h>
#endif
typedef struct Elem { u32 a; u32 b; float c; float d; u32 e; u32 f; u32 g; u32 h; u8 i; u8 j; } Elem;
typedef struct Arr { int rel; u32 count; int cap; } Arr;
static __inline Elem *arr_begin(Arr *a) { Elem *e = 0; if (a->rel != -1) e = (Elem *)((char *)a + a->rel); return e; }
static __inline void arr_push(Arr *a, const Elem *s)
{
    if ((int)a->count < a->cap) {
        memcpy((Elem *)((char *)a + a->rel) + a->count, s, sizeof(Elem));
        a->count++;
    }
}
void ts4_relarr24_assign_8817DF90(Arr *dst, Arr *src)
{
    int n = src->count;
    Elem *d, *s, *end;
    u32 i;
    if (n <= 0) return;
    if (dst->rel == -1) return;
    if (src->rel == -1) return;
    if ((u32)dst->cap < (u32)n) return;
    s = (Elem *)((char *)src + src->rel);
    d = (Elem *)((char *)dst + dst->rel);
    end = s + n;
    for (i = 0; s != end; s++, d++, i++) {
        if (dst->count <= i) {
            arr_push(dst, s);
        } else {
            d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e; d->f = s->f; d->g = s->g; d->h = s->h;
            d->i = s->i; d->j = s->j;
        }
    }
    dst->count = dst->count < (u32)n ? (u32)n : dst->count;
}
