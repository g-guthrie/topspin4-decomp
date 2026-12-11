/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/remaining_20261025/group-14-8877E1B8/drafts/script_family_b05.c.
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
typedef struct ts4_l_player { ts4_u32 reserved; ts4_s32 player_index; } ts4_l_player;
typedef struct ts4_l_player_list { ts4_u32 reserved; ts4_l_player **begin; ts4_l_player **end; } ts4_l_player_list;
typedef struct ts4_l_online_state { ts4_u8 reserved[0x1C]; ts4_l_player_list *players; } ts4_l_online_state;
extern ts4_l_online_state *g_ts4_online_state;
typedef ts4_u32 (*ts4_b05_player_slot_fn)(void *object, ts4_u32 value, ts4_u32 flag);

/* Registered as TCR_IsUserPrivilegeSet. 0x8877E1B8-0x8877E330. */
ts4_u32 ts4_script_tcr_is_user_privilege_set_8877E1B8(Ctx *context)
{
    ts4_s32 player_index = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 privilege = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 flag = ts4_script_string_equals(arg_at(context->args, 2)->pad, g_ts4_true_string);
    ts4_l_player **current;
    ts4_l_player **end;
    end = g_ts4_online_state->players->end;
    current = g_ts4_online_state->players->begin;
    while (current != end) {
        ts4_l_player *player = *current;
        if (player_index == player->player_index) {
            ts4_b05_player_slot_fn *dispatch = *(ts4_b05_player_slot_fn **)player;
            return dispatch[0x1C / sizeof(ts4_b05_player_slot_fn)](player, privilege, flag);
        }
        ++current;
    }
    return 0;
}
