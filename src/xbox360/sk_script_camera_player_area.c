/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/remaining_20261025/group-09-88782930/drafts/09c5e3d95273baff04f160fc72588c0c8f860fdc48707ecf9ddd6e6e12bbd05e.c.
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

/* 12-byte handle {owner, index, container} (S1c, Q). */
typedef struct ts4_b04_handle {
    ts4_u32 owner;
    ts4_u32 index;
    ts4_u32 container;
} ts4_b04_handle;
extern ts4_u8 *lbl_88D45A60;
extern ts4_u8 *lbl_88D45954;
void fn_88798E68(void *object, ts4_s32 index, ts4_u32 id);
void ts4_send_scaled_5392B268_888DC298(void *object, float c, float d, float a, float b, float e);
void fn_888EA3E8(void *object, float c, float a, float b, ts4_u32 d, float e);

/* Registered as InitPlayerArea. 0x8879B690-0x8879B784. */
ts4_u32 ts4_script_init_player_area_8879B690(Ctx *context)
{
    ts4_s32 index = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u32 id = (ts4_u32)(arg_number(arg_at(context->args, 1)));
    fn_88798E68(*(void **)(lbl_88D45A60 + 0x1E4), index, id);
    return 0;
}

/* Registered as SetMainCameraConstraints. 0x8878DD98-0x8878DF80. */
ts4_u32 ts4_script_set_main_camera_constraints_8878DD98(Ctx *context)
{
    float a = (float)arg_number(arg_at(context->args, 0));
    float b = (float)arg_number(arg_at(context->args, 1));
    float c = (float)arg_number(arg_at(context->args, 2));
    float d = (float)arg_number(arg_at(context->args, 3));
    float e = (float)arg_number(arg_at(context->args, 4));
    ts4_send_scaled_5392B268_888DC298(lbl_88D45954, c, d, a, b, e);
    return 0;
}

/* Registered as StartSmoothCameraMove. 0x887967A0-0x88796990. */
ts4_u32 ts4_script_start_smooth_camera_move_887967A0(Ctx *context)
{
    float a = (float)arg_number(arg_at(context->args, 0));
    float b = (float)arg_number(arg_at(context->args, 1));
    float c = (float)arg_number(arg_at(context->args, 2));
    ts4_u32 d = (ts4_u32)(arg_number(arg_at(context->args, 3)));
    float e = (float)arg_number(arg_at(context->args, 4));
    fn_888EA3E8(lbl_88D45954, c, a, b, d, e);
    return 0;
}
