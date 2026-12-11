/* q5s_nmo37_nm_lua_reg_object.c - Swing_DLL.xex 0x8880B9B0 (0xfc), route ltcg, /Oc.
 * Look up the Lua table TABLE under the owner's context (owner +0x3c); when it is missing, build it from the
 * context's globals (state +0x48) as fam4_lua_methods.c does, store UD in it as a light userdata under
 * lbl_880E2F58 and bind lbl_880E3650 to ts4_if_get_u32_off8_888092A8 (thunk ts4_lua_call_thunk_881B3080,
 * SELF as the 4-byte object upvalue). An existing table is left alone.
 * Frame: every local is declared at function scope (frame 0x100); the same locals in inner blocks share
 * stack slots (frame 0xf0, 16 off).
 */
struct q5s_nmo37_ro_str20 { int f00, f04, f08, f0c, f10, f14, f18, f1c; };
struct q5s_nmo37_ro_lobj { char pad[0x3c]; int *ctx; };
struct q5s_nmo37_ro_tv { int tt; int pad; void *p; int pad2; };
void ts4_call_seq_u32_off0_88832F70(struct q5s_nmo37_ro_str20 *out, int *ctx, const char *name);
void ts4_lua_ref_attach_881B18E0(struct q5s_nmo37_ro_str20 *s, void *a, void *b);
struct q5s_nmo37_ro_str20 *cx49_luaobj_new_table_named_88837B00(struct q5s_nmo37_ro_str20 *out, struct q5s_nmo37_ro_str20 *in, const char *name);
void ts4_lua_ref_reset_881B19A0(struct q5s_nmo37_ro_str20 *s);
void cx49_luaobj_set_named_888368B0(struct q5s_nmo37_ro_str20 *o, const char *key, struct q5s_nmo37_ro_tv *val);
void fn_88836968(struct q5s_nmo37_ro_str20 *s, const char *name, void *thunk, void *a, int asz, void *b, int bsz);
int ts4_lua_call_thunk_881B3080();
int ts4_if_get_u32_off8_888092A8();
extern char lbl_880E2F58[];
extern char lbl_880E3650[];

static __inline void q5s_nmo37_ro_str20_init(struct q5s_nmo37_ro_str20 *s, void *a, void *b)
{
    s->f08 = 0;
    s->f10 = 0;
    ts4_lua_ref_attach_881B18E0(s, a, b);
}

void ts4_lua_register_object_8880B9B0(void *self, const char *table, void *ud, struct q5s_nmo37_ro_lobj *owner)
{
    struct q5s_nmo37_ro_str20 path;
    struct q5s_nmo37_ro_str20 base;
    struct q5s_nmo37_ro_str20 full;
    struct q5s_nmo37_ro_tv v;
    void *obj;
    void *fn;
    struct q5s_nmo37_ro_str20 *r;
    int *ctx = owner->ctx;
    ts4_call_seq_u32_off0_88832F70(&path, ctx, table);
    if (path.f08 == 0) {
        q5s_nmo37_ro_str20_init(&base, ctx, (char *)(long)*ctx + 0x48);
        r = cx49_luaobj_new_table_named_88837B00(&full, &base, table);
        ts4_lua_ref_reset_881B19A0(&path);
        ts4_lua_ref_attach_881B18E0(&path, (void *)(long)r->f18, &r->f08);
        ts4_lua_ref_reset_881B19A0(&full);
        ts4_lua_ref_reset_881B19A0(&base);
        v.tt = 2;
        v.p = ud;
        cx49_luaobj_set_named_888368B0(&path, lbl_880E2F58, &v);
        obj = self;
        fn = (void *)ts4_if_get_u32_off8_888092A8;
        fn_88836968(&path, lbl_880E3650, (void *)ts4_lua_call_thunk_881B3080, &obj, 4, &fn, 4);
    }
    ts4_lua_ref_reset_881B19A0(&path);
}
