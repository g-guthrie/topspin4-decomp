/* 0x881C9058: config reader: base 0x881F4D38, four float fields +0x24..+0x30 (default script constant 14), vec3 +0x34 read then transformed by the (fn_881C3CA8-processed) object matrix from fn_881F7490, flag 0x80 set at +0x23, then vec3 +0x40. Route: LTCG, /Oc. */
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
extern const char lbl_880E7718[];
extern const char lbl_880E7724[];
extern const char lbl_880E7730[];
extern const char lbl_880E773C[];
extern const char lbl_880E7744[];
extern const char lbl_880E7748[];
extern void ts4_call_seq_fn_88837880_881E2F68(void *cfg, const char *key, void *out);
extern void fn_881F5E78(void *self, int a);
extern void fn_881F7490(void *self, void *m);
extern void fn_881C3CA8(void *m);
extern void ts4_vec3_transform_coord_inplace_881A40F0(void *v, void *m);
extern const float g_ts4_script_constants[];
typedef struct Q5sNmo15C9Mtx {
    float m[16];
} Q5sNmo15C9Mtx;
typedef struct Q5sNmo15C9Obj {
    u8 pad0[0x23];
    u8 b23;
    float f24, f28, f2c, f30;
    float v34[3];
    float v40[3];
} Q5sNmo15C9Obj;

static __inline float q5s_nmo15_c9_value(Q5sNmo15CgTmp *t, float def)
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
int ts4_obj_read_config_881C9058(Q5sNmo15C9Obj *self, void *cfg)
{
    Q5sNmo15CgTmp t, t2, t3, t4;
    Q5sNmo15C9Mtx m;
    float d;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E7718);
    d = g_ts4_script_constants[14];
    self->f24 = q5s_nmo15_c9_value(&t, d);
    fn_88837880(&t2, cfg, lbl_880E7724);
    self->f28 = q5s_nmo15_c9_value(&t2, d);
    fn_88837880(&t3, cfg, lbl_880E7730);
    self->f2c = q5s_nmo15_c9_value(&t3, d);
    fn_88837880(&t4, cfg, lbl_880E773C);
    self->f30 = q5s_nmo15_c9_value(&t4, d);
    ts4_call_seq_fn_88837880_881E2F68(cfg, lbl_880E7744, self->v34);
    fn_881F5E78(self, 0);
    self->b23 |= 0x80;
    fn_881F7490(self, &m);
    fn_881C3CA8(&m);
    ts4_vec3_transform_coord_inplace_881A40F0(self->v34, &m);
    ts4_call_seq_fn_88837880_881E2F68(cfg, lbl_880E7748, self->v40);
    return 1;
}
