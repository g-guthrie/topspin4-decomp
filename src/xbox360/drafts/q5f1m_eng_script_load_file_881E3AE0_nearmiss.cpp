/* nearmiss: 9 off = 3 real (perm not run: C++); LTCG /Oc, contexts flags(/Ob1):d3a_string_unshare_8819B308.c q5s_eng_luaobj_attach.c
 * q5s_eng_luaobj_reset.c cw8_core_d.c cl2_e.c flags(/Ob1):lib3_lua_api.c flags(/Ob1):lib3_lua_auxlib.c
 * flags(/Ob1):q5s_cont_r13_handler_run_node.c cw6_misc_a.c hs1_b.c pp1_pool_primer.c (cw8_core_d.c, the log_format body, is what
 * gives the 0xE0 frame; plain route is 19 off with a 0xC0 frame). Blocker: the target keeps the stream null test at the join
 * (`mr r31,r29; b join; join: cmplwi r31,0`) where every source form threads the zero arm past the increment
 * (`b` straight to the open call, test on r3 in the call arm). Tried, all identical 9: if/else, ?:, inline creator,
 * out-param creator, POD / non-POD / copy-ctor wrapper struct returned or passed by value, smart-pointer ctor forms,
 * default-construct + set, C and C++.
 * 0x881E3AE0: run a script file. Binds the log callback into the state's globals table, opens the file through the
 * engine's stream factory, reads it whole into a temp block, runs it as a Lua chunk and logs load/run errors
 * (2 = file error is silent unless verbose). Returns 0 only for a missing file when not verbose. */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" long _InterlockedIncrement(long volatile *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
extern "C" {
struct ts4_str20 { int f00, f04, f08, f0c, f10, f14, f18, f1c; };
typedef struct SlStr { char *p; } SlStr;
typedef struct SlStream SlStream;
typedef struct SlStreamVt {
    void *s[6];
    int (*open)(SlStream *s, const char *name, int mode);          /* +0x18 */
    void *s1c[2];
    u32 (*size)(SlStream *s);                                      /* +0x24 */
    u32 (*read)(SlStream *s, void *dst, u32 n, u32 off);           /* +0x28 */
    void *s2c[2];
    void (*close)(SlStream *s);                                    /* +0x34 */
} SlStreamVt;
struct SlStream { SlStreamVt *vt; long rc; };
struct SlRef;
typedef struct SlFactory { u8 pad[0x10]; SlStream *(*create)(void); } SlFactory;
typedef struct SlGlobals { u8 pad[0x84]; SlFactory *factory; u8 pad88[8]; SlStr cur; } SlGlobals;
typedef struct SlBuf { void *data; u32 size; } SlBuf;
typedef struct SlReq { u32 tag; u32 flags; } SlReq;
typedef struct SlState { char *L; } SlState;
extern SlGlobals *lbl_88D41FC4;
extern const char lbl_880E17D0[], lbl_880E8CB8[], lbl_880E8CE4[], lbl_880E8D0C[], lbl_880E8D40[], lbl_880E8D78[];
void ts4_string_unshare_8819B308(SlStr *s);
void ts4_lua_ref_attach_881B18E0(struct ts4_str20 *s, void *a, void *b);
void ts4_lua_ref_reset_881B19A0(struct ts4_str20 *s);
void fn_88836968(struct ts4_str20 *s, const char *name, void *thunk, void *a, int asz, void *b, int bsz);
int ts4_lua_call_thunk_881B1860(...);
int ts4_script_log_arg_881E3A68(...);
void ts4_if_atomic_interlocked_dec_881876D0(void *p);
void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
void ts4_handler_run_node_881992A8(void *a, void *p);
void ts4_log_format_881E4EC0(const char *fmt, ...);
int lib3_lua_load_buffer_88824CF8(void *L, SlBuf *b, const char *name);
int lib3_aux_do_8882E368(void *L, int status);

}

struct SlRef {
    SlStream *p;
    SlRef(SlStream *q) : p(q) { if (p != 0) _InterlockedIncrement(&p->rc); }
    ~SlRef() { ts4_if_atomic_interlocked_dec_881876D0(p); }
    SlStream *operator->() const { return p; }
};
static inline SlStream *sl_create(SlFactory *f)
{
    if (f->create == 0) return 0;
    return f->create();
}

extern "C" int ts4_script_load_file_881E3AE0(SlState *self, SlStr *name, u8 verbose)
{
    SlStr *cur = &lbl_88D41FC4->cur;
    u32 n;
    void *buf;
    int r;
    ts4_string_unshare_8819B308(cur);
    {
        struct ts4_str20 path;
        void *fn;
        path.f08 = 0;
        path.f10 = 0;
        ts4_lua_ref_attach_881B18E0(&path, self, self->L + 0x48);
        fn = (void *)ts4_script_log_arg_881E3A68;
        fn_88836968(&path, lbl_880E17D0, (void *)ts4_lua_call_thunk_881B1860, 0, 0, &fn, 4);
        ts4_lua_ref_reset_881B19A0(&path);
    }
    {
        SlRef st(sl_create(lbl_88D41FC4->factory));
        if (st->vt->open(st.p, name->p, 0) == 0) {
            if (verbose) {
                ts4_log_format_881E4EC0(lbl_880E8CB8, name->p);
            } else {
                return 0;
            }
        }
        n = st->vt->size(st.p);
        {
            SlReq req;
            req.tag = 1000;
            req.flags = 0;
            buf = ts4_dispatch2_88199068(0, n, &req);
        }
        if (st->vt->read(st.p, buf, n, 0) != n)
            ts4_log_format_881E4EC0(lbl_880E8CE4, name->p);
        st->vt->close(st.p);
    }
    {
        SlBuf b;
        char *L;
        b.data = buf;
        b.size = n;
        L = self->L;
        r = lib3_aux_do_8882E368(L, lib3_lua_load_buffer_88824CF8(L, &b, name->p));
    }
    if (buf != 0) ts4_handler_run_node_881992A8(0, buf);
    if (r != 0) {
        const char *msg;
        if (r == 2) {
            if (!verbose) return 0;
            msg = lbl_880E8D0C;
        } else if (r == 3) {
            msg = lbl_880E8D40;
        } else {
            msg = lbl_880E8D78;
        }
        ts4_log_format_881E4EC0(msg, name->p, cur->p);
    }
    ts4_string_unshare_8819B308(cur);
    return 1;
}
