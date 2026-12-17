/*
 * Swing animation selection reference.  See anim_select.h for the contract
 * and docs/gameplay/movement-and-animation.md for addresses and confidence.
 */
#include "anim_select.h"

#include <math.h>

/* fn_886C9F08 (V).  `want` is the node's mask: a value index becomes 1 << index and
 * AS_VALUE_NONE / AS_KEY_UNSET become mask 0. */
static uint32_t idx_mask(uint32_t index)
{
    return index < 32 ? 1u << index : 0u;
}

static int have_mask(const AsClip *c, int qtype, uint32_t *have)
{
    if (qtype < 0 || qtype >= AS_QUALIFIER_TYPES)
        return 0;
    *have = c->q[qtype];
    return 1;
}

/* equals (00bf4ffc) and match_key_mask (1ae94a04): exclusive is clip == want, otherwise every
 * wanted bit must be present.  Exclusive with want 0 means "the clip carries no value". */
static int leaf_mask(const AsClip *c, int qtype, uint32_t want, int exclusive)
{
    uint32_t have;
    if (!have_mask(c, qtype, &have))
        return 0;
    return exclusive ? have == want : (have & want) == want;
}

/* match_key (332e57c4): exclusive is clip == key.  Otherwise an unset key wants an unconstrained
 * clip, an unconstrained clip passes any set key, and else every key bit must be present. */
static int leaf_key(const AsClip *c, int qtype, uint32_t want, int exclusive)
{
    uint32_t have;
    if (!have_mask(c, qtype, &have))
        return 0;
    if (exclusive)
        return have == want;
    if (want == 0)
        return have == 0;
    return have == 0 || (have & want) == want;
}

int as_eval(const AsNode *n, const AsClip *c, const uint32_t *keys)
{
    switch (n->kind) {
    case AS_NODE_EQUALS:
        return leaf_mask(c, n->qtype, idx_mask(n->value), n->exclusive);
    case AS_NODE_MATCH_KEY:
        return leaf_key(c, n->qtype, idx_mask(keys[n->key]), n->exclusive);
    case AS_NODE_MATCH_KEY_MASK:
        return leaf_mask(c, n->qtype, keys[n->key], n->exclusive);
    case AS_NODE_ALL:
        for (int i = 0; i < n->nchildren; ++i)
            if (!as_eval(n->children[i], c, keys))
                return 0;
        return 1;
    case AS_NODE_ANY:
        for (int i = 0; i < n->nchildren; ++i)
            if (as_eval(n->children[i], c, keys))
                return 1;
        return 0;
    case AS_NODE_NOT:
        return n->nchildren > 0 && !as_eval(n->children[0], c, keys);
    }
    return 0;
}

static int key_ok(const AsClip *c, int qtype, int value)
{
    return value < 0 || leaf_key(c, qtype, idx_mask((uint32_t)value), 0);
}

int as_swing_matches(const AsClip *c, const AsSwingKeys *k)
{
    if (!(c->q[AS_Q_CATEGORY] & 1u))     /* Category value 0 = Swing */
        return 0;
    return key_ok(c, AS_Q_TIMING, k->timing) && key_ok(c, AS_Q_POWER, k->power) &&
           key_ok(c, AS_Q_CONTROL, k->control) && key_ok(c, AS_Q_MOVE_TO_NET, k->move_to_net) &&
           key_ok(c, AS_Q_POSITION_ON_COURT, k->position_on_court) &&
           key_ok(c, AS_Q_SWING_EFFECT, k->swing_effect) &&
           key_ok(c, AS_Q_SWING_TYPE, k->swing_type);
}

int as_mirror_mode(const AsClip *c, int left_handed, int reject_no_mirror)
{
    if (!left_handed)
        return 0;
    if (c->no_mirror)
        return reject_no_mirror ? -1 : 0;
    return 1;
}

static AsVec3 rot_xz(AsVec3 v, float s, float c)
{
    AsVec3 r = { v.x * c - v.z * s, v.y, v.x * s + v.z * c };
    return r;
}

float as_fit_cost(const AsFitCandidate *cd, const AsFitParams *p, AsVec3 *contact_out)
{
    /* Game form x' = x c - z s, z' = x s + z c with (s, c) = sincos(angle);
     * the game angle is -yaw in the left-positive yaw of locomotion.h (I). */
    float s = sinf(-p->facing_yaw), c = cosf(-p->facing_yaw);
    AsVec3 m = { cd->root_at_contact.x * p->scale, cd->root_at_contact.y * p->y_scale * p->scale,
                 cd->root_at_contact.z * p->scale };
    if (cd->side_matches)
        m = rot_xz(m, s, c);
    if (cd->has_offset) {
        AsVec3 o = { cd->offset.x * p->scale, cd->offset.y * p->y_scale * p->scale,
                     cd->offset.z * p->scale };
        o = rot_xz(o, s, c);
        m.x += o.x; m.y += o.y; m.z += o.z;
    }
    AsVec3 pos = { m.x + p->base.x, m.y + p->base.y, m.z + p->base.z };
    AsVec3 e = { pos.x - (p->target.x - p->ref.x), pos.y - (p->target.y - p->ref.y),
                 pos.z - (p->target.z - p->ref.z) };
    if (contact_out) {
        contact_out->x = pos.x + p->ref.x;
        contact_out->y = pos.y + p->ref.y;
        contact_out->z = pos.z + p->ref.z;
    }
    if (cd->contact_frame < p->t_min || cd->contact_frame > p->t_max)
        return -1.0f;
    if (fabsf(e.x) >= p->tol_x || fabsf(e.z) >= p->tol_z)
        return -1.0f;
    return e.x * e.x + e.y * e.y + e.z * e.z;
}

int as_fit_best(const AsFitCandidate *c, int n, const AsFitParams *p, float *best_cost)
{
    int best = -1;
    float bc = INFINITY;
    for (int i = 0; i < n; ++i) {
        float k = as_fit_cost(&c[i], p, 0);
        if (k >= 0.0f && k < bc) {
            bc = k;
            best = i;
        }
    }
    if (best_cost)
        *best_cost = bc;
    return best;
}

float as_contact_frame(const AsClip *c)
{
    return c->contact_phase < 0.0f ? -1.0f : c->contact_phase * c->frame_count;
}

void as_dive_defaults(AsDiveCfg *c)
{
    c->min_x = -600.0f;          /* pool+0x390 */
    c->a_min = 60.0f;            /* pool+0x15C */
    c->b_max = 45.0f;            /* pool+0x874 */
    c->forbidden_team_mode = 2;
}

int as_volley_spectacular(const AsDiveInputs *in, const AsDiveCfg *c)
{
    return in->pos_x > c->min_x && in->team_mode != c->forbidden_team_mode && in->ctx_flag &&
           in->has_spectacular_skill && in->timing_a > c->a_min && in->timing_b < c->b_max;
}

uint32_t as_rewards_from_props(uint32_t props, int trick_shot_bit)
{
    static const struct { int prop; uint32_t rw; } map[] = {
        { AS_PROP_SPECTACULAR, AS_RW_SPECTACULAR }, { AS_PROP_SWING_REACH, AS_RW_REACH },
        { AS_PROP_RUSHING, AS_RW_RUSHING }, { AS_PROP_POWERFUL_SHOT, AS_RW_POWERFUL },
        { AS_PROP_REFLEX_VOLLEY, AS_RW_REFLEX_VOLLEY }, { AS_PROP_SMASH, AS_RW_SMASH },
    };
    uint32_t out = 0;
    for (unsigned i = 0; i < sizeof map / sizeof map[0]; ++i)
        if (props & (1u << map[i].prop))
            out |= map[i].rw;
    if (trick_shot_bit >= 0 && trick_shot_bit < 32 && (props & (1u << trick_shot_bit)))
        out |= AS_RW_TRICK_SHOT;
    return out;
}

uint32_t as_reward_edges(uint32_t prev, uint32_t cur)
{
    return cur & ~prev;
}

int as_rushing_to_ball(float distance, float ratio, float d_min, float r_min)
{
    return distance > d_min && ratio > r_min;
}

int as_reach_allowed(const AsReachCfg *c, float contact_height, float target_distance)
{
    return contact_height >= c->h_min && contact_height <= c->h_max && target_distance >= c->min_dist;
}

/* 886D7DB8 sorts (unsigned qualifier, original position) by qualifier
 * alone. Move the indices directly, retaining the Xbox tie ordering. */
typedef struct {
    const AsClip *clips;
    int column;
} AsColumn;

static uint32_t qualifier(AsColumn col, uint16_t id)
{
    return col.clips[id].q[col.column];
}

static void adjust_heap(AsColumn col, uint16_t *ids, int top, int n, uint16_t value)
{
    int hole = top;
    while (2 * hole + 1 < n) {
        int child = 2 * hole + 1;
        if (child + 1 < n && qualifier(col, ids[child+1]) >= qualifier(col, ids[child]))
            ++child;
        ids[hole] = ids[child];
        hole = child;
    }
    while (hole > top && qualifier(col, ids[(hole-1)/2]) < qualifier(col, value)) {
        ids[hole] = ids[(hole-1)/2];
        hole = (hole-1)/2;
    }
    ids[hole] = value;
}

/* 882678F8. Median of first, middle and last. Equal keys still swap. */
static void partition_runs(AsColumn col, uint16_t *ids, int n, int depth)
{
    while (n > 16) {
        if (depth == 0) {
            for (int i = n/2; i > 0; --i)
                adjust_heap(col, ids, i-1, n, ids[i-1]);
            while (--n > 0) {
                uint16_t value = ids[n];
                ids[n] = ids[0];
                adjust_heap(col, ids, 0, n, value);
            }
            return;
        }
        --depth;
        uint32_t a = qualifier(col, ids[0]), b = qualifier(col, ids[n/2]);
        uint32_t c = qualifier(col, ids[n-1]);
        uint32_t low = a < b ? a : b, high = a < b ? b : a;
        uint32_t pivot = c < low ? low : (c > high ? high : c);
        int i = 0, j = n;
        for (;;) {
            while (qualifier(col, ids[i]) < pivot)
                ++i;
            do { --j; } while (qualifier(col, ids[j]) > pivot);
            if (i >= j)
                break;
            uint16_t tmp = ids[i];
            ids[i++] = ids[j];
            ids[j] = tmp;
        }
        partition_runs(col, ids+i, n-i, depth);
        n = i;
    }
}

static void sort_ids(AsColumn col, uint16_t *ids, int n)
{
    int depth = 0;
    for (int size = n; size > 1; size >>= 1)
        depth += 2;
    partition_runs(col, ids, n, depth);
    for (int i = 1; i < n; ++i) {
        uint16_t id = ids[i];
        int j = i;
        while (j && qualifier(col, id) < qualifier(col, ids[j-1])) {
            ids[j] = ids[j-1];
            --j;
        }
        ids[j] = id;
    }
}

/* 886D9AB8 and 886C9808. Append all siblings before descending.
 * Each child replaces its parent's clip interval with a run interval. */
static int build_level(const AsClip *clips, const int *columns, int levels,
                       uint16_t *order, AsRun *runs, int capacity, int used, AsRun *parent)
{
    AsColumn col = {clips, *columns};
    int first = parent->first, end = parent->end;
    sort_ids(col, order+first, end-first);
    parent->first = (uint16_t)used;
    while (first < end) {
        if (used >= capacity || used >= UINT16_MAX)
            return -1;
        uint32_t value = qualifier(col, order[first]);
        int next = first + 1;
        while (next < end && qualifier(col, order[next]) == value)
            ++next;
        runs[used++] = (AsRun){value, (uint16_t)first, (uint16_t)next};
        first = next;
    }
    parent->end = (uint16_t)used;
    if (levels > 1) {
        for (int i = parent->first; i < parent->end; ++i) {
            used = build_level(clips, columns+1, levels-1, order, runs, capacity, used, &runs[i]);
            if (used < 0)
                return -1;
        }
    }
    return used;
}

int as_build_index(const AsClip *clips, int count, const int *columns, int levels,
                   uint16_t *order, AsRun *runs, int capacity, int *root_end)
{
    if (count < 0 || count > UINT16_MAX || levels < 1 || levels > AS_QUALIFIER_TYPES || capacity < 0)
        return -1;
    for (int i = 0; i < levels; ++i)
        if (columns[i] < 0 || columns[i] >= AS_QUALIFIER_TYPES)
            return -1;
    for (int i = 0; i < count; ++i)
        order[i] = (uint16_t)i;
    AsRun root = {0, 0, (uint16_t)count};
    int used = build_level(clips, columns, levels, order, runs, capacity, 0, &root);
    if (used >= 0)
        *root_end = root.end;
    return used;
}

/* Swing 886CF1E0 keeps passing ranges in order at every level. Visiting
 * each subtree in that order emits the same leaves without scratch lists. */
static int query_level(const AsRun *runs, int run_count, int first, int end,
                       const uint16_t *order, int count, const uint32_t *include,
                       const uint32_t *exclude, int levels, uint16_t *out, int used)
{
    if (first > end || end > run_count)
        return -1;
    for (int i = first; i < end; ++i) {
        const AsRun *r = &runs[i];
        if (r->value && *include && !(r->value & *include))
            continue;
        if (r->value & *exclude)
            continue;
        if (levels > 1) {
            if (r->first <= i)
                return -1;
            used = query_level(runs, run_count, r->first, r->end, order, count,
                               include+1, exclude+1, levels-1, out, used);
            if (used < 0)
                return -1;
        } else {
            if (r->first > r->end || r->end > count || r->end - r->first > count - used)
                return -1;
            for (int j = r->first; j < r->end; ++j)
                out[used++] = order[j];
        }
    }
    return used;
}

int as_query_index(const AsRun *runs, int run_count, int root_end,
                   const uint16_t *order, int count, const uint32_t *include,
                   const uint32_t *exclude, int levels, uint16_t *out)
{
    if (levels < 1 || levels > AS_QUALIFIER_TYPES || count < 0 || count > UINT16_MAX ||
        root_end < 0 || run_count > UINT16_MAX)
        return -1;
    return query_level(runs, run_count, 0, root_end, order, count, include, exclude, levels, out, 0);
}

/* 886C98E8 / 886CF518. A separate callback for the global key at
 * +0x27C contributes to bit 31 even when the value list is empty. */
int as_update_masks(const AsMaskLevel *input, int levels, uint32_t *cache)
{
    if (levels < 0 || levels > AS_QUALIFIER_TYPES)
        return -1;
    for (int i = 0; i < levels; ++i)
        if (input[i].count < 0 || (input[i].count && !input[i].values))
            return -1;
    int changed = 0;
    for (int i = 0; i < levels; ++i) {
        uint32_t yes = input[i].special.include ? 0x80000000u : 0;
        uint32_t no = input[i].special.exclude ? 0x80000000u : 0;
        for (int j = 0; j < input[i].count && j < 32; ++j) {
            if (input[i].values[j].include)
                yes |= 1u << j;
            if (input[i].values[j].exclude)
                no |= 1u << j;
        }
        if (cache[i] != yes || cache[i+levels] != no)
            changed = 1;
        cache[i] = yes;
        cache[i+levels] = no;
    }
    return changed;
}
