/* Swing_DLL.xex 0x88806300 (0xac, LTCG /Oc): look up the script table `name` under the owner's context
 * (+0x3c, ts4_call_seq_u32_off0_88832F70), set its fields lbl_880E2F58 and lbl_880E3650 to nil, then set the
 * global `name` to nil through a LuaObject for the context's globals (state +0x48), and reset both objects. Each
 * nil is a fresh {tt = 0, value = 0} TValue built by an inline set-nil helper. */
typedef struct Q5sNmo35LRef { int f00, f04, f08, f0c, f10, f14, f18, f1c; } Q5sNmo35LRef;
typedef struct Q5sNmo35LTv { int tt; int pad; int lo; int hi; } Q5sNmo35LTv;
typedef struct Q5sNmo35LOwner { char pad[0x3c]; int *ctx; } Q5sNmo35LOwner;
extern void ts4_lua_ref_attach_881B18E0(Q5sNmo35LRef *s, void *state, void *tv);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo35LRef *s);
extern void ts4_call_seq_u32_off0_88832F70(Q5sNmo35LRef *out, int *ctx, const char *name);
extern void cx49_luaobj_set_named_888368B0(Q5sNmo35LRef *t, const char *key, Q5sNmo35LTv *v);
extern const char lbl_880E2F58[];
extern const char lbl_880E3650[];
static __inline void q5s_nmo35_lref_init(Q5sNmo35LRef *s, void *state, void *tv)
{
    s->f08 = 0;
    s->f10 = 0;
    ts4_lua_ref_attach_881B18E0(s, state, tv);
}
static __inline void q5s_nmo35_set_nil(Q5sNmo35LRef *t, const char *key)
{
    Q5sNmo35LTv v;
    v.tt = 0;
    v.lo = 0;
    cx49_luaobj_set_named_888368B0(t, key, &v);
}
void ts4_lua_unregister_table_88806300(const char *name, Q5sNmo35LOwner *self)
{
    int *ctx = self->ctx;
    Q5sNmo35LRef path;
    ts4_call_seq_u32_off0_88832F70(&path, ctx, name);
    q5s_nmo35_set_nil(&path, lbl_880E2F58);
    q5s_nmo35_set_nil(&path, lbl_880E3650);
    {
        Q5sNmo35LRef g;
        q5s_nmo35_lref_init(&g, ctx, (char *)(long)*ctx + 0x48);
        q5s_nmo35_set_nil(&g, name);
        ts4_lua_ref_reset_881B19A0(&g);
    }
    ts4_lua_ref_reset_881B19A0(&path);
}
