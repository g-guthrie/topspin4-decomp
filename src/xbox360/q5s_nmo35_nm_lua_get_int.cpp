/* Swing_DLL.xex 0x88805368 (0x98, LTCG /Oc): read the integer field named lbl_880E2F58 of a LuaObject passed by
 * value (the callee destroys it). Returns 0 unless the field has Lua type 2, else its low word. Lever: the field
 * getter fn_88837880 is declared as returning the temporary by value (hidden result pointer), and the type test
 * and value read are inline functions taking `const T &`; that makes the code use the returned pointer
 * (`mr r11,r3` before the reset argument is set up) and evaluate the test before the temporary's reset. A
 * constructor-style temporary reads the field from the stack slot instead (26 off). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo35LTmp;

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
    Q5sNmo35LTmp(const Q5sNmo35LTmp &o)
    {
        kind = 0;
        lo = 0;
        ts4_lua_ref_attach_881B18E0(this, o.state, (void *)&o.kind);
    }
    ~Q5sNmo35LTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo35LKey { int a, b, c; };
extern "C" Q5sNmo35LTmp fn_88837880(Q5sNmo35LTmp *obj, const char *key);
extern "C" const char lbl_880E2F58[];
static inline bool q5s_is_int(const Q5sNmo35LTmp &t) { return t.kind == 2; }
static inline int q5s_lo(const Q5sNmo35LTmp &t) { return t.lo; }
extern "C" int ts4_lua_get_int_88805368(Q5sNmo35LTmp o)
{
    if (!q5s_is_int(fn_88837880(&o, lbl_880E2F58)))
        return 0;
    return q5s_lo(fn_88837880(&o, lbl_880E2F58));
}
