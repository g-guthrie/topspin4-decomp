/* nearmiss: 8 off (LTCG; ctx flags(/Ob1):d4e_gen_88608540.c, cx32_game_b.c, pp1_pool_primer.c). Only the two hash constants 0x5A7776A5 (key, stack 0x50) / 0x06B44FE2 (bank, r30, reused as the by-value sound id) are materialised in the other order. Tried key/bank order, initialisers, id struct before/after, inline busy(u32) helper, C and C++ forms; perm_auto -j1 141 candidates (C form; perm_auto cannot find C++ member bodies) no gain. Blocker: tool limit, scheduling of two independent lis/ori pairs not reachable from source so far. */
typedef unsigned int u32;
typedef unsigned char u8;
struct PresSpeaker;
typedef struct PresSoundId { u32 value; } PresSoundId;
extern const char lbl_880DE424[];
extern const char lbl_880DE43C[];
extern void *lbl_88D45B18;
extern float g_ts4_script_constants[];
unsigned char ts4_if_get_u32_off84_886378F0(void *a0, u32 *key);
void ts4_vcall_13_10_11_15_8888A658(struct PresSpeaker *o, PresSoundId id, const char *name, float volume);
typedef struct PresTune { char _pad00[0x22c]; u32 state; char _pad230[0x4a4 - 0x230]; float vol[4]; } PresTune;
typedef struct PresCtx { char _pad00[0x14]; u32 hash; } PresCtx;
typedef struct PresVt {
    char _pad00[0x28];
    void (*say)(struct PresSpeaker *s, const u32 *key, const char *name, int a, int b, int c);
    void (*commit)(struct PresSpeaker *s, const u32 *key);
    char _pad30[0xc];
    void (*fade)(struct PresSpeaker *s, const u32 *key, float t);
} PresVt;
typedef struct PresSpeaker { PresVt *vt; char _pad04[0x24]; PresTune *tune; int ctx; void *flags; } PresSpeaker;

void fn_8888AC68(PresSpeaker *self)
{
    u32 hash = 0x93458B98u;
    float vol;
    u32 key, bank;
    PresSoundId id;
    if (self->ctx != 0)
        hash = ((PresCtx *)(long)self->ctx)->hash;
    vol = g_ts4_script_constants[0];
    if (hash == 0x93458B98u)
        vol = self->tune->vol[0];
    else if (hash == 0xF08A38F7u)
        vol = self->tune->vol[1];
    else if (hash == 0xC1DF4081u)
        vol = self->tune->vol[2];
    else if (hash == 0x3ABA6DC2u)
        vol = self->tune->vol[3];
    key = 0x5A7776A5u;
    bank = 0x06B44FE2u;
    if (ts4_if_get_u32_off84_886378F0(lbl_88D45B18, &bank))
        return;
    id.value = 0x06B44FE2u;
    ts4_vcall_13_10_11_15_8888A658(self, id, lbl_880DE424, vol);
    self->vt->say(self, &key, lbl_880DE43C, 0, 0, 0);
    self->vt->commit(self, &key);
    self->vt->fade(self, &key, g_ts4_script_constants[70]);
}
