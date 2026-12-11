/* Lua table field getters with a default: fetch obj[key] into a temporary
 * value (fn_88837880), take the payload when the type tag matches (4 = string,
 * text at +0x18 of the string object; 3 = number), release the temporary.
 * The temporary is a C++ object whose destructor releases it: the plain C
 * form schedules the release's addi r3 after the compare (5-7 off).
 * Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
struct Q5sNmo14LgTmp;
extern "C" void fn_88837880(Q5sNmo14LgTmp *t, void *obj, const char *key);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14LgTmp *t);
struct Q5sNmo14LgTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    union {
        const char *data;
        double n;
        int b;
    } v;
    u32 w5, w6;
    Q5sNmo14LgTmp(void *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo14LgTmp() { ts4_lua_ref_reset_881B19A0(this); }
};

extern "C" const char *ts4_lua_field_string_or_88837D48(void *obj, const char *key, const char *def)
{
    Q5sNmo14LgTmp t(obj, key);
    if (t.kind == 4)
        return t.v.data + 0x18;
    return def;
}

extern "C" float ts4_lua_field_float_or_88837DA0(void *obj, const char *key, float def)
{
    Q5sNmo14LgTmp t(obj, key);
    if (t.kind == 3)
        return (float)t.v.n;
    return def;
}

extern "C" int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def)
{
    Q5sNmo14LgTmp t(obj, key);
    if (t.kind == 3)
        return (int)(u32)t.v.n;
    return def;
}
