/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/remaining_20261025/group-13-8878AC40/drafts/9967389519eb17b94a4256667f28d1a5dc254bf2201d0e21a9b6404067fb4077.c.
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

void *ts4_find_service(ts4_u32 id);
typedef struct ts4_l_player { ts4_u32 reserved; ts4_s32 player_index; } ts4_l_player;
typedef struct ts4_l_player_list { ts4_u32 reserved; ts4_l_player **begin; ts4_l_player **end; } ts4_l_player_list;
typedef struct ts4_l_online_state { ts4_u8 reserved[0x1C]; ts4_l_player_list *players; } ts4_l_online_state;
extern ts4_l_online_state *g_ts4_online_state;
void fn_889AD2A0(ts4_u32 board, ts4_l_player *player, ts4_u32 count);

/* Registered as ProChallenge_ReadStatsAroundUser. 0x8878AC40-0x8878ADE0. */
ts4_u32 ts4_script_pro_challenge_read_stats_around_user_8878AC40(Ctx *context)
{
    ts4_u32 board = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    ts4_s32 player_index = (ts4_s32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 count = (ts4_u32)(arg_number(arg_at(context->args, 2)));
    if (ts4_find_service(0x061B4A78u)) {
        ts4_l_player **current;
        ts4_l_player **end;
        end = g_ts4_online_state->players->end;
        current = g_ts4_online_state->players->begin;
        while (current != end) {
            ts4_l_player *player = *current;
            if (player_index == player->player_index) {
                fn_889AD2A0(board, player, count);
                break;
            }
            ++current;
        }
    }
    return 0;
}
