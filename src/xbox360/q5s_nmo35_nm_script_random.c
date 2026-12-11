/* Swing_DLL.xex 0x88804DF0 (0xa4, LTCG /Oc): script handler. If argument frame +8 holds a number (Lua type 3),
 * convert it to an integer n and push for `self` (ts4_call_seq_u32_off0_881B1A98) a random value below n from the
 * game RNG at lbl_88D45B1C->+0x228 (0 when n is 0); returns 1, or 0 for a non-number. The first parameter is
 * unused. The conversion goes through int (`(int)d` stored in a u32: fctiwz); a direct u32 cast gives fctidz. */
typedef unsigned int u32;
typedef struct lua_State lua_State;
typedef struct Q5sNmo35HFrame { lua_State **L; int idx; } Q5sNmo35HFrame;
typedef struct Q5sNmo35HArgs { void *pad[2]; Q5sNmo35HFrame f1; } Q5sNmo35HArgs;
typedef struct Q5sNmo35HOut { int v[2]; } Q5sNmo35HOut;
typedef struct Q5sNmo35Rng { u32 s; } Q5sNmo35Rng;
typedef struct Q5sNmo35Game { char pad[0x228]; Q5sNmo35Rng rng; } Q5sNmo35Game;
extern Q5sNmo35Game *lbl_88D45B1C;
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern double ts4_lua_tonumber_88822420(lua_State *L, int idx);
extern u32 ts4_rng_next_mod_88607FB0(Q5sNmo35Rng *r, u32 n);
extern void ts4_call_seq_u32_off0_881B1A98(Q5sNmo35HOut *out, void *self, int v);
int ts4_script_random_88804DF0(void *unused, void *self, Q5sNmo35HArgs *a)
{
    Q5sNmo35HFrame *f = &a->f1;
    u32 n;
    (void)unused;
    if (lib3_lua_type_88822738(*f->L, f->idx) != 3)
        return 0;
    n = (int)ts4_lua_tonumber_88822420(*f->L, f->idx);
    {
        Q5sNmo35HOut o;
        ts4_call_seq_u32_off0_881B1A98(&o, self, n ? (int)ts4_rng_next_mod_88607FB0(&lbl_88D45B1C->rng, n) : 0);
    }
    return 1;
}
