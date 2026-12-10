/* nearmiss: 10 off (perm best 11 on the earlier 11-off base, 346 candidates); plain /Oc:
 * python3 tools/fn_check.py <this> fn_8861A008=0x8861A008 --flags /Oc
 * Blocker: pure scheduling in two blocks, everything else (registers, frame, loops) matches.
 *  (1) before the size vcall the target emits lwz *it / res / vt / fn and only then `stbx r26,r18,r9` (the tmp
 *      terminator); ours puts the stbx right after the first lwz.
 *  (2) after the vcall the target starts with `addi r10,r31,0x3b` (copy end) and alternates with the f44 load chain;
 *      ours starts with the load chain.
 * The output is byte-identical for every statement order of the terminator store (3 positions), of the f44 store
 * (4 positions), the copy loop spelling (while / for / helper), index/pointer terminator, int lengths, C++ front end,
 * LTCG, /Ot, /Oy-, 0-8 pad locals. Solved on the way: the record must be read as (*it)-> everywhere (a named
 * `rec` local flips `add r4,r30,r11`), the cursor form `out = p; p += 0x4c` placed before the strlen pair gives the
 * r26/r27 numbering, lengths in two locals with `ln - lp` written twice give the r18 temp, tmp is 0x40 bytes.
 * Non-intrinsic memcpy (#pragma function) makes the order source-sensitive but changes the frame (94 off). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif

struct Q5f1nRgLock;
typedef struct Q5f1nRgLockVt {
    void *s0;
    void (*enter)(struct Q5f1nRgLock *);
    void (*leave)(struct Q5f1nRgLock *);
} Q5f1nRgLockVt;
typedef struct Q5f1nRgLock { const Q5f1nRgLockVt *vt; } Q5f1nRgLock;

struct Q5f1nRgRes;
typedef struct Q5f1nRgResVt { void *s[5]; u32 (*size)(struct Q5f1nRgRes *); } Q5f1nRgResVt;
typedef struct Q5f1nRgRes { const Q5f1nRgResVt *vt; u32 f4; u32 f8; u32 pad[4]; void *data; } Q5f1nRgRes;

typedef struct Q5f1nRgRec { char name[0x200]; u32 f200; u32 handle; Q5f1nRgRes *res; } Q5f1nRgRec;
typedef struct Q5f1nRgSlot { int group; u32 handle; } Q5f1nRgSlot;
typedef struct Q5f1nRgSelf {
    u8 pad0[0x24];
    Q5f1nRgRec **first;
    Q5f1nRgRec **last;
    u8 pad2c[4];
    Q5f1nRgSlot slots[0x8c];
    u8 pad490[0x2dd0 - 0x490];
    Q5f1nRgLock lock;
} Q5f1nRgSelf;
typedef struct Q5f1nRgOut { char name[0x3c]; u32 f3c; u32 handle; u32 f44; u32 size; char data[1]; } Q5f1nRgOut;

void fn_8861A008(Q5f1nRgSelf *self, int group, char *p, const char *prefix)
{
    char tmp[0x40];
    u32 k;
    Q5f1nRgRec **last;
    self->lock.vt->enter(&self->lock);
    last = self->last;
    for (k = 0; k < 0x8c; k++) {
        if (self->slots[k].group == group) {
            u32 handle = self->slots[k].handle;
            Q5f1nRgRec **it;
            for (it = self->first; it != last; ++it) {
                if (handle == (*it)->handle) {
                    Q5f1nRgOut *out = (Q5f1nRgOut *)p;
                    u32 ln, lp;
                    char *d, *e;
                    const char *s;
                    p += 0x4c;
                    ln = strlen((*it)->name);
                    lp = strlen(prefix);
                    memcpy(tmp, (*it)->name + strlen(prefix), ln - lp);
                    out->f3c = (*it)->f200;
                    out->handle = (*it)->handle;
                    tmp[ln - lp] = 0;
                    out->size = (*it)->res->vt->size((*it)->res);
                    out->f44 = (*it)->res->f8;
                    d = out->name;
                    e = d + 0x3b;
                    s = tmp;
                    while (d != e && *s) *d++ = *s++;
                    *d = 0;
                    memcpy(p, (*it)->res->data, out->size);
                    p += out->size;
                }
            }
        }
    }
    self->lock.vt->leave(&self->lock);
}
