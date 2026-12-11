/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/script_family_f02_8878a758.c.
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

typedef struct {
    float x, y, z;
} ts4_float3;
extern void *lbl_88D45954;
void ts4_vec3_pair_hash_6a900a21_888D9498(void *object, ts4_float3 first, ts4_float3 second);
static ts4_float3 ts4_float3_make(float x, float y, float z)
{
    ts4_float3 value;
    value.x = x;
    value.y = y;
    value.z = z;
    return value;
}

/* Registered as InitFreeFormCamera. 0x8878A758-0x8878A9C8. A2(0..5) N F, call(G, Q, Q), R=0. */
ts4_u32 ts4_script_init_free_form_camera_8878A758(Ctx *context)
{
    ts4_float3 first;
    ts4_float3 second;
    float a = (float)arg_number(arg_at(context->args, 0));
    float b = (float)arg_number(arg_at(context->args, 1));
    float c = (float)arg_number(arg_at(context->args, 2));
    float d = (float)arg_number(arg_at(context->args, 3));
    float e = (float)arg_number(arg_at(context->args, 4));
    float f = (float)arg_number(arg_at(context->args, 5));
    first = ts4_float3_make(a, b, c);
    second = ts4_float3_make(d, e, f);
    ts4_vec3_pair_hash_6a900a21_888D9498(lbl_88D45954, first, second);
    return 0;
}
