/*
 * pres: umpire/announcer speaker component (same object layout as Ts4WorldCallSound in q5s_world_linejudge.c:
 * +0x28 tune/match block, +0x30 call flags). Virtual slots: 0x28 say(key, name, 0, 0, 0), 0x2C commit(key),
 * 0x30 preload(key, arg), 0x3C fade(key, t).
 *   0x8888A758 PresSpeaker::preload_all: preloads four fixed cue hashes, then the 4+4 and 8+8 hash tables at
 *              lbl_88C6BDF8/BE08 and lbl_88C6BE18/BE38.
 *   0x8888A8C0 PresSpeaker::announce: when the match state hash is 0xFE32DF8D, says cue 0xFE32DF8D with the name
 *              picked from the +0x309 / +0x30A / +0x308 flags (mode +0x30C selects 1/2/3 variants) and commits it.
 * LTCG (/Oc): fn_check_ltcg.py <abs src> '?announce@PresSpeaker@@QAAXXZ=0x8888A8C0' --flags /Oc --auto-context.
 * Codegen: the mode switch keeps an explicit `case 2: name = <default>;` so the 1/2/3 compare chain survives.
 */
typedef unsigned int u32;
typedef unsigned char u8;
class PresSpeaker;
struct PresSoundId { u32 value; };
extern "C" {
extern const char lbl_880DE424[];
extern const char lbl_880DE43C[];
extern const char lbl_880DE458[];
extern const char lbl_880DE47C[];
extern const char lbl_880DE49C[];
extern const char lbl_880DE4C0[];
extern const char lbl_880DE4E0[];
extern const u32 lbl_88C6BDF8[4];
extern const u32 lbl_88C6BE08[4];
extern const u32 lbl_88C6BE18[8];
extern const u32 lbl_88C6BE38[8];
extern void *lbl_88D45B18;
extern float g_ts4_script_constants[];
unsigned char ts4_if_get_u32_off84_886378F0(void *a0, u32 *key);
void ts4_vcall_13_10_11_15_8888A658(PresSpeaker *o, PresSoundId id, const char *name, float volume);
}
struct PresTune { char _pad00[0x22c]; u32 state; char _pad230[0x4a4 - 0x230]; float vol[4]; };
struct PresFlags { char _pad00[0x308]; u8 f308; u8 f309; u8 f30a; u8 _pad30b; u32 mode; };
struct PresCtx { char _pad00[0x14]; u32 hash; };
class PresSpeaker {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void say(const u32 *key, const char *name, int a, int b, int c);
    virtual void commit(const u32 *key);
    virtual void preload(const u32 *key, void *arg);
    virtual void v34(); virtual void v38();
    virtual void fade(const u32 *key, float t);
    void preload_all(void *arg);
    void announce();
    char _pad04[0x24];
    PresTune *tune;
    int ctx;                 /* PresCtx * (signed null test) */
    PresFlags *flags;
};

void PresSpeaker::preload_all(void *arg)
{
    u32 k0, k1, k2, k3;
    int i;
    k0 = 0x80CB558Bu;
    preload(&k0, arg);
    k1 = 0xFE32DF8Du;
    preload(&k1, arg);
    k2 = 0x7A655119u;
    preload(&k2, arg);
    k3 = 0x413C598Eu;
    preload(&k3, arg);
    for (i = 0; i < 4; i++) {
        preload(&lbl_88C6BDF8[i], arg);
        preload(&lbl_88C6BE08[i], arg);
    }
    for (i = 0; i < 8; i++) {
        preload(&lbl_88C6BE18[i], arg);
        preload(&lbl_88C6BE38[i], arg);
    }
}

void PresSpeaker::announce()
{
    u32 key;
    PresFlags *f;
    const char *name;
    if (tune->state != 0xFE32DF8Du)
        return;
    f = flags;
    key = 0xFE32DF8Du;
    if (f->f309) {
        say(&key, lbl_880DE458, 0, 0, 0);
        commit(&key);
    } else if (f->f30a) {
        say(&key, lbl_880DE47C, 0, 0, 0);
        commit(&key);
    } else if (f->f308) {
        name = lbl_880DE49C;
        switch (f->mode) {
        case 1: name = lbl_880DE4C0; break;
        case 2: name = lbl_880DE49C; break;
        case 3: name = lbl_880DE4E0; break;
        }
        say(&key, name, 0, 0, 0);
        commit(&key);
    }
}
