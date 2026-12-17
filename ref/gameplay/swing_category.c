/* Swing-category rule lists (fn_886AFDF8 and friends).  See swing_category.h. */
#include "swing_category.h"
#include "ball.h"

#include <float.h>
#include <stddef.h>
#include <math.h>

void sc_default_tuning(ScTuning *t)
{
    t->min_speed_reach = 3.5f;
    t->min_speed_bad = 4.5f;
    t->late_timing = 0.1f;
    t->window_hi = 0.1f;
    t->window_lo = -0.3f;
    t->fatality_power = 0.15f;
    t->ordinary = (ScClipWindow){5, 8};
    t->inside_out = (ScClipWindow){10, 20};
    t->bd2 = (ScClipWindow){15, 20};
}

static float min_speed(const ScInputs *in)
{
    /* fsel on the sign of (left - right): the smaller of the two lines */
    return in->min_speed_left - in->min_speed_right >= 0.0f ? in->min_speed_right : in->min_speed_left;
}

static int in_window(const ScInputs *in, const ScTuning *t)
{
    return in->manual_timing > t->window_lo && in->manual_timing < t->window_hi;
}

int sc_condition(uint32_t cond, const ScInputs *in, const ScTuning *t)
{
    switch (cond) {
    case SC_COND_NONE:
        return 1;
    case SC_COND_FATALITY:
        /* not (AI with its net request), not (sticky RB in the net zone), power above 0.15 */
        if (!in->is_human && in->ai_net_request)
            return 0;
        if (in->sticky_rb && in->in_net_zone)
            return 0;
        return in->power > t->fatality_power;
    case SC_COND_GO_TO_NET:
        return in->sticky_rb && in->in_net_zone;
    case SC_COND_IS_PERFECT:
        return in->perfect_eval > 0.5f;
    case SC_COND_REACH_SLOW:
        return min_speed(in) > t->min_speed_reach;
    case SC_COND_REACH_FAST:
        return min_speed(in) > t->min_speed_bad;
    case SC_COND_GOOD_REACH:
        return min_speed(in) > t->min_speed_reach && (!in->is_human || in_window(in, t));
    case SC_COND_BAD_REACH:
        return min_speed(in) > t->min_speed_bad && !in_window(in, t);
    case SC_COND_BAD_TIMING:
        return in->timing_value > t->late_timing;
    case SC_COND_LATE_MANUAL:
        return in->manual_timing > t->late_timing && in->slow_down < 0.5f;
    case SC_COND_IS_FAST_BALL:
        return in->is_fast_ball || in->is_baseline_fast_ball;
    case SC_COND_DROP_SHOT:
        return in->shot_id == SC_SHOT_DROP_SHOT;
    case SC_COND_VOLLEY_FORWARD:
        return in->local_x + (in->team_mode_2 ? 600.0f : 450.0f) < 0.0f &&
               in->shot_id != SC_SHOT_SLICE && in->shot_id != SC_SHOT_DROP_SHOT;
    case SC_COND_GOOD_VOLLEY_RELEASE:
        return in->volley_release > 0.5f;
    case SC_COND_BAD_VOLLEY_RELEASE:
        return !(in->volley_release > 0.5f);
    case SC_COND_VOLLEY_SPECTACULAR:
        return in->volley_spectacular != 0;
    case SC_COND_INSIDE_OUT:
        return in->is_inside_out != 0;
    case SC_COND_SKILL_REQUIRED:
        return in->skill_ok != 0;
    }
    return 0;
}

int sc_mode(int autoswing_call, int timing_state_d10, float slow_down)
{
    if (!autoswing_call)
        return 0;
    return (timing_state_d10 || slow_down > 0.5f) ? 1 : 2;
}

int sc_class(int is_volley, int is_smash, uint32_t shot_id, int require_finesse)
{
    if (is_smash)
        return 5;
    if (is_volley)
        return shot_id == SC_SHOT_TOPSPIN ? 4 : 3;
    if (shot_id == SC_SHOT_SLICE || shot_id == SC_SHOT_DROP_SHOT)
        return 2;
    return require_finesse ? 1 : 0;
}

static float clip_parameter(const ScFit *fit, int i)
{
    float t = fit->segment[i];
    if (!fit->trimmed)
        return t;
    const float *range = fit->interval[i];
    return fmaf(fminf(1.0f, fmaxf(0.0f, t)), range[1] - range[0], range[0]);
}

int sc_rank_clips(unsigned mode, const ScFit *fits, int count, ScRankedClip *winner)
{
    int selected = -1;
    winner->valid = 0;
    if (mode > 1)
        return selected;
    float initial = mode ? -FLT_MAX : FLT_MAX;
    float best[4] = {initial, initial, initial, initial};
    for (int i = 0; i < count; ++i) {
        const ScFit *fit = &fits[i];
        if (!fit->accepted)
            continue;
        /* 0x88267DE0 / 0x88268298: CR6 requires all four lanes.
         * Equal scores overwrite the previous selection. */
        int lane = 0;
        for (; lane < 4; ++lane) {
            if (!(mode ? fit->score[lane] >= best[lane] : fit->score[lane] <= best[lane]))
                break;
        }
        if (lane != 4)
            continue;
        for (lane = 0; lane < 4; ++lane)
            best[lane] = fit->score[lane];
        selected = i;
    }
    if (selected >= 0) {
        const ScFit *fit = &fits[selected];
        winner->key = fit->key;
        winner->slot = fit->slot;
        winner->blend = clip_parameter(fit, 0);
        winner->second = clip_parameter(fit, 1);
        winner->playback = fit->frame_base + fit->frame_delta;
        winner->valid = 1;
    }
    return selected;
}

void sc_resolve_clip_flags(ScClipFlags *flags, const uint32_t *row)
{
    for (uint32_t i = 0; i < flags->count; ++i) {
        const ScClipBinding *binding = &flags->bindings[i];
        uint32_t bits = row[binding->column];
        unsigned bit = 0;
        while (bits && !(bits & 1u)) {
            ++bit;
            bits >>= 1;
        }
        *binding->output = bits ? binding->values[bit] : 0;
    }

    /* Empty and unmatched modes clear only the validity byte. The
     * second and third masks select +0x443 and +0x442 respectively. */
    uint32_t mode = row[flags->mode_column];
    flags->any = 0;
    for (unsigned i = 0; mode && i < 3; ++i) {
        if ((flags->masks[i] & mode) == flags->masks[i]) {
            flags->a = i == 0;
            flags->c = i == 1;
            flags->b = i == 2;
            flags->any = 1;
            return;
        }
    }
}

float sc_clip_event_delay(const ScClipCandidate *clip)
{
    float event = fmaf(clip->key_hi - clip->key_lo, clip->blend, clip->key_lo);
    return event - clip->base;
}

int sc_clip_decide(const ScClipCandidate *clip, int automatic, int window,
                   int suppress_start, ScClipPlayback *playback)
{
    if (!clip->enabled || !clip->valid)
        return -1;
    int result = -1;
    if (automatic) {
        float delay = sc_clip_event_delay(clip);
        result = (int)delay;
        if (delay > (float)window)
            return result;
    }
    if (suppress_start)
        return result;

    int frame = (int)clip->playback;
    if (frame == playback->previous_frame)
        --frame;
    if (frame == playback->last_frame)
        --frame;
    playback->channel = automatic;
    playback->dirty = 1;
    playback->published_frame = frame;
    playback->selected_slot = clip->slot_id;
    if (playback->flags && clip->qualifiers)
        sc_resolve_clip_flags(playback->flags, clip->qualifiers);
    if (clip->slot_id >= 0) {
        playback->angle_left = clip->angle_left;
        playback->angle_right = clip->angle_right;
    }
    return 0;
}

int sc_query_levels(ScQuery q, void *user, uint32_t category, const uint32_t *levels, int nlevels,
                    int autoswing, int frames)
{
    int best = -1;
    for (int i = 0; i < nlevels && best != 0; ++i) {
        int r = q(user, category, levels[i], autoswing, frames);
        if (r == 0)
            return 0;
        if (r == -1)
            continue;
        if (best == -1 || r < best)
            best = r;
    }
    return best;
}

int sc_rally_active(uint32_t mode, int32_t deadline, int32_t now, int receiver_kind)
{
    if (mode == BALL_MODE_LET_IN || mode == BALL_MODE_LET_OUT) {
        /* subf then srwi: test the sign bit after 32-bit subtraction. */
        uint32_t remaining = (uint32_t)deadline - (uint32_t)now;
        if ((remaining >> 31) == 0)
            return 0;
    }
    return receiver_kind != 17 && receiver_kind != 18;
}

typedef struct {
    ScWalkFrame *frame;
    ScQuery query;
    void *user;
} ScFrameQuery;

static int query_frame(void *user, uint32_t category, uint32_t level, int automatic, int frames)
{
    ScFrameQuery *context = user;
    context->frame->preference = level;
    return context->query(context->user, category, level, automatic, frames);
}

ScResult sc_walk_step(ScWalkFrame *frame, const ScRow *rows, int nrows,
                      const ScInputs *in, const ScTuning *t, int autoswing_call,
                      int latched, ScQuery q, void *user,
                      const uint32_t *levels, int nlevels)
{
    ScResult result = {0, 0, 0, 0, -1};
    int reacted = in->is_human || (frame->frames_since_launch > 1 &&
                  frame->reaction_time < (float)frame->frames_since_launch);
    if (reacted && frame->rally_active) {
        ScClipWindow timing = in->is_inside_out ? t->inside_out : (in->flag_bd2 ? t->bd2 : t->ordinary);
        ScFrameQuery context = {frame, q, user};
        result = sc_walk(rows, nrows, in, t, autoswing_call, latched,
                         frame->autoswung, timing.window, timing.limit, query_frame, &context, levels, nlevels);
        if (result.started) {
            frame->player_8c = 0;
            if (in->team_mode_2)
                frame->partner_8c = 0;
        }
    } else {
        frame->no_clip_frames = 0;
    }
    if (result.autoswing_due)
        frame->autoswung = 1;
    /* A rejected walk also reaches this tail after the initial reset. */
    if (result.found)
        frame->no_clip_frames = 0;
    else if (frame->timing_base_frame < 30)
        ++frame->no_clip_frames;
    return result;
}

ScResult sc_walk(const ScRow *rows, int nrows, const ScInputs *in, const ScTuning *t,
                 int autoswing_call, int latched, int autoswung, int window, int limit,
                 ScQuery q, void *user, const uint32_t *levels, int nlevels)
{
    ScResult res = {0, 0, 0, 0, -1};
    /* 0x886AC7E0 returns -1 before visiting any level on either gate.
     * The caller still traverses eligible rows and their alternatives. */
    if (in->point_ended || in->clip_locked)
        nlevels = 0;
    for (int i = 0; i < nrows; ++i) {
        const ScRow *r = &rows[i];
        if (r->cond != SC_COND_NONE && !sc_condition(r->cond, in, t))
            continue;
        res.row = i;
        res.category = r->value;          /* also ProStyle/Surface keys reset to None */
        int normal = autoswung || (latched && r->easy_autoswing) || in->slow_down > 0.5f;
        int n;
        if (autoswing_call && !normal) {
            n = sc_query_levels(q, user, res.category, levels, nlevels, 1, window);
            if (n > 0) {
                res.autoswing_due |= n < limit;
            } else if (r->alt && n == -1) {
                res.category = r->alt;
                n = sc_query_levels(q, user, res.category, levels, nlevels, 1, window);
                if (n > 0)
                    res.autoswing_due |= n < limit;
            }
        } else {
            n = sc_query_levels(q, user, res.category, levels, nlevels, 0, 3);
            if (r->alt && n == -1) {
                res.category = r->alt;
                n = sc_query_levels(q, user, res.category, levels, nlevels, 0, 3);
            }
        }
        res.found |= n >= 0;
        res.started = n == 0;
        if (n == 0)
            break;
    }
    return res;
}


/* ---------------------------------------------------------------------------------------------- G8 */

int sc_request_autoswing_call(int is_ai, int released_before_clip)
{
    return (is_ai || released_before_clip) ? 0 : 1;
}

int sc_timing_state_d10(int is_volley, float auto_swing, float auto_volley_swing)
{
    return (is_volley ? auto_volley_swing : auto_swing) > 0.5f;
}

static float lerpf(float a, float b, float w)
{
    if (w < 0.0f)
        w = 0.0f;
    if (w > 1.0f)
        w = 1.0f;
    return a + (b - a) * w;
}

float sc_eval_auto_swing(float frames, float min_segment_speed)
{
    return (frames >= 60.0f && min_segment_speed < 5.0f) ? 1.0f : 0.0f;
}

float sc_eval_auto_volley_swing(float frames, float hand)
{
    /* curve(Hand): 60 up to 0.2, 40 at 0.8, 25 at 1.0 (piecewise linear) */
    float need;
    if (hand <= 0.2f)
        need = 60.0f;
    else if (hand <= 0.8f)
        need = lerpf(60.0f, 40.0f, (hand - 0.2f) / 0.6f);
    else
        need = lerpf(40.0f, 25.0f, (hand - 0.8f) / 0.2f);
    return frames >= need ? 1.0f : 0.0f;
}

float sc_eval_fast_net(float frames, float depth, float hand)
{
    return (frames < 40.0f && depth < lerpf(175.0f, 250.0f, hand)) ? 1.0f : 0.0f;
}

float sc_eval_fast_baseline(float depth, float hand)
{
    return depth < lerpf(150.0f, 400.0f, hand) ? 1.0f : 0.0f;
}

float sc_eval_fast_return(float depth, float ret)
{
    return depth < lerpf(200.0f, 400.0f, ret) ? 1.0f : 0.0f;
}

float sc_eval_perfect_shot(float manual_timing)
{
    return (manual_timing >= -0.1f && manual_timing < 0.1f) ? 1.0f : 0.0f;
}

int sc_fast_ball(int is_return_of_serve, int nearer_net, int frames, float abs_dz, float y)
{
    if (!(y < 240.0f))
        return SC_FAST_NONE;
    if (is_return_of_serve)       /* PT+0x110 = 65 frames, PT+0x124 = 300 cm */
        return (frames < 65 && abs_dz < 300.0f) ? SC_FAST_RETURN : SC_FAST_NONE;
    if (nearer_net)               /* PT+0x114 = 35, PT+0x128 = 200 */
        return (frames < 35 && abs_dz < 200.0f) ? SC_FAST_NET : SC_FAST_NONE;
    return (frames < 50 && abs_dz < 250.0f) ? SC_FAST_BASELINE : SC_FAST_NONE;   /* PT+0x118 / 0x12C */
}

int sc_synth_auto_swing(int fast_kind, int is_volley, int team_mode_2, float eval_return_7c4,
                        float eval_baseline_7c0, float eval_net_7bc)
{
    if (fast_kind == SC_FAST_RETURN && eval_return_7c4 > 0.5f)
        return 1;
    if (fast_kind == SC_FAST_BASELINE && eval_baseline_7c0 > 0.5f)
        return 1;
    return is_volley && fast_kind == SC_FAST_NET && !team_mode_2 && eval_net_7bc > 0.5f;
}

int sc_autoswing_gate(float timing_value, int ball_past, int is_smash, int is_volley, int fast_kind)
{
    return timing_value > -1.0f || ball_past || is_smash || is_volley || fast_kind != SC_FAST_NONE;
}

int sc_auto_commit(int frames_to_contact)
{
    return frames_to_contact <= 12;
}

int sc_ai_fatality_first(int difficulty)
{
    return difficulty >= 3;
}

int sc_ai_release_limit(int fast_ball, int bd2)
{
    if (fast_ball)
        return 20;
    return 18 + (bd2 ? 10 : 0);
}

int sc_ai_release(int min_frames, int limit)
{
    return min_frames >= 0 && min_frames < limit;
}

float sc_charge_power(int hold_frames)
{
    float x = (float)hold_frames / 60.0f;
    if (x > 1.25f)
        x = 1.25f;
    if (x < 0.0f)
        x = 0.0f;
    return x / 1.25f;
}

int sc_power_tier(float power)
{
    if (power < 0.15f)
        return 0;
    return power < 0.7f ? 1 : 2;
}

/* Swing 886C5610 (least error) and 886C54C8 (latest time). */
void sc_sweep_fit(unsigned mode, const ScSweep *in, ScFit *fit)
{
    float offset[4], step[4], da[4];
    float best = mode ? 0.0f : FLT_MAX, blend = 0, delta = 0;
    fit->trimmed = 1;
    fit->accepted = 0;
    for (int i = 0; i < 4; ++i) {
        da[i] = in->a[1][i] - in->a[0][i];
        offset[i] = in->offsets[0][i];
        step[i] = (in->offsets[1][i] - offset[i]) / 16;
    }
    for (int sample = 0; sample < 16; ++sample) {
        float b[4], db[4], d[3];
        for (int i = 0; i < 4; ++i) {
            if (sample)
                offset[i] += step[i];
            b[i] = in->b[0][i] + offset[i];
            db[i] = (in->b[1][i] + offset[i]) - b[i];
        }
        float den = da[3] - db[3];
        if (den == 0)
            continue;
        float r = 1.0f / den;
        r = fmaf(r, fmaf(-den, r, 1.0f), r);
        float s = (b[3] - in->a[0][3]) * r;
        if (!(s >= 0 && s <= 1))
            continue;

        for (int i = 0; i < 3; ++i)
            d[i] = fmaf(s, db[i], b[i]) - fmaf(s, da[i], in->a[0][i]);
        int outside = 0;
        for (int i = 0; i < 4; ++i)
            outside |= d[0] >= in->max_x[i] || d[0] <= in->min_x[i] ||
                       d[2] >= in->max_z[i] || d[2] <= in->min_z[i];
        if (outside)
            continue;

        fit->accepted = 1;
        float score = mode ? fmaf(s, da[3], in->a[0][3])
                           : d[0]*d[0] + d[1]*d[1] + d[2]*d[2];
        if (mode ? score >= best : score <= best) {
            best = score;
            blend = s;
            delta = offset[3];
        }
    }
    if (fit->accepted || !mode)
        for (int i = 0; i < 4; ++i)
            fit->score[i] = best;
    if (fit->accepted) {
        fit->segment[0] = fit->segment[1] = blend;
        fit->frame_delta = delta;
    }
}

static float sc_fraction(float n, float d)
{
    return fminf(1, fmaxf(0, n * (d == 0 ? 1 : 1.0f / d)));
}

/* Find the portion of the relative motion inside one axis's limits. */
static int sc_axis_window(float x, float y, float low, float high,
                          float *enter, float *leave)
{
    float a = fminf(x, y), b = fmaxf(x, y);
    if (a >= high || b <= low)
        return 0;
    float l = sc_fraction(low - a, b - a);
    float h = sc_fraction(high - a, b - a);
    *enter = fmaxf(*enter, y >= x ? l : 1 - h);
    *leave = fminf(*leave, y >= x ? h : 1 - l);
    return 1;
}

static void sc_retime(float v[2][4], float start, float end)
{
    float duration = v[1][3] - v[0][3];
    if (duration < 0.1f)
        return;
    float r = 1.0f / duration;
    r = fmaf(r, fmaf(-duration, r, 1), r);
    float t0 = start - v[0][3], t1 = end - v[0][3];
    for (int i = 0; i < 4; ++i) {
        float slope = (v[1][i] - v[0][i]) * r;
        v[1][i] = fmaf(slope, t1, v[0][i]);
        v[0][i] = fmaf(slope, t0, v[0][i]);
    }
}

/* Separate VMX multiply and add instructions round between operations. */
static float sc_rounded_product(float a, float b)
{
    volatile float product = a * b;
    return product;
}

/* Swing 886C8C68 minimizes horizontal separation, 886C8878 maximizes time.
 * Clipping uses per-lane bounds. Playback and the two blends use W. */
void sc_untrimmed_fit(unsigned mode, const ScSweep *in, ScFit *fit)
{
    float best = mode ? 0 : FLT_MAX, step[4], offset[4], time = 0, delta = 0;
    fit->trimmed = fit->accepted = 0;
    for (int i = 0; i < 4; ++i) {
        offset[i] = in->offsets[0][i];
        step[i] = (in->offsets[1][i] - offset[i]) / 16;
    }
    for (int sample = 0; sample < 16; ++sample) {
        float a[2][4], b[2][4], lo[4], hi[4];
        for (int i = 0; i < 4; ++i) {
            if (sample)
                offset[i] += step[i];
            for (int j = 0; j < 2; ++j) {
                a[j][i] = in->a[j][i];
                b[j][i] = in->b[j][i] + offset[i];
            }
        }
        float start = fmaxf(a[0][3], b[0][3]);
        float end = fmaxf(start, fminf(a[1][3], b[1][3]));
        sc_retime(a, start, end);
        sc_retime(b, start, end);
        int valid = 1;
        for (int i = 0; i < 4; ++i) {
            lo[i] = 0;
            hi[i] = 1;
            valid &= sc_axis_window(b[0][0]-a[0][0], b[1][0]-a[1][0],
                                    in->min_x[i], in->max_x[i], &lo[i], &hi[i]);
            valid &= sc_axis_window(b[0][2]-a[0][2], b[1][2]-a[1][2],
                                    in->min_z[i], in->max_z[i], &lo[i], &hi[i]);
        }
        if (!valid)
            continue;
        fit->accepted = 1;
        float left[4], right[4], distance = 0, speed = 0, dot = 0;
        for (int i = 0; i < 4; ++i) {
            float da = a[1][i] - a[0][i];
            left[i] = fmaf(lo[i], da, a[0][i]);
            right[i] = fmaf(hi[i], da, a[0][i]);
            if (!mode && (i == 0 || i == 2)) {
                float db = b[1][i] - b[0][i];
                float p = fmaf(lo[i], db, b[0][i]);
                float q = fmaf(hi[i], db, b[0][i]);
                float d = p - left[i], v = (q - p) - (right[i] - left[i]);
                distance += sc_rounded_product(d, d);
                speed += sc_rounded_product(v, v);
                dot += sc_rounded_product(d, v);
            }
        }
        float score = right[3], t = hi[3];
        if (!mode) {
            float edge = speed + (dot + dot);
            t = speed == 0 ? 0 : sc_fraction(-dot, speed);
            float change = t * fmaf(speed, t, dot + dot);
            if (change >= fminf(0, edge))
                t = edge <= 0 ? 1 : 0;
            score = fmaxf(0, distance + fminf(change, fminf(0, edge)));
        }
        if (mode ? score > best : score <= best) {
            best = score;
            time = fmaf(t, right[3] - left[3], left[3]);
            delta = offset[3];
        }
    }
    if (mode)
        fit->accepted = best > 0;
    if (!fit->accepted)
        return;
    for (int i = 0; i < 4; ++i)
        fit->score[i] = best;
    fit->frame_delta = delta;
    fit->segment[0] = sc_fraction(time - in->a[0][3], in->a[1][3] - in->a[0][3]);
    fit->segment[1] = sc_fraction((time - delta) - in->b[0][3], in->b[1][3] - in->b[0][3]);
}

static float sc_range_inverse(float width)
{
    float d = width == 0 ? 1 : width;
    float r = 1.0f / d;
    return (fmaf(-r, d, 1) + 1) * r;
}

static void sc_crop(float segment[2][4], float interval[2],
                    float low, float high, float first, float last)
{
    float r = sc_range_inverse(high - low);
    interval[0] = (first - low) * r;
    interval[1] = (last - low) * r;
    for (int i = 0; i < 4; ++i) {
        float a = segment[0][i], d = segment[1][i] - a;
        segment[0][i] = fmaf(interval[0], d, a);
        segment[1][i] = fmaf(interval[1], d, a);
    }
}

/* Swing 88267A48 / 88267F00, after resolving the key and slot tables. */
void sc_fit_candidate(unsigned mode, const ScSweep *source,
                      const ScClipRanges *ranges, ScFit *fit)
{
    ScSweep sweep = *source;
    const float *k = ranges->key_row, *s = ranges->slot_row;
    fit->accepted = 0;
    fit->trimmed = k && s;
    if (mode > 1)
        return;
    if (fit->trimmed) {
        float scale = sc_range_inverse(k[1] - k[0]) * (k[3] - k[2]);
        float low = fmaf(ranges->key_range[0] - k[0], scale, k[2]);
        float high = fmaf(ranges->key_range[1] - k[0], scale, k[2]);
        float first = fmaxf(low, s[2]), last = fminf(high, s[3]);
        if (first > last || s[0] > ranges->key_range[1])
            return;
        sc_crop(sweep.a, fit->interval[0], low, high, first, last);
        sc_crop(sweep.b, fit->interval[1], s[2], s[3], first, last);
    }

    fit->frame_base = source->offsets[0][3];
    for (int i = 0; i < 4; ++i) {
        sweep.offsets[1][i] -= sweep.offsets[0][i];
        sweep.offsets[0][i] = 0;
        if (ranges->mirror_z) {
            sweep.max_z[i] = -source->min_z[i];
            sweep.min_z[i] = -source->max_z[i];
        }
    }
    float start = fmaxf(0, sweep.a[0][3] - sweep.b[1][3]);
    float end = fminf(sweep.offsets[1][3], sweep.a[1][3] - sweep.b[0][3]);
    if (end < start)
        return;
    sc_retime(sweep.offsets, start, end);
    if (fit->trimmed)
        sc_sweep_fit(mode, &sweep, fit);
    else
        sc_untrimmed_fit(mode, &sweep, fit);
}

/* Swing 886C5A08, between the grid query and candidate insertion. */
int sc_transition_allowed(const ScEventSource *from, int column, uint16_t event,
                          const int16_t *matrix, int rows, int stride,
                          const ScEventRule *rules, int rule_count)
{
    int row = from->row, source = from->event;
    if (from->split && source == 0 && from->linked_row >= 0) {
        row = from->linked_row;
        source = from->linked_count > 2 ? from->linked_count - 1 : 1;
    } else if (from->split && source == 1) {
        row = from->next_row;
        source = from->next_event;
    }
    if (row < 0 || row >= rows || column < 0 || column >= stride)
        return 0;
    int index = matrix[(size_t)row * stride + column];
    if (index < 0 || index >= rule_count)
        return 0;
    const ScEventRule *rule = &rules[index];
    if (rule->tag != 0x575896F4u)
        return 0;
    if (source == rule->source && event == rule->destination)
        return 1;
    switch (rule->source) {
    case 5: return source <= 1 && event == source;
    case 6: return source <= 1 && event == 0;
    case 7: return (source == 2 || source == 3) && event == 0;
    default: return 0;
    }
}

/* Swing 886D9958, 886C9228 and 886C4190. The grid stops at 256 spatial
 * hits per key even when none of those slots can start a transition. */
int sc_collect_slots(const ScClipGrid *grid, const ScGridRange *ranges, int count,
                     const ScEventSource *from, const ScBox *key, const float margin[4],
                     int32_t now, uint32_t mode, uint16_t out[SC_GRID_LIMIT])
{
    float cutoff = (float)now + (mode == 0x2994504Eu ? 10 : 40);
    if (!(cutoff >= key->low[3]))
        return 0;
    ScBox query;
    for (int i = 0; i < 4; ++i) {
        query.low[i] = key->low[i] - margin[i];
        query.high[i] = key->high[i] + margin[i];
    }
    query.high[3] = fminf(cutoff, query.high[3]);

    int hits = 0, accepted = 0;
    for (int r = 0; r < count; ++r) {
        if (ranges[r].begin < 0 || ranges[r].end > grid->count)
            continue;
        for (int j = ranges[r].begin; j < ranges[r].end; ++j) {
            const ScBox *box = &grid->boxes[j];
            int axis = 0;
            for (; axis < 4; ++axis)
                if (!(query.high[axis] >= box->low[axis] && box->high[axis] >= query.low[axis]))
                    break;
            if (axis != 4)
                continue;
            const ScGridTarget *target = &grid->targets[j];
            if (sc_transition_allowed(from, target->column, target->event,
                                      grid->matrix, grid->rows, grid->stride,
                                      grid->rules, grid->rule_count))
                out[accepted++] = (uint16_t)j;
            if (++hits == SC_GRID_LIMIT)
                return accepted;
        }
    }
    return accepted;
}

/* 88179B48 / 88179C68. The first and last heights must overlap the
 * band strictly. Interpolate all four components on each crossing. */
static int clip_height(const ScStrip *strip, int descending, float low, float high,
                       float ends[2][4])
{
    if (strip->count < 2)
        return 0;
    const float (*p)[4] = strip->points;
    int last = strip->count - 1;
    if (descending ? (p[0][1] <= low || p[last][1] >= high)
                   : (p[0][1] >= high || p[last][1] <= low))
        return 0;
    int j = 1;
    for (int e = 0; e < 2; ++e) {
        float y = e == descending ? low : high;
        while (j <= last && (descending ? p[j][1] > y : p[j][1] < y))
            ++j;
        if (j > last) {
            for (int k = 0; k < 4; ++k)
                ends[e][k] = p[last][k];
            continue;
        }
        float dy = p[j][1] - p[j-1][1];
        float t = dy == 0 ? 0 : sc_fraction(y - p[j-1][1], dy);
        for (int k = 0; k < 4; ++k)
            ends[e][k] = fmaf(p[j][k] - p[j-1][k], t, p[j-1][k]);
    }
    return 1;
}

/* 886C9AC0, 8890D868 and 886C42D0. Keep strip, event, sample order. */
int sc_contact_slots(const ScContactInput *in, const ScStrip *strips, int strip_count,
                     const ScContactEvent *events, int event_count,
                     ScContactSlot *out, int capacity, int used, ScGridRange *range)
{
    if (used < 0 || used > capacity || used > INT16_MAX)
        return -1;
    if (range->begin >= 0)
        return used;
    if (!in) {
        *range = (ScGridRange){(int16_t)used, (int16_t)used};
        return used;
    }
    float contact[4] = {0};
    for (int k = 0; k < 3; ++k)
        contact[k] = in->contact[k] * in->contact_scale[k];
    int n = used;
    for (int i = 0; i < strip_count; ++i) {
        float ends[2][4];
        if (!clip_height(&strips[i], (in->first_strip ^ i) & 1,
                         contact[1] - in->down, contact[1] + in->up, ends))
            continue;
        for (int e = 0; e < event_count; ++e) {
            if (!events[e].enabled)
                continue;
            for (int j = 0; j < events[e].count; ++j) {
                if (n >= capacity || n >= INT16_MAX)
                    return -1;
                ScContactSlot *slot = &out[n++];
                slot->event = e;
                slot->sample = j;
                for (int k = 0; k < 4; ++k) {
                    float sign = in->mirror && (k == 0 || k == 2) ? -1 : 1;
                    for (int t = 0; t < 2; ++t) {
                        slot->offsets[t][k] = k == 1 ? 0 : sign * ends[t][k];
                        float base = k == 1 ? 0 : slot->offsets[0][k] - contact[k];
                        slot->segment[t][k] = base - sc_rounded_product(
                            events[e].motion[j][t][k], in->motion_scale[k]);
                    }
                    float delta = slot->offsets[1][k] - slot->offsets[0][k];
                    float a = slot->segment[0][k], b = slot->segment[1][k];
                    slot->box.low[k] = fminf(fminf(a, b), fminf(a+delta, b+delta));
                    slot->box.high[k] = fmaxf(fmaxf(a, b), fmaxf(a+delta, b+delta));
                }
            }
        }
    }
    *range = (ScGridRange){(int16_t)used, (int16_t)n};
    return n;
}

/* 886C6920. Point storage has eight leading samples. The time lane
 * follows the fractional key index even beyond the final spatial sample. */
static int sample_motion(const ScMotionLayer *layer, float time, int lower, float out[4])
{
    int hi = lower;
    while (hi < layer->count - 1 && layer->times[hi] < time)
        ++hi;
    int lo = hi > 0 ? hi - 1 : 0;
    float t = (time - layer->times[lo]) * sc_range_inverse(layer->times[hi] - layer->times[lo]);
    const float *a = layer->points[lo < 54 ? lo + 8 : 62];
    const float *b = layer->points[hi < 55 ? hi + 8 : 63];
    for (int k = 0; k < 3; ++k)
        out[k] = fmaf(t, b[k] - a[k], a[k]);
    out[3] = fmaf(t, (float)hi - (float)lo, (float)lo);
    return lo;
}

/* 886CECE0, 886CB970 and 886C9688. The removal order affects later ties. */
int sc_motion_keys(ScMotionKey *keys, int count, const ScMotionLayer *layers,
                   int layer_count, const float origin[3], int32_t frame,
                   float (*segments)[2][4], ScBox *boxes)
{
    if (layer_count <= 0 || count < 0)
        return -1;
    int i = 0;
    while (i < count) {
        ScMotionKey *key = &keys[i];
        const ScMotionLayer *layer = &layers[key->layer < layer_count ? key->layer : layer_count-1];
        float start = key->time[0], end = key->time[1];
        if (layer->count > 0) {
            key->time[0] = fmaxf(start, layer->times[0]);
            key->time[1] = fminf(end, layer->times[layer->count-1]);
        }
        if (layer->count <= 0 || key->time[0] > key->time[1]) {
            keys[i] = keys[--count];
            continue;
        }
        int lo = sample_motion(layer, key->time[0], 0, segments[i][0]);
        sample_motion(layer, key->time[1], lo, segments[i][1]);
        float base = key->range[0];
        float slope = sc_range_inverse(end - start) * (key->range[1] - base);
        for (int j = 0; j < 2; ++j)
            key->range[j] = fmaf(key->time[j] - start, slope, base);
        for (int k = 0; k < 4; ++k) {
            float offset = k == 3 ? (float)frame : origin[k];
            float a = segments[i][0][k] += offset;
            float b = segments[i][1][k] += offset;
            boxes[i].low[k] = fminf(a, b);
            boxes[i].high[k] = fmaxf(a, b);
        }
        ++i;
    }
    return count;
}

/* 886C48C8 and 886C4638 are independent searches. 886C66C0 takes
 * the newer result unless the +0x55 flag disables the contact override. */
int sc_layer_index(const ScLayer *const *stack, int count, float now, int window_only)
{
    for (int i = count; i > 0; --i) {
        const ScLayer *layer = stack[i-1];
        if ((!window_only && layer->contact != UINT16_MAX) ||
            (layer->weight != 0 && now >= layer->start && now <= layer->end))
            return i-1;
    }
    return -1;
}

/* 886D5028 compares the layer pointer after visiting it. */
int sc_layer_walk(const ScLayer *const *stack, int count, int selected, int *indices)
{
    if (selected < 0 || selected >= count)
        return 0;
    int n = 0;
    for (int i = count; i > 0; --i) {
        indices[n++] = i-1;
        if (stack[i-1] == stack[selected])
            break;
    }
    return n;
}

float sc_layer_weight(const ScLayer *layer, float fallback)
{
    return !layer || signbit(layer->curve_weight) ? fallback : layer->curve_weight;
}

int sc_idle_before(const ScLayer *layer, float now, float delay)
{
    return layer && layer->tag == 0x7C161A2Bu &&
           signbit((delay + 20.0f) - (layer->end - now));
}

void sc_idle_flags(ScIdleFlags *flags, const ScLayer *layer, float now, float delay,
                   uint8_t blocked, float local_x, float receiver_c6c, uint32_t side)
{
    if (blocked || !signbit(-800.0f - local_x))
        return;
    int positive = signbit(200.0f - receiver_c6c) != 0;
    int negative = signbit(receiver_c6c + 200.0f) != 0;
    if (!(positive || negative) || !sc_idle_before(layer, now, delay))
        return;
    int left = side == 0xDA554856u;
    flags->fc0 = left ? positive : negative;
    flags->fc1 = left ? negative : positive;
    flags->value_3bc = 40;
}
