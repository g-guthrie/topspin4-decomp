#include "timing.h"

#include <math.h>

static float vector_length(const float v[3])
{
    float length2 = v[0]*v[0] + v[1]*v[1] + v[2]*v[2];
    if (length2 > 0) {
        float r = 1.0f / sqrtf(length2);
        r = fmaf(r, fmaf(-0.5f * length2, r*r, 0.5f), r);
        return length2 * r;
    }
    return 0;
}

/* 8868E248. A zero tick difference uses one second. Negative times
 * are not clamped. Both positions are already in world coordinates. */
Ts4ReachDemand ts4_reach_demand(const float launch[3], const float position[3],
                                int32_t frame, int32_t launch_frame)
{
    float delta[3];
    for (int i = 0; i < 3; ++i)
        delta[i] = launch[i] - position[i];
    float seconds = (float)(int32_t)((uint32_t)frame - (uint32_t)launch_frame) * (1.0f / 60.0f);
    float metres = vector_length(delta) * 0.01f;
    return (Ts4ReachDemand){metres, metres / (seconds == 0 ? 1.0f : seconds)};
}

/* 8865EC70 mirrors both horizontal coordinates. 886600E0 returns a
 * tick difference used as an index, equivalent to i for ball_predict. */
int ts4_receiver_timing(Ts4ReceiverTiming *out, const ball_sample *samples, int count,
                        float local_x, float local_z, uint32_t court_side, int32_t clock)
{
    *out = (Ts4ReceiverTiming){.lower = -1000.0f, .upper = 1000.0f};
    if (count <= 0)
        return -1;
    if (court_side == 0xA2EDA1E7u) {
        local_x = -local_x;
        local_z = -local_z;
    }
    int last = count - 1;
    int descending = signbit(samples[last].pos_cm[0] - samples[0].pos_cm[0]);
    int i = 0;
    for (; i < last; ++i) {
        float x = samples[i].pos_cm[0];
        if (signbit(descending ? x - local_x : local_x - x))
            break;
    }
    const ball_sample *hit = &samples[i];
    out->frames_left = (float)(int32_t)((uint32_t)hit->tick - (uint32_t)clock);
    out->lateral_gap_cm = fabsf(hit->pos_cm[2] - local_z);
    out->speed_kmh = vector_length(hit->vel) * 3.6f;
    return i;
}

int ts4_contact_inputs(Ts4ContactOutput *out, const Ts4ContactInput *in,
                       const ball_sample *samples, const float *sample_values, int count)
{
    if (in->serving || count <= 0)
        return -1;
    uint32_t i = (uint32_t)in->contact_tick - (uint32_t)samples[0].tick;
    if (i >= (uint32_t)count)
        return -1;

    const ball_sample *hit = &samples[i];
    for (int k = 0; k < 3; ++k)
        out->from[k] = hit->pos_cm[k];
    float x = in->court_side == 0xA2EDA1E7u ? -hit->pos_cm[0] : hit->pos_cm[0];
    if (!out->flag_57d && !in->classic && !in->advanced && in->baseline && in->smash &&
        in->launch_x > -600 && in->launch_x - x > 300)
        out->flag_57d = 1;
    out->callback_value = in->callback_value;
    out->team_value = in->team_value;
    out->sample_value = sample_values[i];
    out->speed_kmh = vector_length(hit->vel) * 3.6f;
    if (in->playing) {
        int32_t elapsed = (int32_t)((uint32_t)in->clip_tick - (uint32_t)in->prediction_tick);
        out->elapsed = elapsed >= 0 ? (float)elapsed : 1000.0f;
    }
    return (int)i;
}

const Ts4Range ts4_timing_baseline[6] = {
    {10, 12, 1.0f, 0.5f}, {12, 15, 0.5f, 0.25f}, {15, 20, 0.25f, 0.0f},
    {20, 25, 0.0f, -0.25f}, {25, 30, -0.25f, -0.5f}, {30, 40, -0.5f, -1.0f},
};
const Ts4Range ts4_timing_volley[6] = {
    {10, 12, 1.0f, 0.6f}, {12, 15, 0.6f, 0.3f}, {15, 20, 0.3f, 0.0f},
    {20, 25, 0.0f, -0.3f}, {25, 30, -0.3f, -0.6f}, {30, 40, -0.6f, -1.0f},
};

float ts4_range_curve(const Ts4Range *r, int n, float x)
{
    const Ts4Range *k = r;
    float t, w;
    if (n <= 0) return 0.0f;
    for (int i = 0; i < n && r[i].in_start <= x; i++) k = &r[i];
    w = k->in_stop - k->in_start;
    t = x - k->in_start;
    if (t < 0.0f) t = 0.0f;          /* fsel at 0x88189A7C */
    if (t - w >= 0.0f) t = w;        /* fsel at 0x88189A9C */
    return t / w * (k->out_stop - k->out_start) + k->out_start;
}

float ts4_timing_value(const Ts4Range *worst, int nw, const Ts4Range *best, int nb,
                       int has_prediction, float frames, float ability)
{
    float a, b;
    if (!has_prediction) return -1.0f;
    a = ts4_range_curve(worst, nw, frames);
    b = ts4_range_curve(best, nb, frames);
    return (b - a) * ability + a;   /* fmadds at 0x8867E224 */
}
