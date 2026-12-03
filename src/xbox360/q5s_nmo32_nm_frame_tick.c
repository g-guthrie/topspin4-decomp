/* nmo32: 0x887E91D0 per-frame tick: flag the sub-object's "first frame" byte (+0x254) when
 * the frame counter (+0x54) is still 0, bump the counter, and when not busy (+0x2d4) run
 * fn_887E72E0(self, 0) for the 0x04C901D9 config hash and fn_887E9018 unless the mode (+0x58)
 * is 4 or 5; always finish with the interface's (+0xfc) third virtual.
 * Levers: `0 == x` gives the addi 0 / cntlzw pair (as in q5s_rend_display_flags.c); a volatile
 * counter store plus a volatile busy load keep the target's store-before-load order.
 * LTCG route, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo32Ft_Vt { void *f0; void *f4; void (*tick)(void *self); } Q5sNmo32Ft_Vt;
typedef struct Q5sNmo32Ft_Iface { Q5sNmo32Ft_Vt *vt; } Q5sNmo32Ft_Iface;
typedef struct Q5sNmo32Ft_Sub { char pad[0x254]; u8 first; } Q5sNmo32Ft_Sub;
typedef struct Q5sNmo32Ft_Cfg { char pad[0x1c0]; u32 hash; } Q5sNmo32Ft_Cfg;
typedef struct Q5sNmo32Ft_Self {
    char pad0[0x54];
    u32 frame;                      /* +0x54 */
    int mode;                       /* +0x58 */
    char pad5c[0xa8 - 0x5c];
    Q5sNmo32Ft_Sub *sub;            /* +0xa8 */
    char padac[0xfc - 0xac];
    Q5sNmo32Ft_Iface *iface;        /* +0xfc */
    char pad100[4];
    Q5sNmo32Ft_Cfg *cfg;            /* +0x104 */
    char pad108[0x2d4 - 0x108];
    u32 busy;                       /* +0x2d4 */
} Q5sNmo32Ft_Self;

extern void fn_887E72E0(Q5sNmo32Ft_Self *self, u32 a);
extern void fn_887E9018(Q5sNmo32Ft_Self *self);

#ifndef _MSC_VER
#define __forceinline inline
#endif

static __forceinline u8 q5s_nmo32_ft_mode_ok(Q5sNmo32Ft_Self *s)
{
    if (s->mode != 5)
        return s->mode != 4;
    return 0;
}

static __forceinline u8 q5s_nmo32_ft_first(Q5sNmo32Ft_Self *s)
{
    return 0 == s->frame;
}

void ts4_frame_tick_887E91D0(Q5sNmo32Ft_Self *self)
{
    self->sub->first = q5s_nmo32_ft_first(self);
    (*(volatile u32 *)&self->frame)++;
    if (*(volatile u32 *)&self->busy == 0) {
        if (self->cfg->hash == 0x04C901D9)
            fn_887E72E0(self, 0);
        if (q5s_nmo32_ft_mode_ok(self))
            fn_887E9018(self);
    }
    self->iface->vt->tick(self->iface);
}
