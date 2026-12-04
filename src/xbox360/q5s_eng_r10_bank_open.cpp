/* eng r10: 0x88637208 opens a named sound through the first provider (12-byte entries at +0x24)
   that accepts it, under the object's lock (+0x84). A mode-0x10 result gets its three vector
   properties read and applied. Returns the handle (0 when nothing opened it) and optionally the
   entry's tag. */
typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
extern "C" unsigned int strlen(const char *s);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif

struct Q5sEngBoLock {
    virtual void v00();
    virtual void enter();
    virtual void leave();
};
struct Q5sEngBoProvider {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual int open(const char *name, int mode, void **out);
};
struct Q5sEngBoEntry { Q5sEngBoProvider *provider; u32 tag; u32 f8; };
struct Q5sEngBoSelf {
    char pad00[0x24];
    Q5sEngBoEntry *first;      /* +0x24 */
    Q5sEngBoEntry *last;       /* +0x28 */
    char pad2c[0x40];
    u8 enabled;                /* +0x6c */
    char pad6d[0x17];
    Q5sEngBoLock lock;         /* +0x84 */
};
struct Q5sEngBoScope {
    Q5sEngBoLock *lock;
    Q5sEngBoScope(Q5sEngBoLock *l) : lock(l) { lock->enter(); }
    ~Q5sEngBoScope() { lock->leave(); }
};

extern "C" {
extern const char lbl_880F3E80[];
extern const char lbl_880F638C[];
extern const char lbl_880F6390[];
int ts4_if_get_fn_883CB130_883CB3A0(void *h, int prop, int *value, int count);
int ts4_if_get_fn_883CB130_883CB350(void *h, const char *name, u32 *value, int count);
int ts4_if_get_fn_883CB130_883CB4F0(void *h, u32 *value, int a, int b);
}

extern "C" void *ts4_bank_open_named_88637208(Q5sEngBoSelf *self, const char *name, u32 *tag)
{
    Q5sEngBoScope scope(&self->lock);
    if (self->enabled && (u32)(int)strlen(name) != 0) {
        u32 n = (u32)(self->last - self->first);
        for (u32 i = 0; i < n; i++) {
            /* read through a volatile-qualified pointer: gives the target's base + offset operand order */
            Q5sEngBoEntry *volatile *pf = &self->first;
            Q5sEngBoEntry *e = &(*pf)[i];
            if (e->provider) {
                void *h = 0;
                if (e->provider->open(name, 1, &h) == 0) {
                    int mode = 8;
                    u32 v[3];
                    ts4_if_get_fn_883CB130_883CB3A0(h, 0xe, &mode, 1);
                    if (mode == 0x10 && ts4_if_get_fn_883CB130_883CB350(h, lbl_880F3E80, &v[0], 1) == 0) {
                        ts4_if_get_fn_883CB130_883CB350(h, lbl_880F638C, &v[1], 1);
                        ts4_if_get_fn_883CB130_883CB350(h, lbl_880F6390, &v[2], 1);
                        ts4_if_get_fn_883CB130_883CB4F0(h, v, 0, 0);
                    }
                    if (tag)
                        *tag = e->tag;
                    return h;
                }
            }
        }
    }
    return 0;
}
