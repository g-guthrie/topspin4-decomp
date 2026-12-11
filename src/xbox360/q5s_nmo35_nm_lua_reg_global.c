/* Swing_DLL.xex 0x888052F0 (0x78, LTCG /Oc): bind the global Lua function named lbl_880E17D0 to the C function
 * ts4_call_seq_u32_off8_88803C20 (one 4-byte upvalue, thunk ts4_lua_call_thunk_881B1860, no object upvalue). The
 * target table is a LuaObject for the context's globals (context +0x3c, its state +0x48), built like the
 * fam4_lua_methods.c base path and reset afterwards. */
typedef struct Q5sNmo35LRef { int f00, f04, f08, f0c, f10, f14, f18, f1c; } Q5sNmo35LRef;
typedef struct Q5sNmo35LOwner { char pad[0x3c]; int *ctx; } Q5sNmo35LOwner;
extern void ts4_lua_ref_attach_881B18E0(Q5sNmo35LRef *s, void *state, void *tv);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo35LRef *s);
extern void fn_88836968(Q5sNmo35LRef *s, const char *name, void *thunk, void *a, int asz, void *b, int bsz);
extern void ts4_lua_call_thunk_881B1860(void);
extern int ts4_call_seq_u32_off8_88803C20();
extern const char lbl_880E17D0[];
static __inline void q5s_nmo35_lref_init(Q5sNmo35LRef *s, void *state, void *tv)
{
    s->f08 = 0;
    s->f10 = 0;
    ts4_lua_ref_attach_881B18E0(s, state, tv);
}
void ts4_lua_register_global_fn_888052F0(Q5sNmo35LOwner *self)
{
    Q5sNmo35LRef g;
    q5s_nmo35_lref_init(&g, self->ctx, (char *)(long)*self->ctx + 0x48);
    {
        void *fn = (void *)ts4_call_seq_u32_off8_88803C20;
        fn_88836968(&g, lbl_880E17D0, (void *)ts4_lua_call_thunk_881B1860, 0, 0, &fn, 4);
    }
    ts4_lua_ref_reset_881B19A0(&g);
}
