/* 0x881CCEE0 config reader: base 0x881CE5B8, then five floats +0x20..+0x30 with default -1.0f. The default is the literal -1.0f (pooled at g_ts4_script_constants[14] by the LTCG link with pp1_pool_primer.c), which LTCG loads straight into f31. Supersedes drafts/q5s_nmo14_881CCEE0_nearmiss.c (nmo15). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15FfObj {
    u8 pad0[0x20];
    float f20, f24, f28, f2c, f30; /* +0x20..+0x30 */
} Q5sNmo15FfObj;
extern u8 ts4_obj_read_config_881CE5B8(void *self, void *cfg);
extern float ts4_lua_field_float_or_88837DA0(void *obj, const char *key, float def);
extern const char lbl_880E7968[];
extern const char lbl_880E796C[];
extern const char lbl_880E7978[];
extern const char lbl_880E7980[];
extern const char lbl_880E7988[];

u8 ts4_obj_read_config_881CCEE0(Q5sNmo15FfObj *self, void *cfg)
{
    if (!ts4_obj_read_config_881CE5B8(self, cfg))
        return 0;
    self->f20 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7968, -1.0f);
    self->f24 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E796C, -1.0f);
    self->f28 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7978, -1.0f);
    self->f2c = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7980, -1.0f);
    self->f30 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7988, -1.0f);
    return 1;
}
