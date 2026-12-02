/* nearmiss: 16 off; display (lbl_88D45A4C) load is scheduled before the guard clrlwi in the target and after it here, plus r-numbering; perm_auto --targeted 360 s gave no gain. Plain /Oc route. */
/* pub: 0x88905600 */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sPubTexNet {
    u8 pad00[9];
    u8 online;                 /* +0x09 */
    u8 flag_0a;                /* +0x0A */
    u8 pad0b[0x2ae4 - 0xb];
    void (*notify)(void);      /* +0x2AE4 */
} Q5sPubTexNet;
typedef struct Q5sPubTexEngine {
    u8 pad000[0x2cc];
    int net;                   /* +0x2CC */
} Q5sPubTexEngine;
typedef struct Q5sPubTexLock Q5sPubTexLock;
typedef struct Q5sPubTexLockVt {
    void *slot0;
    void (*enter)(Q5sPubTexLock *l);
    void (*leave)(Q5sPubTexLock *l);
} Q5sPubTexLockVt;
struct Q5sPubTexLock { Q5sPubTexLockVt *vt; };
typedef struct Q5sPubTexModule {
    u8 p000[0x114];
    void *device;              /* +0x114 */
    u8 p118[0x154 - 0x118];
    Q5sPubTexLock lock;        /* +0x154 */
} Q5sPubTexModule;
typedef struct Q5sPubTexPlayer { u8 pad[0x8c8]; u8 flag; } Q5sPubTexPlayer;
class Q5sPubTexSource {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48();
    virtual Q5sPubTexPlayer *player(int i);
};
typedef struct Q5sPubTexOwner { u8 pad[0x68]; Q5sPubTexSource *source; } Q5sPubTexOwner;

extern "C" {
extern Q5sPubTexEngine *lbl_88D45B1C;
extern Q5sPubTexModule *lbl_88D45A4C;
extern Ts4RendDisplay *lbl_88D45AD4;
void fn_88296650(void *device, void *texture);
}

static u8 q5s_pub_tex_online(const Q5sPubTexEngine *e)
{
    int n = e->net;
    if (n != 0)
        return ((Q5sPubTexNet *)(long)n)->online;
    return 0;
}

static int q5s_pub_tex_lookup(Ts4RendNameMap *map, u32 key)
{
    Ts4RendNameEntry *it = map->begin;
    for (; it != map->end; ++it) {
        if (it->key == key) break;
    }
    if (it != map->end) return it->value;
    return -1;
}

extern "C" void ts4_pub_tex_refresh_88905600(Q5sPubTexOwner *self)
{
    Q5sPubTexEngine *e = lbl_88D45B1C;
    if (q5s_pub_tex_online(e)) {
        Q5sPubTexLock *lock = &lbl_88D45A4C->lock;
        lock->vt->enter(lock);
        {
            Ts4RendDisplay *d = lbl_88D45AD4;
            static int idx = q5s_pub_tex_lookup(&d->textures->names, 0x7e6e6b46);
            fn_88296650(lbl_88D45A4C->device, d->textures->entries[idx].texture);
        }
        lock->vt->leave(lock);
        {
            Q5sPubTexSource *s = self->source;
            Q5sPubTexNet *n = (Q5sPubTexNet *)(long)e->net;
            if (s)
                n->flag_0a = s->player(0)->flag;
            n->notify();
        }
    }
}
