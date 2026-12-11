/* nearmiss: 103 off (register shift; not permuted); /Oc. blocker: the target keeps a dead `lfs f0,0(r25)` of the result after the first (pre-loop) evaluation, holding that out pointer in r25 and a separate i*8 induction in r24, which adds r14 and 16 bytes of frame; every source form tried (float/double local, struct return, empty compare) drops the load */
typedef struct Q5f1dPkSelf Q5f1dPkSelf;
typedef struct Q5f1dPkEval Q5f1dPkEval;
typedef struct Q5f1dPkOut { float v; int pad; } Q5f1dPkOut;
typedef struct Q5f1dPkItem { char pad[0x30]; } Q5f1dPkItem;
typedef struct Q5f1dPkRange { int first; int last; int pad; } Q5f1dPkRange;
typedef struct Q5f1dPkData {
    char pad0[0x5a0];
    Q5f1dPkItem *items;
    char pad5a4[8];
    Q5f1dPkRange ranges[1];
} Q5f1dPkData;
typedef struct Q5f1dPkEvalVt {
    void *s0, *s4;
    void (*eval)(Q5f1dPkEval *ev, Q5f1dPkItem *item, Q5f1dPkSelf *self, Q5f1dPkOut *out, void *a, void *b);
} Q5f1dPkEvalVt;
struct Q5f1dPkEval { Q5f1dPkEvalVt *vt; };
typedef struct Q5f1dPkBest { int index; Q5f1dPkSelf *owner; float f8; int fc; } Q5f1dPkBest;
typedef struct Q5f1dPkSpan { int lo; int hi; int pad; } Q5f1dPkSpan;
struct Q5f1dPkSelf {
    Q5f1dPkSpan spans[4];
    Q5f1dPkBest best[4];
    char pad70[0xc];
    Q5f1dPkOut *outs;
    char pad80[8];
    Q5f1dPkData *data;
    int f8c;
};
extern float g_ts4_script_constants[];
extern float g_ts4_event_value;

static __inline float q5f1d_pk_eval(Q5f1dPkSelf *self, Q5f1dPkEval *ev, Q5f1dPkData *d, int i, void *a, void *b)
{
    Q5f1dPkOut *out = &self->outs[i];
    ev->vt->eval(ev, &d->items[i], self, out, a, b);
    return out->v;
}

void ts4_ctrl_pick_best_88660AE0(Q5f1dPkSelf *self, Q5f1dPkEval *ev, void *a, void *b, int k)
{
    Q5f1dPkData *d = self->data;
    int end = d->ranges[k].last + 1;
    int i = d->ranges[k].first;
    Q5f1dPkSpan *span = &self->spans[k];
    float best = g_ts4_script_constants[0x38 / 4];
    float zero = g_ts4_event_value;
    int best_i = -1;
    int sum = 0;
    int cnt = 0;
    int lo = end;
    int hi = i;
    float v;

    if (i != end) {
        v = q5f1d_pk_eval(self, ev, d, i, a, b);
        do {
            v = q5f1d_pk_eval(self, ev, d, i, a, b);
            if (v >= zero) {
                if (i < lo) lo = i;
                if (i >= hi) hi = i;
            }
            if (v == best) {
                sum += i;
                cnt++;
            } else if (best < v) {
                best = v;
                best_i = i;
                sum = i;
                cnt = 1;
            }
            i++;
        } while (i != end);
        if (cnt > 1) {
            best_i = sum / cnt;
        }
    }
    if (lo > hi) {
        lo = hi;
    }
    span->lo = lo;
    span->hi = hi;
    if (best_i >= 0) {
        Q5f1dPkBest t;
        t.index = best_i;
        t.owner = self;
        t.f8 = zero;
        t.fc = self->f8c;
        self->best[k] = t;
    }
}
