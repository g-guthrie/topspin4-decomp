/* Swing_DLL.xex 0x8884F160: copy one player record onto another. Builds the two "/Player[@PlayerCode=..]"
 * handles (0x8884BF60), resolves both to their 0x100-byte records (type hash 0xCD5F7823) and copies: the 0x80
 * head (0x881AA658), the sub-object at +0x80 (0x881AA538), the relative array at +0xc8 (0x881AA5D0), the
 * relative array of 8-byte elements at +0xd4 (inlined: same shape as 0x881AA5D0) and the words at +0xfc, +0xf4. */
typedef unsigned int u32;
#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
#else
#include <string.h>
#endif
typedef struct Q5f2cHdl12 { u32 a, b, c; } Q5f2cHdl12;
typedef struct Q5f2cRel8 { int data_off; u32 count; u32 capacity; } Q5f2cRel8;
typedef struct Q5f2cPlayerRec {
    char rec80[0x80];
    char sub80[0x48];
    char relc8[0xc];
    Q5f2cRel8 reld4;
    char pade0[0x14];
    u32 wf4;
    char padf8[4];
    u32 wfc;
} Q5f2cPlayerRec;
extern Q5f2cHdl12 *ts4_player_xpath_handle_8884BF60(Q5f2cHdl12 *out, void *owner, u32 *code);
extern Q5f2cPlayerRec *ts4_glue_handle_resolve_88923530(u32 pool, Q5f2cHdl12 h, u32 hash);
extern void ts4_rec80_assign_881AA658(void *d, const void *s);
extern void ts4_get_u32_off0_881AA538(void *d, void *s);
extern void ts4_rel_array_assign_881AA5D0(void *dst, void *src);

#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline void q5f2c_rel8_assign(Q5f2cRel8 *dst, Q5f2cRel8 *src)
{
    u32 n = src->count;
    if ((int)n > 0 && dst->data_off != -1 && src->data_off != -1 && dst->capacity >= n) {
        memcpy((char *)dst + dst->data_off, (char *)src + src->data_off, n << 3);
        dst->count = dst->count < n ? n : dst->count;
    }
}

void ts4_player_rec_copy_8884F160(void *owner, u32 *dst_code, u32 *src_code)
{
    Q5f2cHdl12 hd;
    Q5f2cHdl12 hs;
    Q5f2cPlayerRec *d;
    Q5f2cPlayerRec *s;
    ts4_player_xpath_handle_8884BF60(&hd, owner, dst_code);
    ts4_player_xpath_handle_8884BF60(&hs, owner, src_code);
    d = ts4_glue_handle_resolve_88923530(hd.c, hd, 0xCD5F7823u);
    s = ts4_glue_handle_resolve_88923530(hs.c, hs, 0xCD5F7823u);
    ts4_rec80_assign_881AA658(d, s);
    ts4_get_u32_off0_881AA538(d->sub80, s->sub80);
    ts4_rel_array_assign_881AA5D0(d->relc8, s->relc8);
    q5f2c_rel8_assign(&d->reld4, &s->reld4);
    d->wfc = s->wfc;
    d->wf4 = s->wf4;
}
