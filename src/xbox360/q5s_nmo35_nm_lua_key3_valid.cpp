/* Swing_DLL.xex 0x888063B0 / 0x88806428 (0x78 each, LTCG /Oc): copy the by-value LuaObject (copy ctor zeroes the
 * type and value words, then attaches state +0x18 / value +8), read the key with 0x88805400 / 0x888054F0 (which
 * destroys the copy) and return whether it succeeded and key.b != 0xFFFFF; the parameter is reset on exit. The result
 * must be a `bool` local (a u8 local or a direct return drops the final clrlwi). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo35LObj;
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo35LObj *o);
extern "C" void ts4_lua_ref_attach_881B18E0(Q5sNmo35LObj *o, void *state, void *tv);
struct Q5sNmo35LTv { int tt; u32 pad; u32 lo; u32 hi; };
struct Q5sNmo35LObj {
    u32 w0;
    u32 w1;
    Q5sNmo35LTv v;
    void *state;
    u32 w7;
    Q5sNmo35LObj(const Q5sNmo35LObj &o)
    {
        v.tt = 0;
        v.lo = 0;
        ts4_lua_ref_attach_881B18E0(this, o.state, (void *)&o.v);
    }
    ~Q5sNmo35LObj() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo35LKey { u32 a; u32 b; u32 c; };
extern "C" u8 ts4_lua_key3_read_88805400(Q5sNmo35LObj o, Q5sNmo35LKey *k);
extern "C" u8 ts4_lua_key3_read_alt_888054F0(Q5sNmo35LObj o, Q5sNmo35LKey *k);
extern "C" u8 ts4_lua_key3_valid_888063B0(Q5sNmo35LObj o, Q5sNmo35LKey *k)
{
    bool r = ts4_lua_key3_read_88805400(o, k) && k->b != 0xFFFFF;
    return r;
}
extern "C" u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo35LObj o, Q5sNmo35LKey *k)
{
    bool r = ts4_lua_key3_read_alt_888054F0(o, k) && k->b != 0xFFFFF;
    return r;
}
