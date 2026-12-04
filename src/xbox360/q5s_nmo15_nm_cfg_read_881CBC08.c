/* 0x881CBC08: config reader: base 0x881F4D38, then four floats (lbl_880E7880/7888/7890/789C, default script constant 14) truncated to ints and stored as a rect at +0x24 via an inline helper taking int* (gives the r11 base + indexed stfiwx). Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15CgTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    union {
        const char *data;
        double n;
        int b;
    } v;
    u32 w5, w6;
} Q5sNmo15CgTmp;
extern void fn_88837880(Q5sNmo15CgTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15CgTmp *t);
extern void fn_881F4D38(void *self, void *cfg);
extern const char lbl_880E7880[];
extern const char lbl_880E7888[];
extern const char lbl_880E7890[];
extern const char lbl_880E789C[];
extern const float g_ts4_script_constants[];
typedef struct Q5sNmo15BcObj {
    u8 pad0[0x24];
    int r[4];
} Q5sNmo15BcObj;

static __inline float q5s_nmo15_cb_value(Q5sNmo15CgTmp *t, float def)
{
    if (t->kind != 3) {
        ts4_lua_ref_reset_881B19A0(t);
        return def;
    } else {
        float f = (float)t->v.n;
        ts4_lua_ref_reset_881B19A0(t);
        return f;
    }
}
static __inline void q5s_nmo15_bc_rect(int *r, float a, float b, float c, float e)
{
    r[0] = (int)a;
    r[1] = (int)b;
    r[2] = (int)c;
    r[3] = (int)e;
}
int ts4_obj_read_config_881CBC08(Q5sNmo15BcObj *self, void *cfg)
{
    Q5sNmo15CgTmp t, t2, t3, t4;
    float d, a, b, c, e;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E7880);
    d = g_ts4_script_constants[14];
    a = q5s_nmo15_cb_value(&t, d);
    fn_88837880(&t2, cfg, lbl_880E7888);
    b = q5s_nmo15_cb_value(&t2, d);
    fn_88837880(&t3, cfg, lbl_880E7890);
    c = q5s_nmo15_cb_value(&t3, d);
    fn_88837880(&t4, cfg, lbl_880E789C);
    e = q5s_nmo15_cb_value(&t4, d);
    q5s_nmo15_bc_rect(self->r, a, b, c, e);
    return 1;
}
