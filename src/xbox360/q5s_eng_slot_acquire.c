/* Engine: under the manager lock (+0x148c, vtable slots 1/2), take the first free 0x14-byte slot
 * in [begin, end) (+0x24/+0x28): clear byte 1, set "used" byte 0, return it. When none is free and
 * the report flag (+0x14d8) is set, build a stack writer (vtable lbl_880F7AF8, base lbl_880F799C on
 * destruction) and hand it by one-word reference to ts4_loop_get_u32_off14b8_8862E7D0.
 * Matching notes: res = 0 after the lock call; end cached before begin; the reference struct is read
 * back through a volatile pointer (target keeps it in memory: addi r10,r1,0x50 / lwz r4,0(r10)). */
typedef unsigned int u32;
typedef unsigned char u8;
extern char lbl_880F7AF8[];
extern char lbl_880F799C[];
typedef struct Ts4Lock Ts4Lock;
typedef struct Ts4LockVt { void (*slot0)(Ts4Lock *); void (*Lock)(Ts4Lock *); void (*Unlock)(Ts4Lock *); } Ts4LockVt;
struct Ts4Lock { const Ts4LockVt *vt; };
typedef struct Ts4SlotEntry { u8 used; u8 flag; u8 pad[0x12]; } Ts4SlotEntry;
typedef struct Ts4SlotMgr {
    u8 pad_00[0x24]; Ts4SlotEntry *begin; Ts4SlotEntry *end;
    u8 pad_2c[0x148c - 0x2c]; Ts4Lock lock;
    u8 pad_1490[0x14d8 - 0x1490]; u8 report;
} Ts4SlotMgr;
typedef struct Ts4Writer { void *vtbl; u32 a; u32 b; u32 c; u8 d; } Ts4Writer;
typedef struct Ts4WriterRef { Ts4Writer *w; } Ts4WriterRef;
void ts4_loop_get_u32_off14b8_8862E7D0(Ts4SlotMgr *m, Ts4WriterRef w);
Ts4SlotEntry *ts4_slot_acquire_8862EA10(Ts4SlotMgr *m)
{
    Ts4SlotEntry *res;
    Ts4SlotEntry *e;
    m->lock.vt->Lock(&m->lock);
    res = 0;
    {
    Ts4SlotEntry *end = m->end;
    for (e = m->begin; end != e; e++) {
        if (!e->used) {
            e->flag = 0;
            e->used = 1;
            res = e;
            goto out;
        }
    }
    }
    if (m->report) {
        Ts4Writer w;
        Ts4WriterRef ref;
        volatile Ts4WriterRef *pr = &ref;
        w.a = 0; w.b = 0; w.c = 0; w.d = 0;
        *(void *volatile *)&w.vtbl = lbl_880F7AF8;
        ref.w = &w;
        ts4_loop_get_u32_off14b8_8862E7D0(m, *(Ts4WriterRef *)pr);
        *(void *volatile *)&w.vtbl = lbl_880F799C;
    }
out:
    m->lock.vt->Unlock(&m->lock);
    return res;
}
