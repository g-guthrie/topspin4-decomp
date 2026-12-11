/* 0x88833E80: wrap the state's globals table (L + 0x48) in a script
 * object, walk it with a table iterator and call 0x88833390 for every pair
 * whose value is not the globals table itself (tag compare, then
 * luaV_equalval); returns 1. The compare must be written inline in the if:
 * a bool-returning operator== materializes the flag (44-47 off).
 * Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sNmo14GwState { void *L; };
struct Q5sNmo14GwValue { int tt; int pad; u32 lo; u32 hi; };
struct Q5sNmo14GwObj;
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14GwObj *o);
extern "C" void ts4_lua_ref_attach_881B18E0(Q5sNmo14GwObj *o, Q5sNmo14GwState *state, void *v);
extern "C" int lua2_luaV_equalval_8880C538(void *L, const Q5sNmo14GwValue *a, const Q5sNmo14GwValue *b);
struct Q5sNmo14GwObj {
    Q5sNmo14GwObj *next;
    Q5sNmo14GwObj *prev;
    Q5sNmo14GwValue v;
    Q5sNmo14GwState *state; /* +0x18 */
    u32 pad1c;
    Q5sNmo14GwObj() {}
    Q5sNmo14GwObj(Q5sNmo14GwState *s, void *o)
    {
        v.tt = 0;
        v.lo = 0;
        ts4_lua_ref_attach_881B18E0(this, s, o);
    }
    ~Q5sNmo14GwObj() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo14GwIter;
extern "C" void ts4_call_seq_u32_off18_88835540(Q5sNmo14GwIter *it, Q5sNmo14GwObj *t);
extern "C" u8 fn_888350C8(Q5sNmo14GwState *state, Q5sNmo14GwObj *t, Q5sNmo14GwObj *key, Q5sNmo14GwObj *value);
struct Q5sNmo14GwIter {
    Q5sNmo14GwObj key;
    Q5sNmo14GwObj value;
    Q5sNmo14GwObj table;
    u8 done;
    Q5sNmo14GwIter(Q5sNmo14GwObj *t) { ts4_call_seq_u32_off18_88835540(this, t); }
    bool IsValid() const { return !done; }
    void Next()
    {
        if (!fn_888350C8(table.state, &table, &key, &value))
            done = 1;
    }
};
extern "C" void fn_88833390(Q5sNmo14GwState *s, void *a, Q5sNmo14GwObj *key, Q5sNmo14GwObj *value, void *b, int z, void *c);

extern "C" int ts4_lua_globals_for_each_88833E80(Q5sNmo14GwState *s, void *a, void *b, void *c)
{
    Q5sNmo14GwObj g(s, (char *)s->L + 0x48);
    for (Q5sNmo14GwIter it(&g); it.IsValid(); it.Next()) {
        if (it.value.v.tt != g.v.tt || !lua2_luaV_equalval_8880C538(it.value.state->L, &it.value.v, &g.v))
            fn_88833390(s, a, &it.key, &it.value, b, 0, c);
    }
    return 1;
}
