/*
 * Ported from the StreamyUnkle fork (PR #11),
 * src/xbox360/matched/remaining_20261025/group-12-8865AE10/drafts/sr_shot_input.c
 * (function ts4_shot_input_state_update_88696020 with the sr_common.h accessors it uses). Only this
 * function is new to main; callee names follow config/54540859/symbols.txt.
 *
 * Shot-input state update (vtable 0x880F4D10 slot +0x08). s+0x20 is the state
 * block, s+0x28 the request record, s+0x2C a tick counter. A pending reset
 * (request+0x3A) clears the request state; the counter advances; the request
 * is armed (+0x1C) once the block's float +8 is zero. After the configured
 * delay (owner->+0x44->+0x6C->+0x9A8) the request state picks the next step.
 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define SK_U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define SK_U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define SK_PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
/* a guest 32-bit word reused as a pointer (the original zero-extends it) */
#ifdef _MSC_VER
#define SK_GUEST_PTR(w) ((u8 *)(w))
#else
#define SK_GUEST_PTR(w) ((u8 *)(__UINTPTR_TYPE__)(w))
#endif
#define SK_OWNER(s) SK_PTR(SK_PTR((s), 0x1C), 8)

extern const float g_ts4_event_value;
void ga3_decide_stage_88681B80(u8 *s);
void ts4_serve_classic_toss_start_8865AE10(u8 *s);
void ts4_set_onehot_flags_from_mode(u8 *s);
void fn_8826B640(u8 *sub);

void ts4_shot_input_state_update_88696020(u8 *s)
{
    u8 *r = SK_PTR(s, 0x28);
    u32 st;
    if (SK_U8(r, 0x3A) != 0) {
        /* the original reloads the request pointer as a 32-bit word before the store */
        SK_U32(SK_GUEST_PTR(SK_U32(s, 0x28)), 0) = 0;
        SK_U32(SK_PTR(s, 0x20), 0x40) = 0;
        SK_U8(SK_PTR(s, 0x28), 0x3A) = 0;
    }
    SK_U32(SK_PTR(s, 0x2C), 0) = SK_U32(SK_PTR(s, 0x2C), 0) + 1;
    SK_U8(SK_PTR(s, 0x20), 1) = 0;
    SK_U8(SK_PTR(s, 0x20), 0x36) = 0;
    r = SK_PTR(s, 0x28);
    if (SK_U8(r, 0x1C) == 0 && *(float *)(SK_PTR(s, 0x20) + 8) == g_ts4_event_value) {
        SK_U8(r, 0x1C) = 1;
    }
    if (!((s32)SK_U32(SK_PTR(s, 0x2C), 0) >
          (s32)SK_U32(SK_PTR(SK_PTR(SK_OWNER(s), 0x44), 0x6C), 0x9A8))) {
        return;
    }
    st = SK_U32(SK_PTR(s, 0x28), 0);
    switch (st) {
    case 0:
        ga3_decide_stage_88681B80(s);
        break;
    case 1:
        ts4_serve_classic_toss_start_8865AE10(s);
        break;
    case 2:
        fn_8826B640(s + 0x3C);
        ts4_set_onehot_flags_from_mode(s);
        break;
    case 3:
        SK_U8(SK_PTR(s, 0x20), 1) = 1;
        break;
    }
}
