/* Swing_DLL.xex 0x88805400 / 0x888054F0 (0xf0 each, LTCG /Oc): read three integer fields (names lbl_880E3044,
 * lbl_880E3038, lbl_880E302C) of a LuaObject passed by value (the callee destroys it: final reset on r3) into a
 * {a, b, c} key; all three must have Lua type 2, else return 0. Returns whether a is nonzero. 0x888054F0 fetches
 * the fields in the order 302C, 3044, 3038. Lever: the field temporaries live in an inner block with the failure
 * return inside it and the `0 != v` conversion after the block, so the value is parked in r29 across the resets and
 * converted at the end (addi/subic/subfe); returning from inside the block converts before the resets. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo35LTmp;
extern "C" void fn_88837880(Q5sNmo35LTmp *t, void *obj, const char *key);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo35LTmp *t);
extern "C" void ts4_lua_ref_attach_881B18E0(Q5sNmo35LTmp *o, void *state, void *tv);
struct Q5sNmo35LTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    int lo;
    u32 hi;
    void *state;
    u32 w7;
    Q5sNmo35LTmp(Q5sNmo35LTmp *obj, const char *key) { fn_88837880(this, obj, key); }
    Q5sNmo35LTmp(const Q5sNmo35LTmp &o)
    {
        kind = 0;
        lo = 0;
        ts4_lua_ref_attach_881B18E0(this, o.state, (void *)&o.kind);
    }
    ~Q5sNmo35LTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo35LKey { int a, b, c; };
extern "C" const char lbl_880E3044[];
extern "C" const char lbl_880E3038[];
extern "C" const char lbl_880E302C[];
extern "C" u8 ts4_lua_key3_read_88805400(Q5sNmo35LTmp o, Q5sNmo35LKey *k)
{
    int v;
    {
    Q5sNmo35LTmp a(&o, lbl_880E3044);
    Q5sNmo35LTmp b(&o, lbl_880E3038);
    Q5sNmo35LTmp c(&o, lbl_880E302C);
    if (!(a.kind == 2 && b.kind == 2 && c.kind == 2))
        return 0;
    k->a = a.lo;
    k->b = b.lo;
    k->c = c.lo;
    v = k->a;
    }
    return 0 != v;
}
extern "C" u8 ts4_lua_key3_read_alt_888054F0(Q5sNmo35LTmp o, Q5sNmo35LKey *k)
{
    int v;
    {
    Q5sNmo35LTmp c(&o, lbl_880E302C);
    Q5sNmo35LTmp a(&o, lbl_880E3044);
    Q5sNmo35LTmp b(&o, lbl_880E3038);
    if (!(a.kind == 2 && b.kind == 2 && c.kind == 2))
        return 0;
    k->a = a.lo;
    k->b = b.lo;
    k->c = c.lo;
    v = k->a;
    }
    return 0 != v;
}
