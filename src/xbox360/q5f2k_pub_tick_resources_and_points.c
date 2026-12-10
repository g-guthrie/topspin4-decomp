/* Swing_DLL.xex 0x888E2BE8 (pub): per-tick step. While the enable byte (+0xE4 ->) is set, lazily opens three
 * named resources (+0xF4 from the name at +0xE8, +0xF8 and +0xFC from two fixed names) through the handle's
 * tree (virtual slot 10, mode 4); counts the tick (+0x1C); the first tick only sets the started byte (+0x20);
 * later ticks copy the mode byte (+0xE0 -> to +0x28) and, when the debug drawer (lbl_88D459C4 +0x1C) exists,
 * send the ten tracked points (+0x30) to its slot 6 with a fixed grey ramp. Plain route, /Oc.
 * Codegen notes: the point temporary is a 16-byte vector of which three lanes are copied (a 12-byte struct is
 * placed below the three 16-byte handle temporaries instead of above them); the copy is an inline setter so
 * the drawer load stays after the three float stores. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f2kPtTree Q5f2kPtTree;
typedef struct Q5f2kPtHandle { Q5f2kPtTree *tree; u32 id; u32 extra; u32 pad; } Q5f2kPtHandle;
typedef struct Q5f2kPtTreeVt { void *slot[10]; void *(*open)(Q5f2kPtTree *t, Q5f2kPtHandle *h, u32 id, u32 mode); } Q5f2kPtTreeVt;
struct Q5f2kPtTree { Q5f2kPtTreeVt *vt; };
typedef struct Q5f2kPtV3 { float x, y, z, w; } Q5f2kPtV3;
typedef struct Q5f2kPtDraw Q5f2kPtDraw;
typedef struct Q5f2kPtDrawVt { void *slot[6]; void (*point)(Q5f2kPtDraw *d, Q5f2kPtV3 *p, u32 *color); } Q5f2kPtDrawVt;
struct Q5f2kPtDraw { Q5f2kPtDrawVt *vt; };
typedef struct Q5f2kPtDbg { char p0[0x1c]; Q5f2kPtDraw *draw; } Q5f2kPtDbg;
typedef struct Q5f2kPtSelf {
    char p0[0x1c];
    int ticks;
    u8 started;
    char p21[7];
    u8 mode;
    char p29[7];
    Q5f2kPtV3 *pts[10];
    char p58[0x88];
    u8 *pmode;
    u8 *penabled;
    const char *name;
    char pec[8];
    void *res0, *res1, *res2;
} Q5f2kPtSelf;
extern Q5f2kPtDbg *lbl_88D459C4;
extern const char lbl_880DA478[];
extern const char lbl_880DA4F8[];
extern void ts4_if_set_u32_off0_8862BE08(Q5f2kPtHandle *out, const char *name);
static __forceinline u8 invalid(const Q5f2kPtHandle *h) { if (h->tree == 0 || h->id == 0xFFFFF) return 1; return 0; }
static __forceinline void load(void **out, const char *name)
{
    Q5f2kPtHandle h;
    ts4_if_set_u32_off0_8862BE08(&h, name);
    if (!invalid(&h))
        *out = h.tree->vt->open(h.tree, &h, h.id, 4);
}
static __forceinline void v3set(Q5f2kPtV3 *d, const Q5f2kPtV3 *src) { d->x = src->x; d->y = src->y; d->z = src->z; }
void ts4_pub_tick_resources_and_points_888E2BE8(Q5f2kPtSelf *self);
void ts4_pub_tick_resources_and_points_888E2BE8(Q5f2kPtSelf *self)
{
    if (*self->penabled) {
        if (!self->res0) load(&self->res0, self->name);
        if (!self->res1) load(&self->res1, lbl_880DA478);
        if (!self->res2) load(&self->res2, lbl_880DA4F8);
    }
    self->ticks++;
    if (!self->started) {
        self->started = 1;
    } else {
        Q5f2kPtDbg *g = lbl_88D459C4;
        self->mode = *self->pmode;
        if (g->draw) {
            u32 colors[10];
            int i;
            colors[0] = 0; colors[1] = 0x111111; colors[2] = 0x222222; colors[3] = 0x333333; colors[4] = 0x555555;
            colors[5] = 0x777777; colors[6] = 0x999999; colors[7] = 0xbbbbbb; colors[8] = 0xdddddd; colors[9] = 0xffffff;
            for (i = 0; i < 10; i++) {
                Q5f2kPtV3 p;
                v3set(&p, self->pts[i]);
                g->draw->vt->point(g->draw, &p, &colors[i]);
            }
        }
    }
}
