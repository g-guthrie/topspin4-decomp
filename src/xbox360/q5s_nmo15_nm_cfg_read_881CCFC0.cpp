/* Config reader: base ts4_obj_read_floats_881CE630 then five float fields (+0x20..+0x30) from Lua config keys, current value as default. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo15FrTmp;
extern "C" void fn_88837880(Q5sNmo15FrTmp *t, void *obj, const char *key);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo15FrTmp *t);
struct Q5sNmo15FrTmp {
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
    Q5sNmo15FrTmp(void *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo15FrTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
static inline float q5s_nmo15_fr_float(void *obj, const char *key, float def)
{
    Q5sNmo15FrTmp t(obj, key);
    if (t.kind == 3)
        return (float)t.v.n;
    return def;
}
extern "C" void ts4_obj_read_floats_881CE630(void *self, void *cfg);
extern "C" const char lbl_880E7968[];
extern "C" const char lbl_880E796C[];
extern "C" const char lbl_880E7978[];
extern "C" const char lbl_880E7980[];
extern "C" const char lbl_880E7988[];
struct Q5sNmo15FrObj {
    u8 pad0[0x20];
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
};

extern "C" void ts4_obj_read_config_881CCFC0(Q5sNmo15FrObj *self, void *cfg)
{
    ts4_obj_read_floats_881CE630(self, cfg);
    self->f20 = q5s_nmo15_fr_float(cfg, lbl_880E7968, self->f20);
    self->f24 = q5s_nmo15_fr_float(cfg, lbl_880E796C, self->f24);
    self->f28 = q5s_nmo15_fr_float(cfg, lbl_880E7978, self->f28);
    self->f2c = q5s_nmo15_fr_float(cfg, lbl_880E7980, self->f2c);
    self->f30 = q5s_nmo15_fr_float(cfg, lbl_880E7988, self->f30);
}
