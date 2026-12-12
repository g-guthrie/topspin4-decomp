#ifndef _MSC_VER /* host syntax check only (tests/test_symbol_map.py) */
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
#define INL static __forceinline
typedef struct Val { int type; u32 reserved; union { int integer; double number; } value; u8 pad[0x28]; } Val;
typedef struct Args { u8 reserved[0x380]; Val *items; u32 count; } Args;
typedef struct Ctx { u8 reserved[0x10]; Args *args; } Ctx;
extern Val *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
INL Val *arg_at(Args *a, u32 i)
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

u8 ts4_script_is_leap_year_8877BA30(Ctx *c)
{
    u32 y = (u32)arg_number(arg_at(c->args, 0)) + 1900;
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}
