/* nearmiss: 22 off (0x881F8910 Lua class table getter, sibling of matched 0x881FE510).
 * nmo15 2026-12-02: check: tools/fn_check_ltcg.py <this> ts4_lua_get_class_table_881F8910=0x881F8910 --flags /Oc
 * Same shape as ts4_lua_get_class_table_881FE510 (q5s_nmo15_nm_lua_class_table_881FE510.c) but inner key
 * lbl_880E96BC and two bound methods (lbl_880E2CCC -> fn_881F8238, lbl_880E2CC0 -> fn_881F7B68).
 * Residue: out/ctx callee-saved registers are swapped (target out=r30, ctx=r31; candidate out=r31,
 * ctx=r30) which cascades through every mr/use. Tried without success: inline bind helper,
 * __forceinline global-table helper, sub-table helper, function-scope fn variable, declaration order,
 * `o = out` copy, compiling as C++ extern "C", C++ RAII temp class with take(). */
typedef struct Q5sNmo15FeStr {
    int f00, f04, f08, f0c, f10, f14, f18, f1c;
} Q5sNmo15FeStr;
extern void ts4_lua_ref_attach_881B18E0(Q5sNmo15FeStr *s, void *a, void *b);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15FeStr *s);
extern void fn_88837880(Q5sNmo15FeStr *out, Q5sNmo15FeStr *obj, const char *key);
extern Q5sNmo15FeStr *cx49_luaobj_new_table_named_88837B00(Q5sNmo15FeStr *out, Q5sNmo15FeStr *in, const char *name);
extern void cx49_luaobj_set_named_888368B0(Q5sNmo15FeStr *s, const char *name, void *value);
extern void fn_88836968(Q5sNmo15FeStr *s, const char *name, void *thunk, void *a, int asz, void *b, int bsz);
extern int ts4_lua_call_thunk_881B1860();
extern int fn_881F8238();
extern int fn_881F7B68();
extern const char lbl_880E2CC0[];
extern const char lbl_880E96C8[];
extern const char lbl_880E96BC[];
extern const char lbl_880E1E54[];
extern const char lbl_880E2CCC[];

static __inline void q5s_nmo15_fe_init(Q5sNmo15FeStr *s, void *a, void *b)
{
    s->f08 = 0;
    s->f10 = 0;
    ts4_lua_ref_attach_881B18E0(s, a, b);
}

static __inline void q5s_nmo15_f8_bind(Q5sNmo15FeStr *t, const char *name, void *f)
{
    void *fn = f;
    fn_88836968(t, name, (void *)ts4_lua_call_thunk_881B1860, 0, 0, &fn, 4);
}

static __forceinline void q5s_nmo15_f8_global(Q5sNmo15FeStr *p, int *ctx, const char *key)
{
    {
        Q5sNmo15FeStr g;
        q5s_nmo15_fe_init(&g, ctx, (char *)(long)*ctx + 0x48);
        fn_88837880(p, &g, key);
        ts4_lua_ref_reset_881B19A0(&g);
    }
    if (p->f08 == 0) {
        Q5sNmo15FeStr base, full;
        Q5sNmo15FeStr *r;
        q5s_nmo15_fe_init(&base, ctx, (char *)(long)*ctx + 0x48);
        r = cx49_luaobj_new_table_named_88837B00(&full, &base, key);
        ts4_lua_ref_reset_881B19A0(p);
        ts4_lua_ref_attach_881B18E0(p, (void *)(long)r->f18, &r->f08);
        ts4_lua_ref_reset_881B19A0(&full);
        ts4_lua_ref_reset_881B19A0(&base);
    }
}

Q5sNmo15FeStr *ts4_lua_get_class_table_881F8910(Q5sNmo15FeStr *out, int *ctx)
{
    Q5sNmo15FeStr p;
    Q5sNmo15FeStr full2;
    void *fn;
    q5s_nmo15_f8_global(&p, ctx, lbl_880E96C8);
    fn_88837880(out, &p, lbl_880E96BC);
    if (out->f08 == 0) {
        Q5sNmo15FeStr *r;
        r = cx49_luaobj_new_table_named_88837B00(&full2, &p, lbl_880E96BC);
        ts4_lua_ref_reset_881B19A0(out);
        ts4_lua_ref_attach_881B18E0(out, (void *)(long)r->f18, &r->f08);
        ts4_lua_ref_reset_881B19A0(&full2);
        cx49_luaobj_set_named_888368B0(out, lbl_880E1E54, &out->f08);
        fn = (void *)fn_881F8238;
        fn_88836968(out, lbl_880E2CCC, (void *)ts4_lua_call_thunk_881B1860, 0, 0, &fn, 4);
        fn = (void *)fn_881F7B68;
        fn_88836968(out, lbl_880E2CC0, (void *)ts4_lua_call_thunk_881B1860, 0, 0, &fn, 4);
    }
    ts4_lua_ref_reset_881B19A0(&p);
    return out;
}
