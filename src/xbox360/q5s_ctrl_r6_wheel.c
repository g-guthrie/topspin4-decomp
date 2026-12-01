/*
 * q5s_ctrl_r6_wheel.c: controller wheel sampling (subsystem ctrl, round 6).
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/q5s_ctrl_r6_wheel.c <name>=0xADDR --flags /Oc --context src/xbox360/pp1_pool_primer.c
 */
#include "include/ts4/ts4.h"

/* Wheel table: rows of per-entry float thresholds (one 12-byte rel array per angular row). */
typedef struct CtrlWheel { char _pad00[0x48]; Ts4RelArray rows; } CtrlWheel;
typedef struct CtrlWheelOwner { char _pad00[8]; CtrlWheel *wheel; } CtrlWheelOwner;
typedef struct CtrlWheelPick { unsigned lo; unsigned hi; unsigned row; unsigned next; float frac; float t; } CtrlWheelPick;
extern const float g_ts4_event_value;
extern const float lbl_880C8F18;
extern const float g_ts4_script_constants[];

static __inline Ts4RelArray12 *row_at(Ts4RelArray *r, unsigned i)
{
    return (Ts4RelArray12 *)((char *)r + (r->offset + i * sizeof(Ts4RelArray12)));
}

/* 0x88670370: in = {angle, magnitude}. Maps the angle (wrapped to [0, 2pi)) to a row pair and blend factor, then
 * finds the first threshold of the blended row above the magnitude and the interpolation factor inside it. */
void ts4_ctrl_wheel_pick_88670370(CtrlWheelOwner *self, const float *in, CtrlWheelPick *out)
{
    float ang;
    CtrlWheel *w = self->wheel;
    unsigned n, row, next, i, cnt;
    float pos, frac, prev, t;
    Ts4RelArray12 *a, *b;
    ang = in[0];
    if (ang < g_ts4_event_value) ang = in[0] + lbl_880C8F18;
    n = w->rows.count;
    pos = (float)n * g_ts4_script_constants[110] * ang;
    row = (unsigned)pos % n;
    next = (row == n - 1) ? 0 : row + 1;
    out->row = row;
    out->next = next;
    frac = pos - (float)row;
    out->frac = frac;
    a = row_at(&w->rows, row);
    b = row_at(&w->rows, next);
    cnt = a->count;
    {
        unsigned lo = cnt - 1, hi = cnt - 1;
        t = g_ts4_event_value;
        prev = g_ts4_event_value;
        i = 0;
        if (cnt != 0) {
            for (; i < cnt; i++) {
                float va = *(float *)((char *)a + (i * 4 + a->offset));
                float v = va + (*(float *)((char *)b + (i * 4 + b->offset)) - va) * frac;
                if (in[1] < v) {
                    hi = i;
                    lo = (i == 0) ? 0 : i - 1;
                    t = (in[1] - prev) / (v - prev);
                    break;
                }
                prev = v;
            }
        }
        out->t = t;
        out->lo = lo;
        out->hi = hi;
    }
}
