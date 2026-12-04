/*
 * Lua bindings: push component x / y / z of point i (argument 1) of the game's point table
 * (lbl_88D41FC4->tab->pts, 12-byte float triples); push nothing and return 0 when the component
 * equals the "unset" sentinel g_ts4_script_constants[0x92c / 4].
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_lua_point_get.c
 *          ts4_lua_point_get_x_881D2B48=0x881D2B48 ts4_lua_point_get_y_881D2BE8=0x881D2BE8
 *          ts4_lua_point_get_z_881D2C88=0x881D2C88 --flags /Oc   -> MATCH all three (ltcg)
 * Shape: the element is reached through a named byte offset (`int off = i * 12;`) and a struct
 * cast; plain pts[i].y numbers the offset/base registers the other way (3 off for y and z).
 */
typedef unsigned int u32;
typedef struct Q5sNmo23LvV3 { float x, y, z; } Q5sNmo23LvV3;
typedef struct Q5sNmo23LvTab { char pad[0x15a4]; Q5sNmo23LvV3 *pts; } Q5sNmo23LvTab;
typedef struct Q5sNmo23LvGame { u32 pad0; Q5sNmo23LvTab *tab; } Q5sNmo23LvGame;
typedef struct Q5sNmo23LvArgs { u32 *L; } Q5sNmo23LvArgs;
typedef struct Q5sNmo23LvStk { void *L; int idx; } Q5sNmo23LvStk;
extern Q5sNmo23LvGame *lbl_88D41FC4;
extern const float g_ts4_script_constants[];
extern double ts4_lua_tonumber_88822420(u32 *obj, u32 idx);
extern Q5sNmo23LvStk *ts4_call_seq_u32_off0_881B1B08(Q5sNmo23LvStk *out, Q5sNmo23LvArgs *a, double v);


/* 0x881D2B48 */
int ts4_lua_point_get_x_881D2B48(Q5sNmo23LvArgs *a)
{
    int i = (int)ts4_lua_tonumber_88822420(a->L, 1);
    float v;
    {
        int off = i * 12;
        v = (*(Q5sNmo23LvV3 *)((char *)lbl_88D41FC4->tab->pts + off)).x;
    }
    if (v == g_ts4_script_constants[0x92c / 4])
        return 0;
    {
        Q5sNmo23LvStk s;
        ts4_call_seq_u32_off0_881B1B08(&s, a, v);
    }
    return 1;
}

/* 0x881D2BE8 */
int ts4_lua_point_get_y_881D2BE8(Q5sNmo23LvArgs *a)
{
    int i = (int)ts4_lua_tonumber_88822420(a->L, 1);
    float v;
    {
        int off = i * 12;
        v = (*(Q5sNmo23LvV3 *)((char *)lbl_88D41FC4->tab->pts + off)).y;
    }
    if (v == g_ts4_script_constants[0x92c / 4])
        return 0;
    {
        Q5sNmo23LvStk s;
        ts4_call_seq_u32_off0_881B1B08(&s, a, v);
    }
    return 1;
}

/* 0x881D2C88 */
int ts4_lua_point_get_z_881D2C88(Q5sNmo23LvArgs *a)
{
    int i = (int)ts4_lua_tonumber_88822420(a->L, 1);
    float v;
    {
        int off = i * 12;
        v = (*(Q5sNmo23LvV3 *)((char *)lbl_88D41FC4->tab->pts + off)).z;
    }
    if (v == g_ts4_script_constants[0x92c / 4])
        return 0;
    {
        Q5sNmo23LvStk s;
        ts4_call_seq_u32_off0_881B1B08(&s, a, v);
    }
    return 1;
}
