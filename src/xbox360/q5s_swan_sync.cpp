/* q5s_swan (round 2): value sync of the swing animation engine. LTCG route, /Oc. C++ (vector iterator form).
 *
 * 0x886D08F8: when sync is enabled and not muted (ctx->cfg->opts +0x1C set, +0x1D clear), walks the track
 * vector (+0x5C/+0x60). For every track whose clip type is 0x490B9918 and whose target (+0x4C) moved more than
 * pi/180 from the last sent value (+0x70), and whose last send (+0x74) is more than 3 frames old (clock +0x3FC),
 * records the value and frame and queues the track (ts4_apply_886CC318 on +0xA0).
 *
 * Codegen:
 * - `lwzx rD, offset, base` (offset first) inside an indexed vector loop comes from operator[] written as
 *   `*(begin() + i)` with an iterator class whose operator+ returns `Iter(p + off)`. Plain `begin[i]`,
 *   `i[begin]`, byte offsets, unsigned index, pads 1-8 and perm_auto all give (base, offset). The Dinkumware form
 *   `Iter t = *this; return t += off;` also gives (offset, base) but moves the loop counter and the clip-type
 *   constant registers (8 off).
 * - The eps 0.017453292f (script constant [97]) must be a literal; a g_ts4_script_constants read is hoisted above
 *   the size test (14 off).
 */
#include "include/ts4/ts4.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)

struct Q5sSwanClipInfo { char pad_00[0x80]; unsigned int type; };
struct Q5sSwanClipRef { char pad_00[8]; Q5sSwanClipInfo *info; };
struct Q5sSwanTrack {
    char pad_00[4];
    Q5sSwanClipRef *clip;       /* +0x04 */
    char pad_08[0x4c - 8];
    float target;               /* +0x4C */
    char pad_50[0x70 - 0x50];
    float sent;                 /* +0x70 */
    int sent_frame;             /* +0x74 */
};
struct Q5sSwanClock { char pad_00[0x3fc]; int frame; };
struct Q5sSwanOpts { char pad_00[0x1c]; unsigned char enabled; unsigned char muted; };
struct Q5sSwanCfg { char pad_00[0x34]; Q5sSwanOpts *opts; };
struct Q5sSwanCtx { char pad_00[0x10]; Q5sSwanCfg *cfg; Q5sSwanClock *clock; };

struct Q5sSwanTrackIt {
    Q5sSwanTrack **p;
    Q5sSwanTrackIt(Q5sSwanTrack **q) : p(q) {}
    Q5sSwanTrackIt operator+(int off) const { return Q5sSwanTrackIt(p + off); }
    Q5sSwanTrack *&operator*() const { return *p; }
};

struct Q5sSwanTrackVec {
    Q5sSwanTrack **begin_;
    Q5sSwanTrack **end_;
    Q5sSwanTrackIt begin() { return Q5sSwanTrackIt(begin_); }
    int size() const { return (int)(end_ - begin_); }
    Q5sSwanTrack *&operator[](int i) { return *(begin() + i); }
};

struct Q5sSwanSync {
    char pad_00[0x20];
    Q5sSwanCtx *ctx;            /* +0x20 */
    char pad_24[0x5c - 0x24];
    Q5sSwanTrackVec tracks;     /* +0x5C */
    char pad_64[0xa0 - 0x64];
    char queue[4];              /* +0xA0 */
};

extern "C" void ts4_apply_886CC318(void *queue, Q5sSwanTrack *t);

static __inline unsigned char q5s_sync_enabled(Q5sSwanSync *s)
{
    Q5sSwanOpts *o = s->ctx->cfg->opts;
    return o->enabled && !o->muted;
}

/* Swing_DLL.xex 0x886D08F8 */
extern "C" void ts4_swan_sync_send_changed_886D08F8(Q5sSwanSync *s)
{
    int i;

    if (!q5s_sync_enabled(s)) return;

    for (i = 0; i < s->tracks.size(); i++) {
        Q5sSwanTrack *t = s->tracks[i];
        if (t->clip->info->type == 0x490B9918u) {
            float v = t->target;
            if ((float)fabs(t->sent - v) > 0.017453292f && s->ctx->clock->frame - t->sent_frame > 3) {
                t->sent = v;
                t->sent_frame = s->ctx->clock->frame;
                ts4_apply_886CC318(s->queue, t);
            }
        }
    }
}
