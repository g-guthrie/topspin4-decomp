/* 0x881CE630: read four float fields (lbl_880E7BF0/7BF8/7C00/7C28) into +0x10..+0x1C, each defaulting to the current value; the float getter is the inline C++ RAII form of 0x88837DA0. Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo15CeTmp;
extern "C" void fn_88837880(Q5sNmo15CeTmp *t, void *obj, const char *key);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo15CeTmp *t);
struct Q5sNmo15CeTmp {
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
    Q5sNmo15CeTmp(void *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo15CeTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
static inline float q5s_nmo15_ce_float(void *obj, const char *key, float def)
{
    Q5sNmo15CeTmp t(obj, key);
    if (t.kind == 3)
        return (float)t.v.n;
    return def;
}
extern "C" const char lbl_880E7BF0[];
extern "C" const char lbl_880E7BF8[];
extern "C" const char lbl_880E7C00[];
extern "C" const char lbl_880E7C28[];
struct Q5sNmo15CeObj {
    u8 pad0[0x10];
    float f10, f14, f18, f1c;
};

extern "C" void ts4_obj_read_floats_881CE630(Q5sNmo15CeObj *self, void *cfg)
{
    self->f10 = q5s_nmo15_ce_float(cfg, lbl_880E7BF0, self->f10);
    self->f14 = q5s_nmo15_ce_float(cfg, lbl_880E7BF8, self->f14);
    self->f18 = q5s_nmo15_ce_float(cfg, lbl_880E7C00, self->f18);
    self->f1c = q5s_nmo15_ce_float(cfg, lbl_880E7C28, self->f1c);
}
