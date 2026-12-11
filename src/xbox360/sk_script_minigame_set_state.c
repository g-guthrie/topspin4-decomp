/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/remaining_20261025/group-11-887A86F0/drafts/script_family_g01.c.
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

void *ts4_find_service(ts4_u32 service_id);
extern ts4_u32 lbl_88C6C470;
extern ts4_u32 lbl_88C6C474;
extern ts4_u32 lbl_88C6C47C;
extern ts4_u32 lbl_88C6C480;
extern ts4_u32 lbl_88C6C484;
extern ts4_u32 lbl_88C6C488;
extern ts4_u32 lbl_88C6C494;
extern ts4_u32 lbl_88C6B920;
void ts4_hash_service_889032F8(void *service);
void ts4_hash_service_named_888E33F0(void *service);
void ts4_if_call_seq_u32_off40_88903278(void *service);
void ts4_call_seq_u32_off44_88903230(void *service);
void fn_88901010(void *object, ts4_u32 value);
void ts4_loop_call_seq_u32_off50_88903190(void *service);
void ts4_call_seq_u32_off44_88903120(void *service);

/* Registered as Minigame_SetState. 0x887A86F0-0x887A8894. A2(0) N U, service lookup, compare chain on state globals, R=0. */
ts4_u32 ts4_script_minigame_set_state_887A86F0(Ctx *context)
{
    ts4_u32 state = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    ts4_u8 *service = ts4_find_service(0x585B1D0Au);
    if (state == lbl_88C6C470) {
        ts4_hash_service_889032F8(service);
    } else if (state == lbl_88C6C474) {
        ts4_hash_service_named_888E33F0(service);
    } else if (state == lbl_88C6C47C) {
        ts4_if_call_seq_u32_off40_88903278(service);
    } else if (state == lbl_88C6C480) {
        ts4_call_seq_u32_off44_88903230(service);
    } else if (state == lbl_88C6C484) {
        ts4_u8 *object = *(ts4_u8 **)(service + 0x44);
        fn_88901010(object, lbl_88C6B920);
        *(ts4_u32 *)(object + 8) = lbl_88C6B920;
        *(ts4_u32 *)(*(ts4_u8 **)(service + 0x40) + 0x6ec) = 0x826B2F88u;
    } else if (state == lbl_88C6C488) {
        ts4_loop_call_seq_u32_off50_88903190(service);
    } else if (state == lbl_88C6C494) {
        ts4_call_seq_u32_off44_88903120(service);
    }
    return 0;
}
