/* 0x881CC5B0: config reader: base 0x881F4D38, then five float fields +0x24..+0x34 (lbl_880E7968/796C/7978/7980/7988), default script constant 14 read after the first lookup. Route: LTCG, /Oc. */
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
extern const char lbl_880E7968[];
extern const char lbl_880E796C[];
extern const char lbl_880E7978[];
extern const char lbl_880E7980[];
extern const char lbl_880E7988[];
extern const float g_ts4_script_constants[];
typedef struct Q5sNmo15C5Obj {
    u8 pad0[0x24];
    float f24, f28, f2c, f30, f34;
} Q5sNmo15C5Obj;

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
int ts4_obj_read_config_881CC5B0(Q5sNmo15C5Obj *self, void *cfg)
{
    Q5sNmo15CgTmp t, t2, t3, t4, t5;
    float d;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E7968);
    d = g_ts4_script_constants[14];
    self->f24 = q5s_nmo15_cb_value(&t, d);
    fn_88837880(&t2, cfg, lbl_880E796C);
    self->f28 = q5s_nmo15_cb_value(&t2, d);
    fn_88837880(&t3, cfg, lbl_880E7978);
    self->f2c = q5s_nmo15_cb_value(&t3, d);
    fn_88837880(&t4, cfg, lbl_880E7980);
    self->f30 = q5s_nmo15_cb_value(&t4, d);
    fn_88837880(&t5, cfg, lbl_880E7988);
    self->f34 = q5s_nmo15_cb_value(&t5, d);
    return 1;
}
