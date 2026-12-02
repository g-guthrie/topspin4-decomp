/* 0x888354D8: table iterator reset: rebind the key object to the table's
 * state as nil, then fetch the first pair (0x888350C8); done = no pair.
 * The if/else store gives the target's li 1 / beq / li 0 sequence (a
 * plain `done = !next(...)` folds to cntlzw). Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sNmo14IrObj {
    u32 w[6];
    void *state; /* +0x18 */
    u32 pad1c;
};
extern "C" void cx49_luaobj_assign_nil_88836F68(Q5sNmo14IrObj *o, void *state);
extern "C" bool fn_888350C8(void *state, Q5sNmo14IrObj *t, Q5sNmo14IrObj *key, Q5sNmo14IrObj *value);
struct Q5sNmo14IrIter {
    Q5sNmo14IrObj key;
    Q5sNmo14IrObj value;
    Q5sNmo14IrObj table;
    bool done;
};

extern "C" void ts4_lua_table_iter_reset_888354D8(Q5sNmo14IrIter *it)
{
    void *state = it->table.state;
    cx49_luaobj_assign_nil_88836F68(&it->key, state);
    if (!fn_888350C8(state, &it->table, &it->key, &it->value))
        it->done = true;
    else
        it->done = false;
}
