/* Q5S r7 rules: reset of a script-bound rules object (Swing_DLL.xex 0x8886EE08).
 * Clears a named entry in the object's script context table to nil, empties its vector of 0x34-byte
 * blocks with vector-style clear() == erase(begin(), end()) (random-access copy loop: count = n / 0x34,
 * element assignment through 0x881AC4B0), drops the context and the active flag and compacts the sub list. */
#ifdef _MSC_VER
#define Q5S_R7_FI __forceinline
#else
#define Q5S_R7_FI inline
#endif
struct Q5sR7Str20 { int f00, f04, f08, f0c, f10, f14, f18, f1c; };
struct Q5sR7LuaNil { int tt; int pad; void *p; int pad2; };
struct Q5sR7Block34 { int w[13]; };
extern "C" {
void ts4_lua_ref_attach_881B18E0(Q5sR7Str20 *s, void *a, void *b);
void ts4_lua_ref_reset_881B19A0(Q5sR7Str20 *s);
void cx49_luaobj_set_named_888368B0(Q5sR7Str20 *o, const char *key, Q5sR7LuaNil *val);
void ts4_copy_block34_881AC4B0(Q5sR7Block34 *dst, Q5sR7Block34 *src);
void ts4_vec204_move_tail_881B9148(void *p);
extern char lbl_880E04C4[];
}
struct Q5sR7Block34Vec {
    Q5sR7Block34 *first; Q5sR7Block34 *last;
    static Q5S_R7_FI Q5sR7Block34 *ucopy(Q5sR7Block34 *f, Q5sR7Block34 *l, Q5sR7Block34 *d)
    { int n; for (n = l - f; n > 0; n--, f++, d++) ts4_copy_block34_881AC4B0(d, f); return d; }
    Q5sR7Block34 *begin() { return first; }
    Q5sR7Block34 *end() { return last; }
    Q5S_R7_FI Q5sR7Block34 *erase(Q5sR7Block34 *f, Q5sR7Block34 *l) { Q5sR7Block34 *p = ucopy(l, end(), f); last = p; return f; }
    Q5S_R7_FI void clear() { erase(begin(), end()); }
};
struct Q5sR7ScriptRules {
    char pad_00[0x8];
    unsigned char active;      /* +0x08 */
    char pad_09[0x7];
    char sub[0x10];            /* +0x10 */
    int *ctx;                  /* +0x20 */
    Q5sR7Block34Vec blocks;    /* +0x24 */
    void reset();
};
static Q5S_R7_FI void q5s_r7_str20_init(Q5sR7Str20 *s, void *a, void *b)
{
    s->f08 = 0;
    s->f10 = 0;
    ts4_lua_ref_attach_881B18E0(s, a, b);
}
void Q5sR7ScriptRules::reset()
{
    {
        Q5sR7Str20 t;
        Q5sR7LuaNil nil;
        q5s_r7_str20_init(&t, ctx, (char *)(long)*ctx + 0x48);
        nil.tt = 0;
        nil.p = 0;
        cx49_luaobj_set_named_888368B0(&t, lbl_880E04C4, &nil);
        ts4_lua_ref_reset_881B19A0(&t);
    }
    blocks.clear();
    ctx = 0;
    active = 0;
    ts4_vec204_move_tail_881B9148(sub);
}
