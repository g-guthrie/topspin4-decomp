/* nearmiss: 44 off (LTCG, same size 0x17C); concrete blocker: every arm in the target reads p->state (+0x74, used for the busy clear) BEFORE the stfs to q->state+0xCF8, so the original had the busy pointer read ahead of the wait store; all C forms tried (helper with/without locals, float temp, store in helper, early return, top-level state local which over-hoists, perm_auto 101 targeted candidates) put it after the store or at the top. Needs the shared Ts4PlayerState fields 0x470..0x473, 0x6F0, 0xCF8 when solved. */
#include "include/ts4/ts4.h"
typedef struct Frames { char p[0x1c]; int f[4]; } Frames;
typedef struct St { char p[0x470]; unsigned char sel[4]; char q[0x6f0-0x474]; unsigned char busy; char r[0xcf8-0x6f1]; float wait; } St;
typedef struct Pl { char p[0x10]; unsigned char is_human; char q[0x4c-0x11]; Ts4Team *team; Frames *fr; char r[0x74-0x54]; St *st; } Pl;
typedef struct Req { char p[0x1c]; Pl *pl; } Req;
extern const float g_ts4_event_value;
static __inline Pl *pl(Req *r) { return r->pl; }

static __inline void set_wait(Req *self, int t) { self->pl->st->wait = (float)(t - self->pl->team->state->launch_frame); }

void fn_8866B8C0(Req *self)
{
    Pl *p = self->pl;
    if (p->is_human) {
        St *st = pl(self)->st;
        Frames *fr = pl(self)->fr;
        if (st->sel[0]) set_wait(self, fr->f[0]);
        else if (st->sel[1]) set_wait(self, fr->f[1]);
        else if (st->sel[2]) set_wait(self, fr->f[2]);
        else if (st->sel[3]) set_wait(self, fr->f[3]);
    } else {
        p->st->wait = g_ts4_event_value;
    }
    p->st->busy = 0;
}
