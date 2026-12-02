/* 0x881FE510: returns (hidden out pointer) the Lua table lbl_880E9948 under global table lbl_880E96C8, creating either when missing; a new inner table gets field lbl_880E1E54 set to itself and method lbl_880E2CCC bound to fn_881FE358 via ts4_lua_call_thunk_881B1860. The second-block temporary is declared at function scope so it gets its own stack slot (0xE0). Route: LTCG, /Oc. */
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
extern int fn_881FE358();
extern const char lbl_880E96C8[];
extern const char lbl_880E9948[];
extern const char lbl_880E1E54[];
extern const char lbl_880E2CCC[];

static __inline void q5s_nmo15_fe_init(Q5sNmo15FeStr *s, void *a, void *b)
{
    s->f08 = 0;
    s->f10 = 0;
    ts4_lua_ref_attach_881B18E0(s, a, b);
}

Q5sNmo15FeStr *ts4_lua_get_class_table_881FE510(Q5sNmo15FeStr *out, int *ctx)
{
    Q5sNmo15FeStr p;
    Q5sNmo15FeStr full2;
    {
        Q5sNmo15FeStr g;
        q5s_nmo15_fe_init(&g, ctx, (char *)(long)*ctx + 0x48);
        fn_88837880(&p, &g, lbl_880E96C8);
        ts4_lua_ref_reset_881B19A0(&g);
    }
    if (p.f08 == 0) {
        Q5sNmo15FeStr base, full;
        Q5sNmo15FeStr *r;
        q5s_nmo15_fe_init(&base, ctx, (char *)(long)*ctx + 0x48);
        r = cx49_luaobj_new_table_named_88837B00(&full, &base, lbl_880E96C8);
        ts4_lua_ref_reset_881B19A0(&p);
        ts4_lua_ref_attach_881B18E0(&p, (void *)(long)r->f18, &r->f08);
        ts4_lua_ref_reset_881B19A0(&full);
        ts4_lua_ref_reset_881B19A0(&base);
    }
    fn_88837880(out, &p, lbl_880E9948);
    if (out->f08 == 0) {
        Q5sNmo15FeStr *r;
        void *fn;
        r = cx49_luaobj_new_table_named_88837B00(&full2, &p, lbl_880E9948);
        ts4_lua_ref_reset_881B19A0(out);
        ts4_lua_ref_attach_881B18E0(out, (void *)(long)r->f18, &r->f08);
        ts4_lua_ref_reset_881B19A0(&full2);
        cx49_luaobj_set_named_888368B0(out, lbl_880E1E54, &out->f08);
        fn = (void *)fn_881FE358;
        fn_88836968(out, lbl_880E2CCC, (void *)ts4_lua_call_thunk_881B1860, 0, 0, &fn, 4);
    }
    ts4_lua_ref_reset_881B19A0(&p);
    return out;
}
