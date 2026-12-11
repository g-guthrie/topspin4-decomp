/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/script_family_d01.c.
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
extern ts4_u8 *lbl_88D459E0;
extern ts4_u8 *lbl_88D459D4;
extern ts4_u8 *lbl_88D45B0C;
extern ts4_u8 *lbl_88D45B1C;
extern ts4_u8 *lbl_88D45A0C;
extern ts4_u32 lbl_88C6C8FC;
void ts4_if_get_u32_off1c_88656900(void *object, ts4_u32 kind, ts4_s32 value);
ts4_u32 *ts4_member_state_word_88838BB8(ts4_u32 *result, void *owner, ts4_s32 value);
ts4_s32 ts4_member_field_get_or0_888389C0(void *owner, ts4_s32 value);
void ts4_loop_call_seq_u32_off30_8886B150(void *owner, ts4_u32 key, ts4_u32 flag);
void ts4_own2_reset_88865708(void *owner);
ts4_u8 *ts4_pad_record_find_88614938(void *manager, ts4_s32 key);
ts4_u32 ts4_pad_is_guest_888CDF68(ts4_s32 value);
void ts4_rules_pad_mgr_select_8886BB78(void *owner, ts4_s32 value);
ts4_u32 ts4_range_has_887E97E8(void *queue, void *kind, ts4_s32 player, ts4_u32 zero);
void ts4_range_remove_887E98F0(void *queue, void *kind, ts4_s32 player, ts4_u32 zero);
ts4_u32 ts4_range_has_either_887E9860(void *queue, void *kind, ts4_s32 player, ts4_u32 zero);
ts4_u8 *ts4_if_call_seq_u32_lbl_88D45B38_88215110(ts4_s32 player);
void ts4_action_queue_add_887EA280(void *queue, void *request, ts4_u32 zero);

/* Registered as SavingNewCreatedPlayer. 0x8877C198-0x8877C29C. A2(0) N S32, guarded calls. R=0. */
ts4_u32 ts4_script_saving_new_created_player_8877C198(Ctx *context)
{
    ts4_s32 player = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u8 *object = lbl_88D45B0C;
    if (object) {
        ts4_u8 *owner;
        ts4_u32 result[4];
        ts4_if_get_u32_off1c_88656900(object, 0, player);
        owner = lbl_88D459E0;
        if (*ts4_member_state_word_88838BB8(result, owner, player) != 0xF5BF4F97u) {
            ts4_if_get_u32_off1c_88656900(object, 1, player);
        }
        if (ts4_member_field_get_or0_888389C0(owner, player) > 0) {
            ts4_if_get_u32_off1c_88656900(object, 3, player);
        }
    }
    return 0;
}

/* Registered as InitializeUnlockList. 0x887A0900-0x887A0A18. A2(0) N S32; record test; calls. R=0. */
ts4_u32 ts4_script_initialize_unlock_list_887A0900(Ctx *context)
{
    ts4_s32 player = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u8 *record;
    ts4_loop_call_seq_u32_off30_8886B150(lbl_88D459D4, 0x0355373Du, 1);
    ts4_own2_reset_88865708(lbl_88D459D4);
    record = ts4_pad_record_find_88614938(*(void **)(lbl_88D45B1C + 0x234), player);
    if (record != 0 && record[0x1A] != 0 && (ts4_u8)ts4_pad_is_guest_888CDF68(player) == 0) {
        ts4_rules_pad_mgr_select_8886BB78(lbl_88D459D4, player + 1);
        ts4_loop_call_seq_u32_off30_8886B150(lbl_88D459D4, 0x0355373Du, 0);
    }
    return 0;
}

/* Swing_DLL.xex 0x88789C50-0x88789D84. */
ts4_u32 ts4_script_dlc_discovery_user_88789C50(Ctx *context)
{
    ts4_s32 player = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 flag = ts4_script_string_equals(arg_at(context->args, 1)->pad, g_ts4_true_string);
    void *queue = lbl_88D45A0C;
    ts4_u32 result = 1;
    if ((ts4_u8)ts4_range_has_887E97E8(queue, &lbl_88C6C8FC, player, 0) == 1) {
        ts4_range_remove_887E98F0(queue, &lbl_88C6C8FC, player, 0);
        result = 0;
    } else if ((ts4_u8)ts4_range_has_either_887E9860(queue, &lbl_88C6C8FC, player, 0) == 0) {
        ts4_u8 *request = ts4_if_call_seq_u32_lbl_88D45B38_88215110(player);
        request[0x20] = (ts4_u8)flag;
        ts4_action_queue_add_887EA280(queue, request, 0);
    }
    return result;
}
