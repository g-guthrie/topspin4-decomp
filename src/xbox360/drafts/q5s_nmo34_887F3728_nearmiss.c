/* nearmiss: 7 off (nmo34 2026-12-03). 0x887F3728 vtable slot 6 (+0x18) of the lbl_880E4528 family:
 * set a value, post a {kind,val,prev,b6,b7} message (ts4_if_get_u32_off8_881B86D0) to the global
 * lbl_88D45930 sink (ctl hash 0x39A2A9F0) or to self+0x78, then on `send` reset and re-apply through the
 * current sub's query; append v/b to the 10-entry history ring.
 * Blocker: path-1 message fill scheduling only (target: stb send first, then lwz f10/lhz last, sth val,
 * lwz *kind, lwz dst, stb b6, sth prev, addi, sth kind). Everything else matches.
 * Tried: all 120 store orders x lever N per field (720), kp local, fill helper (param/store orders),
 * duplicated last store, block-scoped msg, pointer-to-msg, C++ member form (same 7-10 off), /O1 /Os /O2.
 * Levers that fixed the rest: (long)ctl cmpwi; query(s, self->t40, ...) for lfs f1/fmr f31; block-scoped
 * msg shares slot 0x58 with `out`; duplicating `self->last = v` into both path-2 arms fixed r29/r30.
 * Check: tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo34_887F3728_nearmiss.c
 *        ts4_vs_set_887F3728=0x887F3728 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5sNmo34VsMsg { u16 kind; u16 val; u16 prev; u8 b6; u8 b7; } Q5sNmo34VsMsg;
typedef struct Q5sNmo34VsSub Q5sNmo34VsSub;
typedef struct Q5sNmo34VsSubVt { void *p[4]; void (*query)(Q5sNmo34VsSub *, float, float *, int *); } Q5sNmo34VsSubVt;
struct Q5sNmo34VsSub { Q5sNmo34VsSubVt *vt; u32 p4; float t; char pad[0x28 - 0xc]; float **cur; };
typedef struct Q5sNmo34VsObj Q5sNmo34VsObj;
typedef struct Q5sNmo34VsObjVt { void *p[10]; void (*reset)(Q5sNmo34VsObj *); void (*apply)(Q5sNmo34VsObj *, u32, float); } Q5sNmo34VsObjVt;
typedef struct Q5sNmo34VsCtl { char pad[0x3c]; u32 hash; char pad2[0x5c - 0x40]; u32 ready; } Q5sNmo34VsCtl;
typedef struct Q5sNmo34VsGlob { char pad[0x20]; char *dst; char pad2[0x4c - 0x24]; u32 *kind; } Q5sNmo34VsGlob;
struct Q5sNmo34VsObj {
    Q5sNmo34VsObjVt *vt; u8 b4; u8 b5; u8 b6; u8 b7;
    u32 p8, pc; u32 f10; int cur; int n18; int pos; char pad20[0x34 - 0x20];
    u16 last; u16 pad36; char pad38[0x40 - 0x38]; float t40; char pad44[0x54 - 0x44];
    Q5sNmo34VsCtl *ctl; char pad58[0x78 - 0x58]; char sink[0x90 - 0x78];
    Q5sNmo34VsSub *subs[5]; u32 hist[10]; u8 histb[10];
};
extern Q5sNmo34VsGlob *lbl_88D45930;
extern void ts4_if_get_u32_off8_881B86D0(void *, Q5sNmo34VsMsg *);
extern float g_ts4_event_value;

void ts4_vs_set_887F3728(Q5sNmo34VsObj *self, u32 v, u8 send, u8 b, u8 quiet)
{
    if (!quiet && self->b7 && (long)self->ctl != 0 && self->ctl->ready) {
        Q5sNmo34VsMsg m;
        if (self->ctl->hash == 0x39A2A9F0) {
            Q5sNmo34VsGlob *g = lbl_88D45930;
            if (g) {
                u32 *kp = g->kind;
m.b7 = send;
m.kind = (u16)*kp;
m.val = (u16)v;
m.b6 = (u8)self->f10;
m.prev = self->last;
                ts4_if_get_u32_off8_881B86D0(g->dst + 0x3c, &m);
            }
            self->last = (u16)v;
        } else if (!self->b5) {
            self->b5 = 1;
        } else {
m.b7 = send;
m.val = (u16)v;
m.kind = 1;
m.b6 = (u8)self->f10;
if (!self->b6) {
    m.prev = 0x4000;
    ts4_if_get_u32_off8_881B86D0(self->sink, &m);
    send = 1;
    self->b6 = 1;
    self->last = (u16)v;
} else {
    m.prev = self->last;
    ts4_if_get_u32_off8_881B86D0(self->sink, &m);
    self->b6 = 0;
    self->last = (u16)v;
}

        }
    }
    if (send) {
        Q5sNmo34VsSub *s;
        float t;
        int n;
        float out;
        self->vt->reset(self);
        s = 0;
        self->n18 = 0;
        self->pos = 0;
        if (self->cur >= 0)
            s = self->subs[self->cur];
        t = self->t40;
        n = 0;
        out = g_ts4_event_value;
        if (s) {
            s->vt->query(s, self->t40, &out, &n);
            if (n > 0)
                t = (*s->cur)[3] - s->t;
        }
        self->vt->apply(self, v, t);
    } else {
        if (++self->pos >= 10)
            self->pos = 0;
    }
    self->hist[self->pos] = v;
    self->histb[self->pos] = b;
}
