/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/script_family_b03.c.
 * Only the functions main did not already match are kept; callee and global
 * names follow config/54540859/symbols.txt, and the script argument helpers use
 * main's non-volatile idiom (cx31_script_a.c).
 */
typedef unsigned char ts4_u8;
typedef unsigned short ts4_u16;
typedef unsigned int ts4_u32;
typedef int ts4_s32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline __attribute__((unused))
#endif

typedef struct Val { int type; ts4_u32 reserved; union { int integer; double number; } value; ts4_u8 pad[0x28]; } Val;
typedef struct Args { ts4_u8 reserved[0x380]; Val *items; ts4_u32 count; } Args;
typedef struct Ctx { ts4_u8 reserved[0x10]; Args *args; } Ctx;
extern Val *g_ts4_default_script_value;
extern double g_ts4_script_constants[];

INL Val *arg_at(Args *a, ts4_u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}

INL double arg_number(Val *v)
{
    if (v->type == 4) {
        return v->value.number;
    } else if (v->type == 1) {
        return v->value.integer;
    }
    return g_ts4_script_constants[11];
}

extern ts4_u8 g_ts4_true_string[];
ts4_u32 ts4_script_string_equals(const void *value, const void *expected);
void *ts4_find_service(ts4_u32 id);
extern ts4_u8 *lbl_88D45954;
extern ts4_u8 *lbl_88D459C8;
extern ts4_u8 *lbl_88D459D0;
extern ts4_u8 *g_ts4_title_server;
extern ts4_u8 *g_ts4_online_context;
void ts4_if_call_seq_u32_lbl_88D45B1C_8886B520(void *object, ts4_u32 a, ts4_u32 b);
void fn_889B3790(void *object, ts4_s32 a, ts4_u32 *b);
void ts4_if_call_seq_u32_lbl_88D459D4_8886FC20(void *object, ts4_s32 a, ts4_u32 b, ts4_u32 c);
ts4_u32 fn_8899E590(void *object, ts4_u32 a, ts4_u32 b, ts4_u32 flag);
void fn_889ACC90(ts4_u32 a, ts4_u32 b, ts4_u32 c);
void fn_889AD538(ts4_u32 a, ts4_u32 b, ts4_u32 c);
void ts4_world_publish_shot_888D04D8(void *object, ts4_s32 a, float x, float y, float z, ts4_u32 one_a, ts4_u32 one_b);
void fn_889A8C00(void *object, ts4_u8 *entry, ts4_u32 kind, ts4_u32 word, ts4_u32 value, ts4_u8 flag);

/* Registered as AddAchievement. 0x887A0808-0x887A0900. */
ts4_u32 ts4_script_add_achievement_887A0808(Ctx *context)
{
    ts4_u32 a = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    double b = arg_number(arg_at(context->args, 1));
    if (lbl_88D459C8) {
        ts4_if_call_seq_u32_lbl_88D45B1C_8886B520(lbl_88D459C8, a, (ts4_u32)(b));
    }
    return 1;
}

/* Registered as TitleServer_Login. 0x88795020-0x88795134. */
ts4_u32 ts4_script_title_server_login_88795020(Ctx *context)
{
    ts4_s32 a = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    double b = arg_number(arg_at(context->args, 1));
    if (g_ts4_title_server) {
        ts4_u32 other = (ts4_u32)(b) != 0xF5BF4F97u;
        fn_889B3790(g_ts4_title_server, a, &other);
    }
    return 0;
}

/* Registered as AddRewardUnlock. 0x887AF390-0x887AF4E0. */
ts4_u32 ts4_script_add_reward_unlock_887AF390(Ctx *context)
{
    ts4_s32 a = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 b = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 c = (ts4_u32)(arg_number(arg_at(context->args, 2)));
    ts4_if_call_seq_u32_lbl_88D459D4_8886FC20(lbl_88D459D0, a, b, c);
    return 0;
}

/* Registered as TSU_SetLocalPlayerInLeaderboard. 0x88783728-0x88783870. */
ts4_u32 ts4_script_tsu_set_local_player_in_leaderboard_88783728(Ctx *context)
{
    ts4_u32 a = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 b = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 flag = ts4_script_string_equals(arg_at(context->args, 2)->pad, g_ts4_true_string);
    if (g_ts4_online_context) {
        return fn_8899E590(g_ts4_online_context, a, b, flag);
    }
    return 0;
}

/* Registered as ProChallenge_ReadStatsByRankInM... (export name truncated). 0x8878ADE0-0x8878AF5C. */
ts4_u32 ts4_script_pro_challenge_read_stats_by_rank_in_m_8878ADE0(Ctx *context)
{
    ts4_u32 a = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 b = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    double c = arg_number(arg_at(context->args, 2));
    if (ts4_find_service(0x061B4A78u)) {
        fn_889ACC90(a, b, (ts4_u32)(c));
    }
    return 0;
}

/* Registered as ProChallenge_ReadStatsByRank. 0x8878AF60-0x8878B0DC. */
ts4_u32 ts4_script_pro_challenge_read_stats_by_rank_8878AF60(Ctx *context)
{
    ts4_u32 a = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 b = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    double c = arg_number(arg_at(context->args, 2));
    if (ts4_find_service(0x061B4A78u)) {
        fn_889AD538(a, b, (ts4_u32)(c));
    }
    return 0;
}

/* Registered as MoveVertex. 0x887860F0-0x88786290. */
ts4_u32 ts4_script_move_vertex_887860F0(Ctx *context)
{
    ts4_s32 a = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    float x = (float)arg_number(arg_at(context->args, 1));
    float y = (float)arg_number(arg_at(context->args, 2));
    float z = (float)arg_number(arg_at(context->args, 3));
    ts4_world_publish_shot_888D04D8(lbl_88D45954, a, x, y, z, 1, 1);
    return 0;
}

/* Registered as TSU_ReadStatsByIdInLeaderboards. 0x8878B450-0x8878B5FC. */
ts4_u32 ts4_script_tsu_read_stats_by_id_in_leaderboards_8878B450(Ctx *context)
{
    ts4_s32 index = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 kind = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 value = (ts4_u32)(arg_number(arg_at(context->args, 2)));
    ts4_u8 *online = g_ts4_online_context;
    if (online) {
        ts4_u8 *list = *(ts4_u8 **)(online + 0x188) + 0x1C;
        if (index >= 0 && index < *(ts4_s32 *)(list + 4) && (kind == 0xF5BF4F97u || kind == 0x4DD88F5Au)) {
            ts4_u8 *entry = list + *(ts4_u32 *)list + index * 0x98;
            fn_889A8C00(online, entry, kind, *(ts4_u32 *)(entry + 0x88), value, entry[0x94]);
        }
    }
    return 0;
}
