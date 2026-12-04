/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): reset of a flag/value block (eng subsystem, Q5S round 3):
 * 9 flag bytes at +0x18, 16 floats at +0x24 set to 0.0f (pooled g_ts4_event_value), 16 flag bytes at +0x64
 * and 19 flag bytes at +0xCC. Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_flagblock_clear.json.
 *
 * Each group is cleared by its own helper taking a pointer to the sub-array: the stores then keep the
 * target's group order (stores through distinct pointers keep source order, rule S1); a single body with
 * all stores, or loops, interleaves the stb/stfs runs.
 */
extern const float g_ts4_event_value;

typedef struct Ts4Flags9 { unsigned char b[9]; } Ts4Flags9;
typedef struct Ts4Floats16 { float f[16]; } Ts4Floats16;
typedef struct Ts4Flags16 { unsigned char b[16]; } Ts4Flags16;
typedef struct Ts4Flags19 { unsigned char b[19]; } Ts4Flags19;
typedef struct Ts4FlagBlock { char pad_000[0x18]; Ts4Flags9 b18; char pad_021[3]; Ts4Floats16 f24; Ts4Flags16 b64; char pad_074[0xcc - 0x74]; Ts4Flags19 bcc; } Ts4FlagBlock;
static void clear9(Ts4Flags9 *p)
{
    p->b[0] = 0;
    p->b[1] = 0;
    p->b[2] = 0;
    p->b[3] = 0;
    p->b[4] = 0;
    p->b[5] = 0;
    p->b[6] = 0;
    p->b[7] = 0;
    p->b[8] = 0;
}
static void clearf(Ts4Floats16 *p)
{
    p->f[0] = g_ts4_event_value;
    p->f[1] = g_ts4_event_value;
    p->f[2] = g_ts4_event_value;
    p->f[3] = g_ts4_event_value;
    p->f[4] = g_ts4_event_value;
    p->f[5] = g_ts4_event_value;
    p->f[6] = g_ts4_event_value;
    p->f[7] = g_ts4_event_value;
    p->f[8] = g_ts4_event_value;
    p->f[9] = g_ts4_event_value;
    p->f[10] = g_ts4_event_value;
    p->f[11] = g_ts4_event_value;
    p->f[12] = g_ts4_event_value;
    p->f[13] = g_ts4_event_value;
    p->f[14] = g_ts4_event_value;
    p->f[15] = g_ts4_event_value;
}
static void clear16(Ts4Flags16 *p)
{
    p->b[0] = 0;
    p->b[1] = 0;
    p->b[2] = 0;
    p->b[3] = 0;
    p->b[4] = 0;
    p->b[5] = 0;
    p->b[6] = 0;
    p->b[7] = 0;
    p->b[8] = 0;
    p->b[9] = 0;
    p->b[10] = 0;
    p->b[11] = 0;
    p->b[12] = 0;
    p->b[13] = 0;
    p->b[14] = 0;
    p->b[15] = 0;
}
static void clear19(Ts4Flags19 *p)
{
    p->b[0] = 0;
    p->b[1] = 0;
    p->b[2] = 0;
    p->b[3] = 0;
    p->b[4] = 0;
    p->b[5] = 0;
    p->b[6] = 0;
    p->b[7] = 0;
    p->b[8] = 0;
    p->b[9] = 0;
    p->b[10] = 0;
    p->b[11] = 0;
    p->b[12] = 0;
    p->b[13] = 0;
    p->b[14] = 0;
    p->b[15] = 0;
    p->b[16] = 0;
    p->b[17] = 0;
    p->b[18] = 0;
}
/* Swing_DLL.xex 0x88272240 */
void ts4_flagblock_clear_88272240(Ts4FlagBlock *p)
{
    clear9(&p->b18);
    clearf(&p->f24);
    clear16(&p->b64);
    clear19(&p->bcc);
}
