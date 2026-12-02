/* 0x88838010: count the entries of a Lua table object by walking it with a
 * table iterator (key, value and table objects plus a done flag; the
 * iterator is built by 0x88835540, advanced by 0x888350C8, and its three
 * objects are released in reverse order by the inline destructors).
 * Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sNmo14TcObj;
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14TcObj *o);
struct Q5sNmo14TcObj {
    u32 w[6];
    void *state; /* +0x18 */
    u32 pad1c;
    ~Q5sNmo14TcObj() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo14TcIter;
extern "C" void ts4_call_seq_u32_off18_88835540(Q5sNmo14TcIter *it, Q5sNmo14TcObj *t);
extern "C" u8 fn_888350C8(void *state, Q5sNmo14TcObj *t, Q5sNmo14TcObj *key, Q5sNmo14TcObj *value);
struct Q5sNmo14TcIter {
    Q5sNmo14TcObj key;
    Q5sNmo14TcObj value;
    Q5sNmo14TcObj table;
    u8 done;
    Q5sNmo14TcIter(Q5sNmo14TcObj *t) { ts4_call_seq_u32_off18_88835540(this, t); }
    bool IsValid() const { return !done; }
    void Next()
    {
        if (!fn_888350C8(table.state, &table, &key, &value))
            done = 1;
    }
};

extern "C" int ts4_lua_table_count_88838010(Q5sNmo14TcObj *t)
{
    int n = 0;
    for (Q5sNmo14TcIter it(t); it.IsValid(); it.Next())
        n++;
    return n;
}
