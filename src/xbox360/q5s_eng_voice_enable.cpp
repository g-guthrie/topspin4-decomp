/* Sound channel enable/disable under the sound manager's lock (eng subsystem, Q5S round 3).
 * Enabling starts the channel's voice when the handle reports playable state, disabling stops it and clears the
 * per-slot state words. */
typedef unsigned int u32;
typedef unsigned char u8;

struct EngSndLock {
    virtual void v0();
    virtual void Lock();                 /* +0x4 */
    virtual void Unlock();               /* +0x8 */
};

struct EngSndVoice {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34();
    virtual void GetState(u32 *out);     /* +0x38 */
};

typedef struct EngSndMgr {
    char pad_00[0x6C];
    u8 active;               /* +0x6C */
    char pad_6D[0x84 - 0x6D];
    EngSndLock lock;         /* +0x84 */
} EngSndMgr;

typedef struct EngSndSlot { u32 a, b, state, d; } EngSndSlot;

typedef struct EngSndChan {
    char pad_00[0xC];
    u32 handle;              /* +0x0C */
    EngSndSlot slots[16];    /* +0x10 */
    u8 enabled;              /* +0x110 */
    u8 f111;                 /* +0x111 */
    u8 playing;              /* +0x112 */
} EngSndChan;

extern "C" u32 ts4_if_get_fn_883CB130_883CB590(u32 h, EngSndVoice **out);
extern "C" u32 ts4_if_get_fn_883CB130_883CB540(u32 h, u32 *out);
extern "C" u32 ts4_if_get_fn_883CB130_883CB2C0(u32 h);
extern "C" u32 ts4_if_get_fn_883CB130_883CB300(u32 h, u32 a);

/* 0x88637420 */
extern "C" void ts4_snd_chan_set_enabled_88637420(EngSndMgr *m, EngSndChan *c, u8 on)
{
    EngSndLock *l = &m->lock;
    u32 h;
    l->Lock();
    if (m->active && (h = c->handle) != 0) {
        if (on) {
            EngSndVoice *v = 0;
            ts4_if_get_fn_883CB130_883CB590(h, &v);
            if (v) {
                u32 st = 0;
                ts4_if_get_fn_883CB130_883CB540(h, &st);
                {
                    u32 vst = 0;
                    v->GetState(&vst);
                    if ((st & 1) && !(st & 2) && !(vst & 2)) {
                        ts4_if_get_fn_883CB130_883CB2C0(h);
                        c->playing = 1;
                    } else {
                        c->playing = 0;
                    }
                }
            } else {
                c->playing = 0;
            }
        } else {
            ts4_if_get_fn_883CB130_883CB300(h, 0);
        }
    }
    c->enabled = on;
    if (!on) {
        int i;
        c->handle = 0;
        for (i = 0; i < 16; i++)
            c->slots[i].state = 0;
        c->f111 = 0;
        c->playing = 0;
    }
    l->Unlock();
}
