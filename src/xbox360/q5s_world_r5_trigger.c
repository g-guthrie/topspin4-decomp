/* World subsystem, round 5: rule-table trigger update (LTCG, /Oc). */
#include "include/ts4/ts4.h"
typedef unsigned int u32; typedef unsigned char u8;
struct Q5R5Trig;
typedef struct Q5R5TrigVt { void *s[31]; u8 (*ready)(struct Q5R5Trig *); } Q5R5TrigVt;
typedef struct Q5R5Pair { u32 key, val; } Q5R5Pair;
typedef struct Q5R5Rule { u32 a, b; Q5R5Pair *begin, *end; u32 p10; } Q5R5Rule;
typedef struct Q5R5TrigState { char p0[0x1c0]; u32 key; char p1c4[0x4e0]; u8 ready; } Q5R5TrigState;
typedef struct Q5R5TrigCtx { char p0[0x2c]; u32 a; char p30[0x34]; u32 b; } Q5R5TrigCtx;
typedef struct Q5R5Trig {
    Q5R5TrigVt *vt; char p4[0x1c]; Q5R5TrigState *st; Q5R5TrigCtx *ctx; char p28[0x28];
    u8 *busy; char p54[4]; Q5R5Rule *rb, *re; char p60[0x18]; u8 fired; char p79[3]; u32 val; u32 mode;
} Q5R5Trig;
void ts4_world_trigger_update(Q5R5Trig *t)
{
    u8 r = t->vt->ready(t);
    t->st->ready = r;
    if (r && !*t->busy && !t->fired) {
        Q5R5Rule *e;
        u32 a = t->ctx->a, b = t->ctx->b;
        Q5R5Rule *re = t->re;
        for (e = t->rb; re != e; e++) {
            if ((a == e->a || e->a == 0) && (b == e->b || e->b == 0)) {
                Q5R5Pair *p, *pe = e->end;
                for (p = e->begin; pe != p; p++) {
                    if (p->key == t->st->key) {
                        t->fired = 1;
                        t->val = p->val;
                        t->mode = 5;
                        return;
                    }
                }
            }
        }
    }
}
