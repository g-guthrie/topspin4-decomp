/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/script_family_c02.c.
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

extern ts4_u8 *lbl_88D45954;
extern ts4_u8 *lbl_88D459E0;
void ts4_if_get_fn_8883F238_88848698(void *entry, ts4_u32 zero);
void ts4_loop_get_u32_lbl_88D459E0_8883CB50(ts4_s32 id);
void ts4_state_reset_888C93E8(void *object);

/* Registered as PlayerCreatedId_Destroy. 0x88794908-0x887949F8. A2(0) N S32, pointer-list search, three calls R=0. */
ts4_u32 ts4_script_player_created_id_destroy_88794908(Ctx *context)
{
    ts4_s32 id = (ts4_s32)(arg_number(arg_at(context->args, 0)));
    ts4_u8 *found = 0;
    ts4_u8 *players = lbl_88D459E0;
    ts4_u8 **end = *(ts4_u8 ***)(players + 0x24);
    ts4_u8 **it = *(ts4_u8 ***)(players + 0x20);
    for (; it != end; it++) {
        if (*(ts4_s32 *)(*it + 0x180) == id) {
            found = *it;
            break;
        }
    }
    ts4_if_get_fn_8883F238_88848698(found, 0);
    ts4_loop_get_u32_lbl_88D459E0_8883CB50(id);
    ts4_state_reset_888C93E8(lbl_88D45954);
    return 0;
}
