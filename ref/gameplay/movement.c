/* Reference implementation of the movement planner decoded from
 * fn_886B8468 / fn_886BD690 / fn_88699FC0 / fn_88688948.  See
 * docs/gameplay/movement-and-ai.md for evidence and confidence levels. */
#include "movement.h"

#include <math.h>

const char *mv_state_name(int s)
{
    static const char *const n[MV_STATE_COUNT] = {
        "Wait", "AnticipateA", "AnticipateB", "SwingReady", "Swing",
        "Approach", "ApproachNear", "Turn", "Stop", "Replan", "AltA", "AltB",
        "AltSwing", "Hold", "BallWindow", "Choose", "Volley", "ReadyA",
        "ReadyB", "Reach", "Rush", "JogJogPrepared", "JogPrepared"};
    return (s >= 0 && s < MV_STATE_COUNT) ? n[s] : "?";
}

static const uint32_t mirrored_side = 0xa2eda1e7u;

float mv_probe_depth(struct mv_v2 player, struct mv_v2 point, struct mv_v2 direction,
                     uint32_t team_side)
{
    struct mv_v2 hit;
    float t, u;
    /* The original uses the output even for parallel lines. */
    mv_line_intersect(point, direction, player, (struct mv_v2){0, 1}, &hit, &t, &u);
    float dz = hit.z - player.z;
    return team_side == mirrored_side ? -dz : dz;
}

int mv_receiver_line(const ball_sample *samples, int count, int current,
                     struct mv_v2 fallback_start, struct mv_v2 fallback_end,
                     struct mv_v2 *point, struct mv_v2 *direction)
{
    if (count < 0 || (count && (current < 0 || current >= count)))
        return 0;
    if (count) {
        const float *a = samples[current].pos_cm, *b = samples[count-1].pos_cm;
        fallback_start = (struct mv_v2){a[0], a[2]};
        fallback_end = (struct mv_v2){b[0], b[2]};
    }
    *point = fallback_start;
    float x = fallback_end.x - point->x, z = fallback_end.z - point->z;
    float length = sqrtf(x*x + z*z);
    *direction = length == 0 ? (struct mv_v2){0, 0} : (struct mv_v2){x/length, z/length};
    return 1;
}

/* 88692720 projects onto an unbounded line, not a finite trajectory. */
static float line_distance_sq(struct mv_v2 pos, struct mv_v2 point, struct mv_v2 dir)
{
    float t = (pos.x - point.x)*dir.x + (pos.z - point.z)*dir.z;
    float x = fmaf(t, dir.x, point.x) - pos.x;
    float z = fmaf(t, dir.z, point.z) - pos.z;
    return x*x + z*z;
}

void mv_receiver_update(struct mv_receiver_space *out, struct mv_v2 local, uint32_t side,
                        struct mv_v2 point, struct mv_v2 direction, float shift,
                        struct mv_v2 ball, const ball_sample *samples, int count, int32_t clock)
{
    struct mv_v2 pos = local;
    if (side == mirrored_side) {
        pos.x = -pos.x;
        pos.z = -pos.z;
    }
    out->distance_sq = line_distance_sq(pos, point, direction);
    out->distance = sqrtf(out->distance_sq);
    struct mv_v2 shifted = pos;
    shifted.x += side == 0x317C51B7u ? -shift : shift;
    out->shifted_sq = line_distance_sq(shifted, point, direction);
    out->shifted = sqrtf(out->shifted_sq);
    out->lateral = mv_probe_depth(pos, point, direction, side);

    float best = INFINITY;
    for (int i = 0; i < count; ++i) {
        float gap = fabsf(pos.x - samples[i].pos_cm[0]);
        if (gap < best) {
            best = gap;
            out->nearest_frames = (int32_t)((uint32_t)samples[i].tick - (uint32_t)clock);
        }
    }

    struct mv_v2 normal = {-direction.z, direction.x}, hit;
    float t, u;
    mv_line_intersect(point, direction, pos, normal, &hit, &t, &u);
    float x = hit.x - ball.x, z = hit.z - ball.z;
    float length = sqrtf(x*x + z*z);
    out->signed_distance = x*direction.x + z*direction.z < 0 ? -length : length;
}

void mv_miss_space(struct mv_miss_input *in, float player_x, float ball_x,
                   uint32_t state_side, uint32_t team_side, float value_c5c,
                   float depth_offset, const PlCurve16 *ramp)
{
    /* 0x8866BEE0 mirrors the ball with S+0x8D0. The test is directional. */
    float local_ball_x = state_side == mirrored_side ? -ball_x : ball_x;
    in->near_mirrored_x = value_c5c < 200.0f && player_x - local_ball_x < 100.0f;

    /* 0x886986C8 converts the player to world space with the team's tag.
     * The zero plane counts as same side. Flip the difference back only
     * after subtracting in world space. */
    float world_x = team_side == mirrored_side ? -player_x : player_x;
    in->reach_within_range = 0;
    if (world_x * ball_x >= 0.0f) {
        float dx = world_x - ball_x;
        float reach = pl_curve16(ramp, fabsf(depth_offset));
        if (team_side == mirrored_side)
            dx = -dx;
        in->reach_within_range = reach <= dx;
    }
}

int mv_swing_miss(const struct mv_miss_input *in, int *low_input_frames)
{
    int special = in->mode == 2 && in->last_hitter_tag == 0x2c59faeau;
    int late = in->since_launch > 20;
    int lost = special && late && !in->near_mirrored_x;
    int sampled = in->sample_index != -1;
    int miss = 0;
    switch (in->state) {
    case MV_WAIT: case MV_ANTICIPATE_A: case MV_SWING_READY:
    case MV_APPROACH: case MV_ALT_A: case MV_ALT_B: case MV_CHOOSE:
        miss = (sampled && in->frames_left < 0) || lost;
        break;
    case MV_ANTICIPATE_B:
        miss = (special || (!in->flag30 && !in->flag64)) && late && !in->near_mirrored_x;
        break;
    case MV_SWING: case MV_APPROACH_NEAR: case MV_REPLAN: case MV_BALL_WINDOW:
    case MV_VOLLEY: case MV_READY_A: case MV_READY_B: case MV_REACH:
        miss = (sampled && in->frames_left < 0 && in->reach_within_range) || lost;
        if (in->state == MV_BALL_WINDOW && in->receiver_present && in->receiver_count > 10)
            miss = 1;
        break;
    case MV_ALT_SWING:
        miss = (sampled && in->frames_left < -20) || lost;
        break;
    case MV_HOLD:
        miss = 1;
        break;
    case MV_RUSH: case MV_JOGJOG: case MV_JOG:
        if (in->human) {
            if (in->stick_value < 0.25f)
                *low_input_frames = *low_input_frames == INT32_MAX ? INT32_MIN : *low_input_frames + 1;
            else
                *low_input_frames = 0;
            miss = *low_input_frames >= in->low_input_limit;
        }
        if (!miss && in->elapsed > in->elapsed_limit) {
            float required = 100.0f;
            if (in->frames_left > 0) {
                float excess = fmaxf(0.0f, in->distance - in->allowance);
                required = (excess / (float)in->frames_left) * 0.6f;
            }
            miss = in->speed_limit < required;
        }
        miss = miss || (sampled && in->frames_left < -20) || (special && late);
        break;
    default: /* Turn, Stop and out-of-range states */
        break;
    }
    /* The counter is updated even if the rally gate suppresses the miss. */
    return in->rally_active && miss;
}

/* fn_88688948: usable iff farther than the mode minimum and the margin
 * table value for (distance, slack) reaches the threshold. */
int mv_mode_valid(const struct mv_cfg *cfg, const struct mv_mode_cfg *mode,
                  float dist, float slack, mv_table_fn tab, void *user)
{
    if (dist * dist <= mode->min_distance * mode->min_distance)
        return 0;
    return tab(mode, dist, slack, user) >= cfg->validity_threshold;
}

/* fn_88699FC0 (verified order: Rush, JogJogPrepared(+0x284),
 * JogPrepared(+0x298)). */
int mv_select_move_state(const struct mv_cfg *cfg, int profile_is_238_248,
                         int profile_is_1f8, int sample_is_volley,
                         float rush_player_value, float dist, float slack,
                         mv_table_fn tab, void *user, int *out_flags_cleared)
{
    if (out_flags_cleared)
        *out_flags_cleared = 0;
    if (profile_is_238_248)
        return MV_ALT_B;
    if (profile_is_1f8)
        return MV_SWING_READY;
    if (sample_is_volley)
        return MV_VOLLEY;
    if (rush_player_value > cfg->rush_guard &&
        mv_mode_valid(cfg, &cfg->rush, dist, slack, tab, user)) {
        if (out_flags_cleared)
            *out_flags_cleared = 1;
        return MV_RUSH;
    }
    if (mv_mode_valid(cfg, &cfg->jogjog, dist, slack, tab, user)) {
        if (out_flags_cleared)
            *out_flags_cleared = 1;
        return MV_JOGJOG;
    }
    if (mv_mode_valid(cfg, &cfg->jog, dist, slack, tab, user)) {
        if (out_flags_cleared)
            *out_flags_cleared = 1;
        return MV_JOG;
    }
    return MV_APPROACH;
}

static int go_hold(struct mv_planner *p)
{
    /* the game copies the current command (+0x130/+0x134) to +0x288/+0x28c */
    p->last_cmd_valid = 1;
    return MV_HOLD;
}

static int go_replan(struct mv_planner *p, const struct mv_world *w, int from)
{
    p->saved_state = from;
    p->saved_candidate = w->candidate_index;
    return MV_REPLAN;
}

static int anticipate(struct mv_planner *p, const struct mv_world *w, int cur)
{
    int sel = w->sel_from_anticipate;
    if (sel != cur)
        return sel;
    if (w->human || !w->rally_active || !w->sets_valid)
        goto stay;
    if (w->shot_window_a)
        return MV_READY_B;
    if (w->ball_window && !w->prepared_or_rushjog)
        return MV_READY_A;
    return go_hold(p);
stay:
    return cur;
}

int mv_next_state(struct mv_planner *p, const struct mv_cfg *cfg,
                  const struct mv_world *w, struct mv_out *out)
{
    int cur = p->state;
    int r;

    if (out) {
        out->speed_override_set = 0;
        out->speed_override = 0.0f;
        out->request_search_profile = 0;
        out->stand_still = 0;
        out->side_flags_set = 0;
        out->flag_right = out->flag_left = 0;
    }
    /* prologue: pending interrupt turns into Turn (7) or Stop (8) */
    if (p->pending_interrupt) {
        p->pending_interrupt = 0;
        if (w->interrupt_to_turn) {
            p->saved_state = cur;
            cur = w->interrupt_dir_positive ? MV_STOP : MV_TURN;
        }
    }
    switch (cur) {
    case MV_WAIT:
        if ((float)w->frames_since_opp_hit >= cfg->reaction_frames ||
            w->opp_mode_is_2)
            return MV_ANTICIPATE_A;
        return cur;
    case MV_ANTICIPATE_A:
        if (w->pending_candidate)
            return MV_BALL_WINDOW;
        r = anticipate(p, w, cur);
        if (r != cur)
            return r;
        /* stay unless the hold window ran out: then go to phase B */
        if (((float)w->frames_since_opp_hit <= w->hold_frames ||
             w->hold_window_ok) &&
            (w->hold_window_ok || !w->reaction_started))
            return cur;
        return MV_ANTICIPATE_B;
    case MV_ANTICIPATE_B:
        r = anticipate(p, w, cur);
        return r;
    case MV_SWING_READY:
        if (w->zone_swing_start) {
            p->pending_interrupt = 1;
            return MV_SWING;
        }
        return cur;
    case MV_SWING:
        r = w->replan;
        if (r == 1)
            return go_replan(p, w, MV_SWING);
        if (w->rally_active && r == -1)
            return go_hold(p);
        return cur;
    case MV_APPROACH:
    case MV_APPROACH_NEAR:
        if (w->can_start_swing) {
            p->swing_flag = 0;
            return MV_SWING_READY;
        }
        if (cur == MV_APPROACH && w->zone_near) {
            p->pending_interrupt = 1;
            return MV_APPROACH_NEAR;
        }
        if (w->can_reach)
            return MV_REACH;
        if (w->replan == 1 && cur == MV_APPROACH_NEAR)
            return go_replan(p, w, cur);
        if (w->rally_active && w->replan == -1)
            return go_hold(p);
        if (out)
            out->request_search_profile = 0x208;
        return cur;
    case MV_TURN:
        /* holds the heading for a counted number of frames, then resumes */
        return p->saved_state;
    case MV_STOP:
        if (p->frames_in_state >= 4)
            return p->saved_state;
        return cur;
    case MV_REPLAN:
        if (w->candidate_stable_window)
            return cur;
        return p->saved_state;
    case MV_ALT_A:
    case MV_ALT_B:
        if (out) {
            out->speed_override_set = 1;
            out->speed_override = 1.0f;
        }
        if (w->zone_hold) {
            p->pending_interrupt = 1;
            return MV_ALT_SWING;
        }
        return cur;
    case MV_ALT_SWING:
        /* 0x886B9E60; on stay the game calls fn_8866BD00 and, when !P+0x120, fn_886A9DF0
         * (re-search with the alternate profiles +0x238/+0x248) */
        if (w->alt_swing_ok)
            return MV_RUSH;
        r = w->replan;
        if (r == 1)
            return go_replan(p, w, cur);
        if (w->rally_active && r == -1)
            return go_hold(p);
        if (out) {
            out->speed_override_set = 1;
            out->speed_override = 1.0f;
        }
        return cur;
    case MV_HOLD:
        return cur; /* re-applies the stored command every frame */
    case MV_BALL_WINDOW:
        /* 0x886B9F10: the player stands still while waiting */
        if (out)
            out->stand_still = 1;
        if (w->ctx_541e9e0a) {
            if (!w->rally_active || w->frames_to_commit >= 10 || !w->ball_window)
                return cur;
            if (w->prepared_or_rushjog)
                return go_hold(p);
            return MV_READY_A;
        }
        if (w->ctx_acfa7448) {
            /* consts+0x830 = 1.5707951 */
            if (w->replan != 0 || w->heading_error > 1.5707951f)
                return go_replan(p, w, cur);
        }
        return cur;
    case MV_CHOOSE:
        if (!w->human) {
            /* 0x886B9564: AI arg-max with (0,1) volley only when S+0xBD0, else (1,0) */
            if (w->ai_volley_pick) {
                p->pending_interrupt = 1;
                return MV_VOLLEY;
            }
            return w->select_result;
        }
        if (p->frames_in_state <= 3)
            return cur;
        if (w->human_pick_found)
            return w->select_result;
        if (!w->rally_active)
            return cur;
        if (w->shot_window_a)
            return MV_READY_B;
        if (!w->ball_window)
            return go_hold(p);
        if (w->prepared_or_rushjog)
            return go_hold(p);
        return MV_READY_A;
    case MV_VOLLEY:
        /* 0x886B997C; when !P+0x120 the game also commits PT+0x208 (fn_886A2E48) and
         * calls fn_886787D8, then fn_8866BD00 every frame */
        r = w->replan;
        if (r == 1)
            return go_replan(p, w, cur);
        if (w->rally_active && r == -1)
            return go_hold(p);
        return cur;
    case MV_READY_A:
    case MV_READY_B:
        /* 0x886B9B90 (17) and 0x886B9A14 (18) */
        if (p->side_latched) {
            int threshold = w->zone_near50 ? 1 : 20;
            if (w->frames_to_current < threshold && p->frames_in_state > 1)
                return go_hold(p);
            return cur;
        }
        if (cur == MV_READY_B) {
            if (p->frames_in_state <= 5)
                return cur;
            p->side_latched = 1;
            if (out) {
                out->side_flags_set = 1;
                out->flag_right = w->left_handed ? !w->is_left_line : w->is_left_line;
                out->flag_left = w->left_handed ? w->is_left_line : !w->is_left_line;
            }
            return cur;
        }
        if (w->samples_empty || w->frames_to_nearest >= 30)
            return cur;
        p->side_latched = 1;
        if (out) {
            out->side_flags_set = 1;
            out->flag_right = w->left_handed ? !w->sample_dz_negative : w->sample_dz_negative;
            out->flag_left = w->left_handed ? w->sample_dz_negative : !w->sample_dz_negative;
        }
        return cur;
    case MV_REACH:
        if (p->frames_in_state > 10)
            return go_replan(p, w, MV_REACH);
        return cur;
    case MV_RUSH:
    case MV_JOGJOG:
    case MV_JOG:
        if (w->can_start_swing) {
            p->swing_flag = 0;
            return MV_SWING_READY;
        }
        if (w->can_reach)
            return MV_REACH;
        if (cur == MV_JOGJOG && w->rush_ok_flag && w->jog_far_ok)
            return MV_JOG;
        if (cur == MV_RUSH && w->rush_ok_flag &&
            (w->slack_distance > w->slack_hi ||
             (w->slack_distance > w->slack_lo && w->jog_far_ok)))
            return MV_JOG;
        r = w->replan;
        if (r == 1)
            return MV_APPROACH_NEAR;
        if (w->rally_active && r == -1)
            return go_hold(p);
        return cur;
    default:
        return cur;
    }
}

int mv_update(struct mv_planner *p, const struct mv_cfg *cfg,
              const struct mv_world *w, struct mv_out *out)
{
    int hops;
    for (hops = 0; hops < cfg->max_hops; hops++) {
        int next = mv_next_state(p, cfg, w, out);
        if (next == p->state)
            break;
        p->prev_state = p->state;
        p->state = next;
        p->frames_in_state = 0;
    }
    p->frames_in_state++;
    return p->state;
}

int mv_ball_window(float player_x, float frames_to_contact, float path_offset)
{
    return fabsf(player_x) < 810.0f &&
           (frames_to_contact > 40.0f || fabsf(path_offset) > 400.0f);
}

int mv_shot_window(float player_x_local, int side_tag, float zone_distance)
{
    return player_x_local + 800.0f < 0.0f && (side_tag || zone_distance < 50.0f);
}

int mv_alt_swing_ok(int human, float stick_angle, float stick_power, int frames_left,
                    int blocked)
{
    int stick_ok = !human || (fabsf(stick_angle) > 1.5f && 0.2f - stick_power < 0.0f);
    return !blocked && frames_left < 10 && stick_ok;
}

/* ---- GE2: planner geometry and repositioning (movement-and-ai.md A.4c, repositioning.md) ---- */

static float cross2(struct mv_v2 a, struct mv_v2 b) { return a.x * b.z - a.z * b.x; }
static float dot2(struct mv_v2 a, struct mv_v2 b) { return a.x * b.x + a.z * b.z; }
static struct mv_v2 sub2(struct mv_v2 a, struct mv_v2 b) { struct mv_v2 r = {a.x - b.x, a.z - b.z}; return r; }
static struct mv_v2 norm2(struct mv_v2 a)
{
    float l = sqrtf(dot2(a, a));
    struct mv_v2 r = a;
    if (l != 0.0f) { r.x /= l; r.z /= l; }   /* vsel keeps a zero vector */
    return r;
}

int mv_line_intersect(struct mv_v2 p1, struct mv_v2 d1, struct mv_v2 p2, struct mv_v2 d2,
                      struct mv_v2 *point, float *t1, float *t2)
{
    float den = cross2(d1, d2);
    struct mv_v2 w;
    if (den == 0.0f) {
        *point = p1;
        return 0;
    }
    w = sub2(p2, p1);
    *t1 = cross2(w, d2) / den;
    *t2 = cross2(w, d1) / den;
    point->x = p1.x + *t1 * d1.x;
    point->z = p1.z + *t1 * d1.z;
    return 1;
}

int mv_replan_check(struct mv_v2 a, struct mv_v2 q, struct mv_v2 pos, struct mv_v2 pred,
                    int frames_left)
{
    float d1 = dot2(sub2(q, a), sub2(pred, pos));   /* already moving from a toward q */
    struct mv_v2 u = norm2(sub2(a, q)), n = {-u.z, u.x};
    struct mv_v2 c = sub2(pred, q);
    float along = dot2(c, u), lateral = dot2(c, n);
    int near = fabsf(lateral) - 40.0f < 0.0f;
    int ok = d1 > 0.0f ? (along < 0.0f && along > -30.0f) : (along < 30.0f && along > -20.0f);
    if (!(near && ok))
        return 0;
    return frames_left <= 10 ? 1 : -1;
}

float mv_run_angle(struct mv_v2 q, struct mv_v2 pos, struct mv_v2 velocity_ms)
{
    struct mv_v2 e = sub2(sub2(q, pos), velocity_ms);   /* cm minus m/s, as in the code */
    return fabsf(atan2f(e.z, e.x));
}

float mv_mode_slack(int frames_left, float prep, float lead)
{
    return (float)frames_left - prep - lead;
}

void mv_mover_step(float *sum, float *mean, float sample, float tau)
{
    *sum = *sum - *mean + sample;
    *mean = *sum / tau;
}

int mv_volley_or_bounce(int first_type_is_baseline, int last_type_is_baseline)
{
    return !first_type_is_baseline && last_type_is_baseline;
}

float mv_human_reach_input(float reach_speed, float best_speed, float margin)
{
    return reach_speed - (best_speed + margin) < 0.0f ? best_speed : 100.0f;
}

static int io_side(struct mv_v2 q, struct mv_v2 b0, struct mv_v2 dir, int far)
{
    struct mv_v2 zdir = {0.0f, 1.0f}, pt;
    float t1 = 0.0f, t2 = 0.0f, qz;
    mv_line_intersect(b0, dir, q, zdir, &pt, &t1, &t2);
    qz = q.z + t2;                    /* crossing of the line x = q.x (q is tag-mirrored) */
    return (far ? -qz : qz) < q.z;    /* crossing mirrored by the own tag (ts4_if_get_8865E730) */
}

int mv_inside_out(struct mv_v2 p_now, struct mv_v2 p_launch, struct mv_v2 b0, struct mv_v2 b1, int far)
{
    struct mv_v2 dir = norm2(sub2(b1, b0));
    struct mv_v2 pn = p_now, pl = p_launch;
    if (far) {                        /* fn_8865EC70 / the stored S+0xE30: x and z negated */
        pn.x = -pn.x; pn.z = -pn.z;
        pl.x = -pl.x; pl.z = -pl.z;
    }
    return io_side(pn, b0, dir, far) != io_side(pl, b0, dir, far);   /* s1 != s2 */
}

static float clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

void rp_singles_points(float opp_hit_z, struct mv_v2 *net, struct mv_v2 *baseline)
{
    float z = clampf(opp_hit_z, -600.0f, 600.0f);
    net->x = 300.0f;  net->z = z / 6.0f;          /* curve1: +-600 -> +-100 */
    baseline->x = 1300.0f; baseline->z = -z / 12.0f;  /* curve2: +-600 -> -+50 */
}

int rp_human_mode(float pos_x, float pos_z, float move_power, float stick_minus_target_rad,
                  float dist_to_net_point, int rb, int play_mode_1, int event_frames_valid,
                  int event_frames_left, int old_mode)
{
    int mode = 0, inbox, aimed, far;
    if (move_power < 0.1f || pos_x > -500.0f)
        return 0;
    inbox = pos_x < -700.0f && pos_z < 400.0f && pos_x > -1100.0f && pos_z > -400.0f;
    aimed = fabsf(stick_minus_target_rad) < 40.0f * 0.0174532924f;
    far = dist_to_net_point * dist_to_net_point > 175.0f * 175.0f;
    if (aimed && far && ((inbox && !play_mode_1) || rb))
        mode = 2;
    if (mode != old_mode && mode == 2 && event_frames_valid &&
        (unsigned)event_frames_left < 20u)
        mode = old_mode;
    return mode;
}

int rp_ai_singles_mode(float r, float volley, float baseline, int old_mode)
{
    int mode = old_mode;
    if (r > 0.0f && r < volley)
        mode = 2;
    if (volley < r && r < volley + baseline)
        mode = 1;
    return mode;
}

int rp_doubles_nearest(float d160, float d170, float d180, float d190, int old_mode)
{
    int mode = old_mode;
    if (d160 < d170 && d160 < d190 && d160 < d180) mode = 4;
    if (d170 < d160 && d170 < d190 && d170 < d180) mode = 6;
    if (d180 < d170 && d180 < d190 && d180 < d160) mode = 3;
    if (d190 < d170 && d190 < d160 && d190 < d180) mode = 5;
    return mode;
}

int rp_doubles_ai_swap(int mode, float partner_local_z, float own_local_x)
{
    int back = own_local_x < -900.0f;
    if (partner_local_z > 0.0f) {
        if (mode == 3) return 5;
        if (mode == 4) return 6;
        if (mode == 0) return back ? 5 : 6;
    } else {
        if (mode == 5) return 3;
        if (mode == 6) return 4;
        if (mode == 0) return back ? 3 : 4;
    }
    return mode;
}

int rp_ai_stop(float c2b4b4baa, float stop_moving, float c2ac5965a, float opp_frames)
{
    return (c2b4b4baa < 0.5f || stop_moving > 0.5f) && opp_frames < c2ac5965a;
}

int rp_ai_post_swing_hold(int n, int swing_running, int *stamp, int now)
{
    if (n <= 0)
        return 0;
    if (!swing_running && *stamp == -1)
        *stamp = now;
    if (*stamp == -1)
        return 1;
    if (*stamp <= 0)
        return 0;
    return now - *stamp <= n;
}

int mv_s15_volley_choice(int nearest_found, int nearest_is_baseline, int nearest_is_volley,
                         float nearest_x, float corridor, float stick_power, float stick_angle,
                         float window)
{
    int volley = 0;
    if (nearest_found) {
        if (nearest_is_baseline)
            volley = 0;
        else if (nearest_is_volley)
            volley = 1;
        else
            volley = fabsf(nearest_x) < 700.0f;          /* pool +0x82C */
    }
    if (volley && fabsf(corridor) < 225.0f)              /* pool +0x4EC */
        return 1;
    if (stick_power > 0.4f)                              /* pool +0x118 */
        return fabsf(stick_angle) < window;
    return volley;
}
