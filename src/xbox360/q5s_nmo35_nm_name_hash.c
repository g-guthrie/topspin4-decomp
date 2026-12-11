/* Swing_DLL.xex 0x88804C38 (0x94, LTCG /Oc): script handler. If argument frame +8 holds a Lua value of type 4, 3
 * or 9, hash its string form with ts4_crc32_cstr_seed_88608590(0, s), push the hash for `self` through
 * ts4_call_seq_u32_off0_881B1A98 and return 1; otherwise return 0. The first parameter is unused. A frame pointer
 * local (`f = &a->f1`) gives the target's `addi r31,r5,8`; reading a->f1 directly keeps r5 itself (3 off). */
typedef struct lua_State lua_State;
typedef struct Q5sNmo35HFrame { lua_State **L; int idx; } Q5sNmo35HFrame;
typedef struct Q5sNmo35HArgs { void *pad[2]; Q5sNmo35HFrame f1; } Q5sNmo35HArgs;
typedef struct Q5sNmo35HOut { int v[2]; } Q5sNmo35HOut;
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern const char *lib3_lua_tostring_88822888(lua_State *L, int idx);
extern unsigned int ts4_crc32_cstr_seed_88608590(unsigned int seed, const char *s);
extern void ts4_call_seq_u32_off0_881B1A98(Q5sNmo35HOut *out, void *self, int v);
int ts4_script_push_name_hash_88804C38(void *unused, void *self, Q5sNmo35HArgs *a)
{
    Q5sNmo35HFrame *f = &a->f1;
    int t = lib3_lua_type_88822738(*f->L, f->idx);
    (void)unused;
    if (t != 4 && t != 3 && t != 9)
        return 0;
    {
        Q5sNmo35HOut o;
        ts4_call_seq_u32_off0_881B1A98(&o, self, (int)ts4_crc32_cstr_seed_88608590(0, lib3_lua_tostring_88822888(*f->L, f->idx)));
    }
    return 1;
}
