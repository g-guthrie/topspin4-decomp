/* 0x881DBD88: wrap the owner's script table (owner +0x1C -> +0x30) in a Lua temporary, look up lbl_880E88E8; unless the field is type 5 or owner flag 0x20 at +0x7D is set, feed the source object's value (or the default singleton's when src is null) to the virtual setter at slot 9 and pass the source's slot-10 value (or a zero word) to 0x881DBC88. The singleton result goes through a named local so the self vptr loads after its call. Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sNmo15DbState;
struct Q5sNmo15DbTmp;
struct Q5sNmo15DbScript;
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo15DbTmp *o);
extern "C" void ts4_lua_ref_attach_881B18E0(Q5sNmo15DbTmp *o, Q5sNmo15DbState *state, void *v);
extern "C" void fn_88837880(Q5sNmo15DbTmp *t, Q5sNmo15DbTmp *obj, const char *key);
struct Q5sNmo15DbTmp {
    u32 w0;
    u32 w1;
    int kind;   /* +0x8 */
    u32 w3;
    u32 lo;     /* +0x10 */
    u32 hi;
    Q5sNmo15DbState *state; /* +0x18 */
    u32 pad1c;
    Q5sNmo15DbTmp(Q5sNmo15DbScript *sc);
    Q5sNmo15DbTmp(Q5sNmo15DbTmp *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo15DbTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo15DbScript {
    u8 pad0[8];
    u8 value[0x10];          /* +0x08 */
    Q5sNmo15DbState *state;  /* +0x18 */
};
struct Q5sNmo15DbCtx {
    u8 pad0[0x30];
    Q5sNmo15DbScript *script; /* +0x30 */
};
struct Q5sNmo15DbOwner {
    u8 pad0[0x1c];
    Q5sNmo15DbCtx *ctx;      /* +0x1C */
    u8 pad20[0x5d];
    u8 flags7d;              /* +0x7D */
};
class Q5sNmo15DbSrc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void *v5();
    virtual void v6();
    virtual void v7();
    virtual void *v8();
    virtual void v9();
    virtual u32 *v10();
};
class Q5sNmo15DbSelf {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void *x);
    u8 pad4[0x10];
    Q5sNmo15DbOwner *owner;  /* +0x14 */
};
extern "C" Q5sNmo15DbSrc *lbl_88D3E414;
extern "C" Q5sNmo15DbSrc *fn_8819A9D8(void);
extern "C" void ts4_if_get_u32_off10_881DBC88(Q5sNmo15DbSelf *self, u32 *v);
extern "C" const char lbl_880E88E8[];

inline Q5sNmo15DbTmp::Q5sNmo15DbTmp(Q5sNmo15DbScript *sc)
{
    kind = 0;
    lo = 0;
    ts4_lua_ref_attach_881B18E0(this, sc->state, sc->value);
}

static inline Q5sNmo15DbSrc *q5s_nmo15_db_default()
{
    Q5sNmo15DbSrc *p = lbl_88D3E414;
    if (!p)
        p = fn_8819A9D8();
    return p;
}

extern "C" void ts4_obj_apply_881DBD88(Q5sNmo15DbSelf *self, Q5sNmo15DbSrc *src)
{
    Q5sNmo15DbTmp g(self->owner->ctx->script);
    Q5sNmo15DbTmp t(&g, lbl_880E88E8);
    if (t.kind != 5 && !(self->owner->flags7d & 0x20)) {
        if (!src) {
            void *x = q5s_nmo15_db_default()->v5();
            self->v9(x);
            u32 z = 0;
            ts4_if_get_u32_off10_881DBC88(self, &z);
        } else {
            self->v9(src->v8());
            ts4_if_get_u32_off10_881DBC88(self, src->v10());
        }
    }
}
