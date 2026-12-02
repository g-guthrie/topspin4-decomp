/* 0x881CE5B8: config reader: name (0x88206BC8, fail -> 0), the point
 * at +0x10 (0x881CE758), then the float field lbl_880E7C18 into +0x1C with
 * script constant 0 as the default; returns 1. Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo14NfObj {
    u8 pad0[0x10];
    u8 sub10[0xc];  /* +0x10 */
    float f1c;      /* +0x1C */
} Q5sNmo14NfObj;
extern u8 ts4_set_name_from_config_88206BC8(void *self, void *cfg);
extern u8 ts4_lua_field_point_881CE758(void *cfg, void *dst);
extern float ts4_lua_field_float_or_88837DA0(void *obj, const char *key, float def);
extern const char lbl_880E7C18[];
extern const float g_ts4_script_constants[];

u8 ts4_obj_read_config_881CE5B8(Q5sNmo14NfObj *self, void *cfg)
{
    if (!ts4_set_name_from_config_88206BC8(self, cfg))
        return 0;
    ts4_lua_field_point_881CE758(cfg, self->sub10);
    self->f1c = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7C18, g_ts4_script_constants[0]);
    return 1;
}
