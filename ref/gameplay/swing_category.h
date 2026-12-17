/*
 * Swing-category rule lists: how the game writes AnimationSelection.SwingSelection.SwingCategory
 * (PlayerState S+0x360) before it asks the animation system for a swing clip.  Agent G6b.
 *
 * Code (Swing_DLL.dll, V = read instruction by instruction):
 *   fn_886B0250  mode: Normal when the call is a normal request, else AutoSwingGood when
 *                TimingState.0eaa0333 (S+0xD10) or SlowDown (S+0x7CC) > 0.5, else AutoSwingBad
 *   fn_886B01A8  class list from the swing class key S+0x35C (written by fn_886872A0)
 *   fn_886AFDF8  walks the rows: the first row whose condition holds is written to S+0x360 and the
 *                clip query runs; on "no clip" the row's AltValue is tried; the walk stops at the
 *                first row whose query started a clip
 *   fn_88697E98  the condition switch (one case per condition crc32)
 *   fn_886AC7E0  the clip query loops SwingPreferenceLevel 8, 7, ..., 3 (S+0x380) and keeps the
 *                first level that starts a clip
 * Data: Settings.bin PlayerTuning SwingSelectionCategory (data/gameplay/shot_tree.yaml
 * swing_category_rules).  Docs: docs/gameplay/controls-and-shot-selection.md s17.
 */
#ifndef TS4_SWING_CATEGORY_H
#define TS4_SWING_CATEGORY_H

#include <stdint.h>

/* condition crc32s (names recovered by dictionary search, see the doc) */
#define SC_COND_NONE                 0xDFA2AFF1u
#define SC_COND_FATALITY             0xC78C8F06u
#define SC_COND_GO_TO_NET            0x7E522D55u
#define SC_COND_IS_PERFECT           0x07F0DF25u
#define SC_COND_REACH_SLOW           0x693616C3u /* name unknown: min speed > PT+0x1B0 */
#define SC_COND_REACH_FAST           0x60D5B606u /* name unknown: min speed > PT+0x1B4 */
#define SC_COND_GOOD_REACH           0xDE050FD0u /* name unknown */
#define SC_COND_BAD_REACH            0x42864090u /* name unknown */
#define SC_COND_BAD_TIMING           0xD00AC582u
#define SC_COND_LATE_MANUAL          0x4041760Au /* name unknown, unused by the shipped lists */
#define SC_COND_IS_FAST_BALL         0xFE98362Eu
#define SC_COND_DROP_SHOT            0x990377A5u
#define SC_COND_VOLLEY_FORWARD       0x7D633A62u
#define SC_COND_GOOD_VOLLEY_RELEASE  0x28D4D485u
#define SC_COND_BAD_VOLLEY_RELEASE   0xDE102FECu
#define SC_COND_VOLLEY_SPECTACULAR   0x1DE220E2u
#define SC_COND_INSIDE_OUT           0xBD8EA388u
#define SC_COND_SKILL_REQUIRED       0xC42EF3FEu

#define SC_SHOT_SLICE     0xFC6F57A1u /* crc32("Slice") */
#define SC_SHOT_DROP_SHOT 0x990377A5u /* crc32("DropShot") */
#define SC_SHOT_TOPSPIN   0xD9FA1B37u /* crc32("TopSpin") */

/* Everything fn_88697E98 reads.  S = PlayerState, PT = PlayerTuning, ctx = player context. */
typedef struct {
    int is_human;                /* ctx+0x10 */
    int sticky_rb;               /* PC+0x3D: InputState.ReqVolleyRepos (RB) seen during the request */
    int in_net_zone;             /* fn_8866B6E0: |z| < PT+0x6F0 (300 cm) */
    int ai_net_request;          /* S+0x4E0 (written only by the AI serve/command block) */
    float power;                 /* S+0xE00 charge value 0..1 */
    float perfect_eval;          /* S+0x7D4 PerfectShotEvaluation */
    float volley_release;        /* S+0x7B8 (7e28dbc0.b928d859) */
    float slow_down;             /* S+0x7CC SlowDown */
    float manual_timing;         /* S+0x544 ShotContext.ManualShotTiming */
    float timing_value;          /* S+0xD08 TimingState.TimingValue */
    float min_speed_left;        /* S+0xA5C LeftLine MinSpeed (m/s needed to reach) */
    float min_speed_right;       /* S+0xABC RightLine MinSpeed */
    int volley_spectacular;      /* S+0x388 */
    int is_fast_ball;            /* S+0x5DD Context.IsFastBall */
    int is_baseline_fast_ball;   /* S+0x5DF */
    int is_inside_out;           /* S+0x5DB Context.IsInsideOut */
    uint32_t shot_id;            /* ctx+0x3C latched stroke id */
    float local_x;               /* S+0x8E0 LocalPosition[0] */
    int team_mode_2;             /* ctx->+0x4C->+0x2C == 2 */
    int skill_ok;                /* fn_8868F0D8(SkillId) for SkillRequired rows */
    int flag_bd2;                /* S+0xBD2 */
    int point_ended;             /* match phase +0x318 == 0x85E3E155 */
    int clip_locked;             /* S+0xFBC */
} ScInputs;

typedef struct { int window, limit; } ScClipWindow;

/* Tuning read by the conditions (PlayerTuning, shipped values in shot_tree.yaml). */
typedef struct {
    float min_speed_reach;       /* PT+0x1B0 = 3.5 */
    float min_speed_bad;         /* PT+0x1B4 = 4.5 */
    float late_timing;           /* PT+0x5BC = 0.1 */
    float window_hi;             /* PT+0x5C4 = 0.1 */
    float window_lo;             /* PT+0x5C8 = -0.3 */
    float fatality_power;        /* code constant lbl_880D0934 = 0.15 */
    ScClipWindow ordinary, inside_out, bd2; /* PT+0x6D0, +0x6D8, +0x6E0 */
} ScTuning;

void sc_default_tuning(ScTuning *t);

/* fn_88697E98: 1 when the condition holds.  Unknown hashes give 0. */
int sc_condition(uint32_t cond, const ScInputs *in, const ScTuning *t);

/* fn_886B0250: 0 Normal, 1 AutoSwingGood, 2 AutoSwingBad. */
int sc_mode(int autoswing_call, int timing_state_d10, float slow_down);

/* fn_886872A0 (S+0x35C) + fn_886B01A8: class list index 0..5 =
 * FlatPower, FlatFinesse, Slice, VolleyStandard, VolleyPower, Smash. */
int sc_class(int is_volley, int is_smash, uint32_t shot_id, int require_finesse);

typedef struct {
    uint32_t value, alt, cond, skill_id;
    uint8_t easy_autoswing;
} ScRow;

/* A binding resolves one qualifier column to a gameplay output word.
 * values must cover every bit used by that column in the clip bank. */
typedef struct {
    uint32_t column;
    const uint32_t *values;
    uint32_t *output;
} ScClipBinding;

typedef struct {
    const ScClipBinding *bindings;
    uint32_t count;
    uint32_t mode_column;
    uint32_t masks[3]; /* +0x98, +0x9C, +0xA0 in priority order */
    uint8_t any, a, b, c; /* state +0x440..+0x443 */
} ScClipFlags;

/* fn_886CE700. Supply the selected slot's row of qualifier words. */
void sc_resolve_clip_flags(ScClipFlags *flags, const uint32_t *row);

/* Resolved animation rows for the transition filter (Swing 886C5A08).
 * Rows and columns index the dense matrix, whose cells index rules or -1.
 * A negative linked_row denotes an absent +0x34 link. */
typedef struct {
    int row, linked_row, linked_count, next_row;
    uint16_t next_event;
    uint8_t split, event;
} ScEventSource;

typedef struct {
    uint32_t tag;
    uint8_t source, destination;
} ScEventRule;

int sc_transition_allowed(const ScEventSource *from, int column, uint16_t event,
                          const int16_t *matrix, int rows, int stride,
                          const ScEventRule *rules, int rule_count);

typedef struct { float low[4], high[4]; } ScBox;

typedef struct {
    float weight, start, end, curve_weight;
    uint32_t tag;
    uint16_t contact;
} ScLayer;

/* Stack entries may alias. Return the selected index or -1. */
int sc_layer_index(const ScLayer *const *stack, int count, float now, int window_only);
/* Emit indices newest first through the first occurrence of the selected
 * pointer. Supply count slots. No selection returns zero. */
int sc_layer_walk(const ScLayer *const *stack, int count, int selected, int *indices);
float sc_layer_weight(const ScLayer *layer, float fallback);
int sc_idle_before(const ScLayer *layer, float now, float delay);

typedef struct {
    uint8_t fc0, fc1;
    int32_t value_3bc;
} ScIdleFlags;

/* 886A49C4: after the receiver timing update. Failed gates preserve state. */
void sc_idle_flags(ScIdleFlags *flags, const ScLayer *layer, float now, float delay,
                   uint8_t blocked, float local_x, float receiver_c6c, uint32_t side);


/* Resolved 48-byte layer records, with 64 XYZW samples per track.
 * Times are finite, nonnegative and sorted. */
typedef struct {
    const float *times;
    int count;
    const float (*points)[4];
} ScMotionLayer;

typedef struct {
    uint32_t id;
    float range[2], time[2];
    uint8_t layer, event, row, flags;
} ScMotionKey;

/* Clip and compact keys in place, producing world-space segments and grid
 * boxes in matching order. Supply at least one layer and count outputs. */
int sc_motion_keys(ScMotionKey *keys, int count, const ScMotionLayer *layers,
                   int layer_count, const float origin[3], int32_t frame,
                   float (*segments)[2][4], ScBox *boxes);

typedef struct {
    const float (*points)[4]; /* XYZW, W is time */
    int count;
} ScStrip;

typedef struct {
    int enabled, count; /* absent list = 1 default sample, empty list = 0 */
    const float (*motion)[2][4];
} ScContactEvent;

typedef struct {
    float contact[4], contact_scale[4], motion_scale[4];
    float down, up;
    int mirror, first_strip;
} ScContactInput;

typedef struct {
    int event, sample;
    float segment[2][4], offsets[2][4];
    ScBox box;
} ScContactSlot;

typedef struct { int16_t begin, end; } ScGridRange;

/* A negative begin denotes an uncached clip. NULL input denotes a missing
 * contact. Return updated slot count or -1 if space runs out. */
int sc_contact_slots(const ScContactInput *in, const ScStrip *strips, int strip_count,
                     const ScContactEvent *events, int event_count,
                     ScContactSlot *out, int capacity, int used, ScGridRange *range);

typedef struct { int column; uint16_t event; } ScGridTarget;

typedef struct {
    const ScBox *boxes;
    const ScGridTarget *targets;
    int count;
    const int16_t *matrix;
    int rows, stride;
    const ScEventRule *rules;
    int rule_count;
} ScClipGrid;

enum { SC_GRID_LIMIT = 256 };

/* One key at a time. Ranges are half-open, in channel ID order.
 * Output slots retain duplicates and index the grid's target table. */
int sc_collect_slots(const ScClipGrid *grid, const ScGridRange *ranges, int count,
                     const ScEventSource *from, const ScBox *key, const float margin[4],
                     int32_t now, uint32_t mode, uint16_t out[SC_GRID_LIMIT]);

/* Results of the geometric tests in the two candidate evaluators.
 * segment[0] is the key blend and segment[1] the second parameter.
 * Each interval is {low, high} after trimming to the overlap. */
typedef struct {
    uint16_t key, slot;
    int accepted, trimmed;
    float score[4], segment[2], interval[2][2];
    float frame_base, frame_delta;
} ScFit;

/* Segment pairs, XYZ plus time. Limits are per comparison lane. */
typedef struct {
    float a[2][4], b[2][4], offsets[2][4];
    float max_x[4], min_x[4], max_z[4], min_z[4];
} ScSweep;

/* Preserve caller's key, slot, intervals and frame_base. */
void sc_sweep_fit(unsigned mode, const ScSweep *in, ScFit *fit);
void sc_untrimmed_fit(unsigned mode, const ScSweep *in, ScFit *fit);

/* Resolved range rows: key and slot each hold two pairs of endpoints.
 * A null row corresponds to the missing (-1) table offset. */
typedef struct {
    float key_range[2];
    const float *key_row, *slot_row;
    int mirror_z;
} ScClipRanges;

/* Evaluate one resolved candidate. Input offsets are absolute endpoints. */
void sc_fit_candidate(unsigned mode, const ScSweep *source,
                      const ScClipRanges *ranges, ScFit *fit);


typedef struct {
    uint16_t key, slot;
    float blend, second, playback;
    uint8_t valid;
} ScRankedClip;

/* fn_886D9958 after collection. Mode 0 minimizes and mode 1 maximizes.
 * Return the winning input index, or -1. Only valid is cleared on a miss. */
int sc_rank_clips(unsigned mode, const ScFit *fits, int count, ScRankedClip *winner);

/* Post-search input from fn_886D9958, resolved for the requested channel.
 * key_lo/hi and blend determine the event delay. playback is a separate
 * frame. slot_id is the first word of the selected 12-byte slot record. */
typedef struct {
    int enabled, valid;
    float key_lo, key_hi, blend, base, playback;
    int slot_id;
    float angle_left, angle_right;
    const uint32_t *qualifiers; /* selected row, e.g. AsClip.q */
} ScClipCandidate;

typedef struct {
    int previous_frame, last_frame; /* animation state +0x404 and +0x400 */
    int channel, published_frame, dirty, selected_slot;
    float angle_left, angle_right;
    ScClipFlags *flags; /* optional output bindings and mode state */
} ScClipPlayback;

/* Swing 886C5998 samples the resolved key even outside the unit interval. */
float sc_clip_event_delay(const ScClipCandidate *clip);

/* fn_886DAA48 and fn_886CEA10, for finite in-range animation frames.
 * Return the query result. With suppress_start set, even a zero result
 * does not publish a frame. Provide both flags and qualifiers to resolve outputs. */
int sc_clip_decide(const ScClipCandidate *clip, int automatic, int window,
                   int suppress_start, ScClipPlayback *playback);

/* Clip query: returns 0 when a clip was started, -1 when none matches, >0 = frames until the
 * racket event of the best clip (autoswing query only).  `category` is S+0x360, `level` S+0x380. */
typedef int (*ScQuery)(void *user, uint32_t category, uint32_t level, int autoswing, int frames);

/* fn_886AC7E0: try the preference levels in order. */
int sc_query_levels(ScQuery q, void *user, uint32_t category, const uint32_t *levels, int nlevels,
                    int autoswing, int frames);

typedef struct {
    uint32_t category;           /* final S+0x360 */
    int found;                   /* some query returned >= 0 (PC+0x40 reset) */
    int started;                 /* the last query started a clip */
    int autoswing_due;           /* PC+0x59C set: an autoswing clip is due within the limit */
    int row;                     /* index of the last row tried, -1 if none */
} ScResult;

/* fn_8866D930. receiver_kind is the movement state of the registered
 * Receiver component. Both the swing and movement decisions use this gate. */
int sc_rally_active(uint32_t mode, int32_t deadline, int32_t now, int receiver_kind);

typedef struct {
    int rally_active;
    int frames_since_launch;
    float reaction_time;
    int timing_base_frame;  /* S+0xD04 */
    uint32_t no_clip_frames; /* controller +0x40 */
    int autoswung;           /* controller +0x59C */
    uint32_t preference;     /* S+0x380, last attempted level */
    uint8_t player_8c, partner_8c; /* bytes on each player's +0x80 object */
} ScWalkFrame;

/* fn_886AFDF8 including entry gates and controller writes. Supply the first
 * four fields each tick and retain the remaining fields between calls. */
ScResult sc_walk_step(ScWalkFrame *frame, const ScRow *rows, int nrows,
                      const ScInputs *in, const ScTuning *t, int autoswing_call,
                      int latched, ScQuery q, void *user,
                      const uint32_t *levels, int nlevels);

/* Row loop only.  latched = PC+0x58D, autoswung = PC+0x59C on entry.  window/limit: the AutoSwing
 * frame pair chosen by IsInsideOut / S+0xBD2 (PT+0x6D0..0x6E4: 5/8, 10/20, 15/20). */
ScResult sc_walk(const ScRow *rows, int nrows, const ScInputs *in, const ScTuning *t,
                 int autoswing_call, int latched, int autoswung, int window, int limit,
                 ScQuery q, void *user, const uint32_t *levels, int nlevels);

/* ------------------------------------------------------------------------------------------------
 * G8: request modes, automatic swings, fast-ball flags, AI release and the charge
 * (docs/gameplay/controls-and-shot-selection.md s18).  C = read from code, D = data, I = inferred.
 * ---------------------------------------------------------------------------------------------- */

/* Which walk a request runs (fn_886B3CF8 states, C).  The AI always runs the Normal walk from its
 * release; a human runs it after a release before any clip started (state 0xF6EB6636), and the
 * autoswing walk (fn_886B0380 -> fn_886B0250(ctrl, 1)) while the button is held or for a
 * synthesized auto swing.  Returns the autoswing_call argument of sc_mode / sc_walk. */
int sc_request_autoswing_call(int is_ai, int released_before_clip);

/* fn_886B0380: TimingState S+0xD10 = (volley ? AutoVolleySwing S+0x7B4 : AutoSwing S+0x7B0) > 0.5. */
int sc_timing_state_d10(int is_volley, float auto_swing, float auto_volley_swing);

/* Evaluation graphs (Expressions.bin, D).  frames = S+0xCF0 (frames from the opponent's launch to
 * the ball reaching the player, filled by fn_88661B60), depth = S+0xCF4 (cm), hand/ret = ratings 0..1. */
float sc_eval_auto_swing(float frames, float min_segment_speed);       /* graph 179 -> S+0x7B0 */
float sc_eval_auto_volley_swing(float frames, float hand);              /* graph 174 -> S+0x7B4 */
float sc_eval_fast_net(float frames, float depth, float hand);          /* graph 175 -> S+0x7BC */
float sc_eval_fast_baseline(float depth, float hand);                   /* graph 176 -> S+0x7C0 */
float sc_eval_fast_return(float depth, float ret);                      /* graph 177 -> S+0x7C4 */
float sc_eval_perfect_shot(float manual_timing);                        /* graph 168 -> S+0x7D4 */

/* Planner_Reset fn_886BA768 fast-ball flags (C).  frames = frames to the ball sample nearest the
 * player, abs_dz = |dz| cm, y = that sample's height.  Returns 0 none, 1 IsFastBall S+0x5DD (return
 * of serve), 2 S+0x5DE (player nearer the net), 3 IsBaselineFastBall S+0x5DF. */
enum { SC_FAST_NONE = 0, SC_FAST_RETURN = 1, SC_FAST_NET = 2, SC_FAST_BASELINE = 3 };
int sc_fast_ball(int is_return_of_serve, int nearer_net, int frames, float abs_dz, float y);

/* Synthesized auto swing in state 0x93E5E96D (C): with no button, the request still enters the
 * waiting state (Raise on the Flat ShotTriggers entries, charge stays 0) when ctrl+0x38 > 0 and */
int sc_synth_auto_swing(int fast_kind, int is_volley, int team_mode_2, float eval_return_7c4,
                        float eval_baseline_7c0, float eval_net_7bc);

/* fn_8866B5B8: the human autoswing walk may run this frame (C).  timing_value = S+0xD08 (PT+0x5C0 = -1
 * is 40 frames before the ball), ball_past = prediction snapshot pred+0x5E0 in front of the player (I). */
int sc_autoswing_gate(float timing_value, int ball_past, int is_smash, int is_volley, int fast_kind);

/* The 12-frame auto-commit (vtbl +0x34, PT+0x740, C): contact_frame - now <= 12. */
int sc_auto_commit(int frames_to_contact);

/* AI release fn_886AE0E8 (C).  Fatality first at difficulty levels 3-5 (aitrig+0xA8 = S+0x3F0 from
 * graph 139/140, D); otherwise it releases when the best probed category is due in [0, limit). */
int sc_ai_fatality_first(int difficulty);
int sc_ai_release_limit(int fast_ball, int bd2);   /* 20 for fast balls, else PT+0x6F4 18 (+10 with S+0xBD2) */
int sc_ai_release(int min_frames, int limit);

/* Charge (fn_8869D720, C + D): power = curve cfg+0x8FC (frames / 60), keys [0..1.25 -> 0..1];
 * the InstantRocket curve cfg+0x914 has the same keys.  Tier: 0 Finesse < 0.15 <= 1 Medium < 0.7 <= 2 Powerful. */
float sc_charge_power(int hold_frames);
int sc_power_tier(float power);

#endif
