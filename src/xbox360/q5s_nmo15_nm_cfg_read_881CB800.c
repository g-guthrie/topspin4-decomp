/* 0x881CB800: config reader: base reader 0x881F4D38, then three float fields (lbl_880E77EC/F8/7804) into +0x24/+0x28/+0x2C, each defaulting to script constant 14. The constant is read after the first lookup (assigned between the lookup and the value helper). Route: LTCG, /Oc, no context. */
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
extern const char lbl_880E77EC[];
extern const char lbl_880E77F8[];
extern const char lbl_880E7804[];
extern const float g_ts4_script_constants[];
typedef struct Q5sNmo15CbObj {
    u8 pad0[0x24];
    float f24, f28, f2c;
} Q5sNmo15CbObj;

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
int ts4_obj_read_config_881CB800(Q5sNmo15CbObj *self, void *cfg)
{
    Q5sNmo15CgTmp t, t2, t3;
    float d;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E77EC);
    d = g_ts4_script_constants[14];
    self->f24 = q5s_nmo15_cb_value(&t, d);
    fn_88837880(&t2, cfg, lbl_880E77F8);
    self->f28 = q5s_nmo15_cb_value(&t2, d);
    fn_88837880(&t3, cfg, lbl_880E7804);
    self->f2c = q5s_nmo15_cb_value(&t3, d);
    return 1;
}
