/* Q5S eng r15: publish three words of an object into a fresh script table (0x881ABB20). */
typedef unsigned int u32;

typedef struct Q5sEngLpubRef { u32 w[6]; u32 x18; u32 pad; } Q5sEngLpubRef;
typedef struct Q5sEngLpubVal { int tt; u32 pad; u32 p; u32 pad2; } Q5sEngLpubVal;
typedef struct Q5sEngLpubTmp { u32 w0, w1; int kind; u32 w3, w4, w5, w6, w7; } Q5sEngLpubTmp;
typedef struct Q5sEngLpubSrc { u32 a; u32 b; u32 c; } Q5sEngLpubSrc;

extern char lbl_880E2FE4[];
extern char lbl_880E3044[];
extern char lbl_880E302C[];
extern char lbl_880E3038[];
void ts4_call_seq_u32_off0_88832F70(Q5sEngLpubRef *out, void *L, const char *name);
void fn_888380A8(Q5sEngLpubRef *out, Q5sEngLpubRef *src);
void ts4_lua_ref_reset_881B19A0(void *ref);
void ts4_lua_ref_attach_881B18E0(void *ref, u32 a, const void *b);
void cx49_luaobj_set_named_888368B0(Q5sEngLpubRef *o, const char *key, Q5sEngLpubVal *val);
void fn_88837880(Q5sEngLpubTmp *t, Q5sEngLpubRef *obj, const char *key);

static __inline void q5s_eng_lpub_ref_assign(Q5sEngLpubRef *d, const Q5sEngLpubRef *s)
{
    ts4_lua_ref_reset_881B19A0(d);
    ts4_lua_ref_attach_881B18E0(d, s->x18, &s->w[2]);
}

/* 0x881ABB20 */
void ts4_script_table_publish3_881ABB20(Q5sEngLpubSrc *self, void *L, Q5sEngLpubRef *out)
{
    Q5sEngLpubVal v;
    Q5sEngLpubTmp f;
    {
        Q5sEngLpubRef t;
        {
            Q5sEngLpubRef g;
            ts4_call_seq_u32_off0_88832F70(&g, L, lbl_880E2FE4);
            fn_888380A8(&t, &g);
            ts4_lua_ref_reset_881B19A0(&g);
        }
        q5s_eng_lpub_ref_assign(out, &t);
        ts4_lua_ref_reset_881B19A0(&t);
    }
    v.tt = 2;
    v.p = self->a;
    cx49_luaobj_set_named_888368B0(out, lbl_880E3044, &v);
    v.tt = 2;
    v.p = self->c;
    cx49_luaobj_set_named_888368B0(out, lbl_880E302C, &v);
    {
        fn_88837880(&f, out, lbl_880E3038);
        if (f.kind != 0) {
            v.tt = 2;
            v.p = self->b;
            cx49_luaobj_set_named_888368B0(out, lbl_880E3038, &v);
        }
        ts4_lua_ref_reset_881B19A0(&f);
    }
}
