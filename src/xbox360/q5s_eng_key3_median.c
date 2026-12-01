/* Swing_DLL.xex 0x881BA7F0: SGI __median of three objects under the (+0x90, +0x8C, +0x88)
   lexicographic order (ts4_if_get_u32_off90_881BAB28); LTCG inlines the first comparison. */
typedef unsigned char u8;

typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct EngKey3Obj {
    char pad0[0x88];
    u32 k88;
    u32 k8c;
    u32 k90;
} EngKey3Obj;

extern u8 ts4_if_get_u32_off90_881BAB28(const EngKey3Obj *a, const EngKey3Obj *b);

/* the comparator ts4_if_get_u32_off90_881BAB28, as LTCG inlined it at the first call site */
static __forceinline u8 eng_key3_less(const EngKey3Obj *a, const EngKey3Obj *b)
{
    u32 y = b->k90;
    u32 x = a->k90;
    if (x < y)
        return 1;
    if (x == y) {
        y = b->k8c;
        x = a->k8c;
        if (x < y)
            return 1;
        if (x == y)
            return a->k88 < b->k88;
    }
    return 0;
}

const EngKey3Obj *ts4_key3_median_881BA7F0(const EngKey3Obj *a, const EngKey3Obj *b, const EngKey3Obj *c)
{
    if (eng_key3_less(a, b)) {
        if (ts4_if_get_u32_off90_881BAB28(b, c))
            return b;
        else if (ts4_if_get_u32_off90_881BAB28(a, c))
            return c;
        else
            return a;
    } else if (ts4_if_get_u32_off90_881BAB28(a, c))
        return a;
    else if (ts4_if_get_u32_off90_881BAB28(b, c))
        return c;
    else
        return b;
}
