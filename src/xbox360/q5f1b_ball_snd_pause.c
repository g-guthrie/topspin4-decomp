/* Ball sound item: pause or resume (Swing_DLL.xex 0x88879EC8, 0x150 bytes).
 * Resuming (flag 0) with an active owner state (+0x150 -> +0x10) and a sound: priority 8, re-queue in the
 * manager, volume index of 100000.0f (the float bits searched in the 256-entry table), playing, a 0x3c
 * countdown, sequence 6 and mode 9. Pausing: sequence 1, the saved mode (+0x154) and, for the 0xd400e765
 * sound, priority 3, a re-queue and a cleared +0x40. The flag is kept at +0x69, forced on for the two
 * always-paused sounds (0x18c45490, 0xf61f38cf) unless +0x68 is set. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5f1bSnd { char pad0[8]; void *mgr; char pad0c[0x1e]; u16 mode; u32 prio; char pad30[0x15c]; u8 volume; } Q5f1bSnd;
typedef struct Q5f1bSndState { char pad0[0x10]; int active; } Q5f1bSndState;
typedef struct Q5f1bSndItem {
    char pad0[0x10];
    Q5f1bSnd *snd;
    char pad14[0x2c];
    u32 f40;
    char pad44[0x14];
    u32 hash;
    char pad5c[4];
    u32 countdown;
    u8 playing;
    char pad65[3];
    u8 f68;
    u8 paused;
    char pad6a[0xe6];
    Q5f1bSndState *state;
    u32 saved_mode;
} Q5f1bSndItem;
extern void ts4_if_call_seq_u32_off8_88473208(void *p, int a, int b, int c);
extern void fn_8846F580(void *a, void *b, int c, int d);
extern void ts4_lut256_index_881A7660(u8 *out, const int *value);

void ts4_ball_snd_item_set_paused_88879EC8(Q5f1bSndItem *o, u8 paused)
{
    u8 keep;
    if (!paused) {
        if (o->state->active != 0 && o->snd != 0) {
            float volume;
            o->snd->prio = 8;
            fn_8846F580(o->snd->mgr, o->snd, 0, 1);
            volume = 100000.0f;
            ts4_lut256_index_881A7660(&o->snd->volume, (const int *)&volume);
            o->playing = 1;
            o->countdown = 0x3c;
            ts4_if_call_seq_u32_off8_88473208(o->snd, 6, 1, 0);
            o->snd->mode = 9;
        }
    } else {
        ts4_if_call_seq_u32_off8_88473208(o->snd, 1, 1, 0);
        o->snd->mode = (u16)o->saved_mode;
        if (o->hash == 0xd400e765) {
            o->snd->prio = 3;
            fn_8846F580(o->snd->mgr, o->snd, 0, 1);
            o->f40 = 0;
        }
    }
    keep = o->f68;
    o->paused = paused;
    if (!keep) {
        if (o->hash == 0x18c45490 || o->hash == 0xf61f38cf)
            o->paused = 1;
    }
}
