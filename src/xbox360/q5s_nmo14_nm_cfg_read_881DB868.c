/* 0x881DB868: config reader: run the base reader (0x881F4D38), then read
 * the float field lbl_880E86CC into +0x90, defaulting to script constant
 * 14 when the field is not a number. Written in C with the release in each
 * branch (the C++ temporary/inline-getter form is 26-32 off).
 * Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo14CgTmp {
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
} Q5sNmo14CgTmp;
extern void fn_88837880(Q5sNmo14CgTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo14CgTmp *t);
extern void fn_881F4D38(void *self, void *cfg);
extern const char lbl_880E86CC[];
extern const float g_ts4_script_constants[];
typedef struct Q5sNmo14CgObj {
    u8 pad0[0x90];
    float f90; /* +0x90 */
} Q5sNmo14CgObj;

int ts4_obj_read_config_881DB868(Q5sNmo14CgObj *self, void *cfg)
{
    Q5sNmo14CgTmp t;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E86CC);
    if (t.kind != 3) {
        ts4_lua_ref_reset_881B19A0(&t);
        self->f90 = g_ts4_script_constants[14];
    } else {
        float f = (float)t.v.n;
        ts4_lua_ref_reset_881B19A0(&t);
        self->f90 = f;
    }
    return 1;
}
