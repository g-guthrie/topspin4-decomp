/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/script_family_e01.c.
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
typedef __int64 ts4_s64;
#else
#define INL static inline __attribute__((unused))
typedef long long ts4_s64;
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

extern ts4_u8 *g_ts4_session_state;
extern ts4_u8 *lbl_88D459D0;
ts4_u8 *fn_882156B8(void *object, ts4_u32 event_id);
void ts4_guarded_update_88151560(void *object, void *event);
void fn_888EBC48(ts4_s32 a, ts4_s32 b, ts4_u32 c, ts4_u32 d);
void fn_888EBF10(ts4_s32 a, ts4_s32 b, ts4_u32 c, ts4_u32 d, ts4_s32 e);
void fn_8886A0A0(void *object, ts4_s32 a, ts4_u32 b, ts4_u32 c, ts4_s32 d, ts4_s32 e, ts4_s32 f);

/* Registered as OpenHudGamercardInSessionList. 0x88788A48-0x88788B78. A2(0) N S32, A2(1) N S32 index,
 * 64-bit word from the session_state table (stride 0x48, +0x40), event post R=0. */
ts4_u32 ts4_script_open_hud_gamercard_in_session_list_88788A48(Ctx *context)
{
    ts4_s32 value = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_s32 index = (ts4_s32)(arg_number(arg_at(context->args, 1)));
    if (index != -1) {
        ts4_u8 *state = g_ts4_session_state;
        ts4_s64 word = *(ts4_s64 *)(*(ts4_u8 **)(state + 0x50) + index * 0x48 + 0x40);
        ts4_u8 *event = fn_882156B8(state, 0x77A62561u);
        ts4_u8 *data = *(ts4_u8 **)(event + 8);
        *(ts4_s32 *)(data + 0x14) = value;
        *(ts4_s64 *)(data + 0x18) = word;
        ts4_guarded_update_88151560(state, event);
    }
    return 0;
}

/* Registered as TopOutfit_SaveClothType. 0x88796CD8-0x88796E80. A2(0..1) N S32, A2(2..3) N U, call R=0. */
ts4_u32 ts4_script_top_outfit_save_cloth_type_88796CD8(Ctx *context)
{
    ts4_s32 a = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_s32 b = (ts4_s32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 c = (ts4_u32)(arg_number(arg_at(context->args, 2)));
    ts4_u32 d = (ts4_u32)(arg_number(arg_at(context->args, 3)));
    fn_888EBC48(a, b, c, d);
    return 0;
}

/* Registered as SportsGear_SavePresetInDnaOutfit. 0x88796E80-0x88797088. A2(0..1) N S32, A2(2..3) N U, A2(4) N S32, call R=0. */
ts4_u32 ts4_script_sports_gear_save_preset_in_dna_outfit_88796E80(Ctx *context)
{
    ts4_s32 a = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_s32 b = (ts4_s32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 c = (ts4_u32)(arg_number(arg_at(context->args, 2)));
    ts4_u32 d = (ts4_u32)(arg_number(arg_at(context->args, 3)));
    ts4_s32 e = (ts4_s32)(arg_number(arg_at(context->args, 4)));
    fn_888EBF10(a, b, c, d, e);
    return 0;
}

/* Registered as AddRewardQuantity. 0x88798708-0x88798978. A2(0) N S32, A2(1..2) N U, A2(3..5) N S32, call(G, ...) R=0. */
ts4_u32 ts4_script_add_reward_quantity_88798708(Ctx *context)
{
    ts4_s32 a = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 b = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    ts4_u32 c = (ts4_u32)(arg_number(arg_at(context->args, 2)));
    ts4_s32 d = (ts4_s32)(arg_number(arg_at(context->args, 3)));
    ts4_s32 e = (ts4_s32)(arg_number(arg_at(context->args, 4)));
    ts4_s32 f = (ts4_s32)(arg_number(arg_at(context->args, 5)));
    fn_8886A0A0(lbl_88D459D0, a, b, c, d, e, f);
    return 0;
}
