/* q5s_eng_arr24_resize.c -- resize of an array of 24-byte string records (handle at +4), default handles from the string allocator singleton */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
struct EngSingleton;
typedef struct EngSingletonVt { void *s[4]; char *(*get_block)(struct EngSingleton *); } EngSingletonVt;
typedef struct EngSingleton { const EngSingletonVt *vt; } EngSingleton;
extern EngSingleton *lbl_88D3E418;
extern EngSingleton *ts4_if_get_u32_lbl_88D45B38_8819A938(void);

typedef struct EngStr24 { u32 a; char *h; u32 pad[4]; } EngStr24;
typedef struct EngArr24 { u32 p0; EngStr24 *data; u32 count; u32 cap; } EngArr24;
extern void ts4_str_release_each_881ED7D8(EngStr24 *p, u32 n);
extern void ts4_arr24_reserve_881EF510(EngArr24 *a, u32 n);

static __forceinline void eng_str24_construct(EngStr24 *p, u32 n)
{
    while (n != 0) {
        EngStr24 *cur = p;
        n--;
        p++;
        if (cur) {
            EngSingleton *s = lbl_88D3E418;
            if (s == 0) s = ts4_if_get_u32_lbl_88D45B38_8819A938();
            cur->h = s->vt->get_block(s) + 0x10;
        }
    }
}

/* 0x881EE410 */
void ts4_arr24_resize_881EE410(EngArr24 *a, u32 n)
{
    if (n == 0) {
        ts4_str_release_each_881ED7D8(a->data, a->count);
        a->count = 0;
        return;
    }
    if (n <= a->cap) {
        if (a->count < n) {
            eng_str24_construct(a->data + a->count, n - a->count);
        } else if (a->count > n) {
            ts4_str_release_each_881ED7D8(a->data + n, a->count - n);
        }
    } else {
        ts4_arr24_reserve_881EF510(a, n);
        eng_str24_construct(a->data + a->count, n - a->count);
    }
    a->count = n;
}
