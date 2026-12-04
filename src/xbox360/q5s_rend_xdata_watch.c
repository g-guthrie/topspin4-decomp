/* Renderer: object with vtable lbl_880EFE08, slot 2 (per-frame step). After the base step it checks,
 * under the engine's data lock, whether the child 0x9427E9AC of its data handle has gone away; when it
 * has, it reloads from its source id. LTCG route, /Oc. */
#include "include/ts4/render.h"

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

typedef unsigned int u32;
typedef unsigned char u8;

/* Lock object embedded in the engine singleton at +0x250. */
typedef struct Ts4RendDataLock Ts4RendDataLock;
typedef struct Ts4RendDataLockVt {
    void *slot_00;
    void (*enter)(Ts4RendDataLock *self);       /* slot 1 (+0x04) */
    void (*leave)(Ts4RendDataLock *self);       /* slot 2 (+0x08) */
} Ts4RendDataLockVt;
struct Ts4RendDataLock {
    Ts4RendDataLockVt *vt;      /* +0x00 V 88776EF8 */
};

typedef struct Ts4RendEngineLockView {
    char pad_0000[0x250];
    Ts4RendDataLock data_lock;  /* +0x250 V 88776EF8 */
} Ts4RendEngineLockView;

typedef struct Ts4RendXdataWatcher {
    char pad_0000[0x50];
    Ts4RendHandle data;         /* +0x50 V 88776EF8 */
    char pad_005C[0x10];
    u32 source_id;              /* +0x6C V 88776EF8 */
    u8 state;                   /* +0x70 V 88776EF8: 1 = loaded and watching */
} Ts4RendXdataWatcher;

extern Ts4RendEngineLockView *lbl_88D45B1C;
extern void fn_88775AC8(Ts4RendXdataWatcher *self);             /* base step */
extern void fn_88775720(Ts4RendXdataWatcher *self, u32 id);    /* reload */
extern Ts4RendHandle *ts4_handle_forward_88610A48(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);

TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *h)
{
    return (u32)h->node == 0 || h->offset == TS4_REND_HANDLE_NO_OFFSET;
}

/* 0x88776EF8 */
void ts4_rend_xdata_watcher_step_88776EF8(Ts4RendXdataWatcher *w)
{
    fn_88775AC8(w);
    if (w->state == 1) {
        Ts4RendDataLock *lock = &lbl_88D45B1C->data_lock;
        Ts4RendHandle data, child;
        u32 key;
        lock->vt->enter(lock);
        key = 0x9427E9AC;
        data = w->data;
        ts4_handle_forward_88610A48(&child, &data, &key);
        if (ts4_rend_handle_invalid(&child) == 1) {
            w->state = 1;
            fn_88775720(w, w->source_id);
        }
        lock->vt->leave(lock);
    }
}
