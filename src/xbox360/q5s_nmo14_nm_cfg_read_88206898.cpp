/* 0x88206898: config reader: run the base reader (0x8820D260), then read
 * an int, a float, a bool (int != 0) and a float field from the config
 * table, each defaulting to the current value. The float getter is the
 * inline form of 0x88837DA0 (the target inlines it); the int getter stays
 * out of line (0x88837DF8). Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo14CfTmp;
extern "C" void fn_88837880(Q5sNmo14CfTmp *t, void *obj, const char *key);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14CfTmp *t);
struct Q5sNmo14CfTmp {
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
    Q5sNmo14CfTmp(void *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo14CfTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
static inline float q5s_nmo14_cf_float(void *obj, const char *key, float def)
{
    Q5sNmo14CfTmp t(obj, key);
    if (t.kind == 3)
        return (float)t.v.n;
    return def;
}
extern "C" int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def);
extern "C" void fn_8820D260(void *self, void *cfg);
extern "C" const char lbl_880E983C[];
extern "C" const char lbl_880E9BD0[];
extern "C" const char lbl_880E9BDC[];
extern "C" const char lbl_880E9BE4[];

struct Q5sNmo14CfObj {
    u8 pad0[0x78];
    int i78;    /* +0x78 */
    u32 pad7c;
    float f80;  /* +0x80 */
    u32 pad84;
    float f88;  /* +0x88 */
    bool b8c;   /* +0x8C */
};

extern "C" int ts4_obj_read_config_88206898(Q5sNmo14CfObj *self, void *cfg)
{
    fn_8820D260(self, cfg);
    self->i78 = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E983C, self->i78);
    self->f80 = q5s_nmo14_cf_float(cfg, lbl_880E9BD0, self->f80);
    self->b8c = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E9BDC, self->b8c) != 0;
    self->f88 = q5s_nmo14_cf_float(cfg, lbl_880E9BE4, self->f88);
    return 1;
}

/* 0x88206988: the same field reads after the sibling base reader 0x8820D6C8; no result. */
extern "C" void ts4_obj_read_config_8820D6C8(void *self, void *cfg);

extern "C" void ts4_obj_read_config_88206988(Q5sNmo14CfObj *self, void *cfg)
{
    ts4_obj_read_config_8820D6C8(self, cfg);
    self->i78 = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E983C, self->i78);
    self->f80 = q5s_nmo14_cf_float(cfg, lbl_880E9BD0, self->f80);
    self->b8c = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E9BDC, self->b8c) != 0;
    self->f88 = q5s_nmo14_cf_float(cfg, lbl_880E9BE4, self->f88);
}
