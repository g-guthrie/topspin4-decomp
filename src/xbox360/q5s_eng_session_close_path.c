/* Swing_DLL.xex 0x8861A278: under the table lock (+0x2DD0, vtable slots 1/2) closes the live session
   slot whose handle is the crc32 of the normalized path, if it has no pending users (+0x20C == 0).
   Returns 1 when a slot was closed. Slots as in me_ts4_find_live_session_8861A370.c. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct EngSessSlot {
    u32 handle;
    u8 open;
    char pad5[0x204 - 5];
    int active;
    int f208;
    int users;
} EngSessSlot;

struct EngSessLock;
typedef struct EngSessLockVt {
    void *s0;
    void (*lock)(struct EngSessLock *self);
    void (*unlock)(struct EngSessLock *self);
} EngSessLockVt;
typedef struct EngSessLock {
    EngSessLockVt *vt;
} EngSessLock;

typedef struct EngSessTable {
    char pad[0x490];
    EngSessSlot slots[20];
    EngSessLock lock;
} EngSessTable;

extern void *ts4_memset(void *dst, int c, u32 n);
extern void ts4_normalize_dir_path_88606978(void *buf, const char *path);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);

static __forceinline u8 eng_sess_live(EngSessSlot *s)
{
    return s->handle != 0 && s->open && s->active != 0;
}

u8 ts4_session_close_path_8861A278(EngSessTable *t, const char *path)
{
    EngSessLock *lk = &t->lock;
    u8 closed;
    char buf[0x200];
    u32 h;
    EngSessSlot *end;
    EngSessSlot *s;
    lk->vt->lock(lk);
    closed = 0;
    ts4_memset(buf, 0, 0x200);
    ts4_normalize_dir_path_88606978(buf, path);
    h = ts4_crc32_cstr_seed_88608590(0, buf);
    end = t->slots + 20;
    for (s = t->slots; end != s; s++) {
        if (eng_sess_live(s) && h == s->handle && s->users == 0) {
            s->open = 0;
            closed = 1;
            s->handle = 0;
            s->active = 0;
            s->users = 0;
            break;
        }
    }
    lk->vt->unlock(lk);
    return closed;
}
