/* nmo14 2026-12-02 near miss, 2 off: 0x881CCEE0 config reader (0x881CE5B8
 * base, then five floats at +0x20..+0x30 with script constant 14 as the
 * shared default).
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 TS4_LTCG_SCRATCH=work/q5/tmp_nm
 *   python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo14_881CCEE0_nearmiss.c
 *   fn_881CCEE0=0x881CCEE0 --flags /Oc
 * Blocker: the target loads the constant straight into f31 (lfs f31; fmr f1,f31);
 * MSVC loads it into f1 and copies to f31 (same as the 88693FA8 note).
 * Tried: local before/after the base call, pointer copy (lever Z), address-taken
 * local, pointer to the element, inline/forceinline helper with a float param,
 * single-exit result local, C++ build, /O1 /Os /O2, /Ob1 context of 0x881CE5B8. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo14FfObj {
    u8 pad0[0x20];
    float f20, f24, f28, f2c, f30; /* +0x20..+0x30 */
} Q5sNmo14FfObj;
extern u8 ts4_obj_read_config_881CE5B8(void *self, void *cfg);
extern float ts4_lua_field_float_or_88837DA0(void *obj, const char *key, float def);
extern const char lbl_880E7968[];
extern const char lbl_880E796C[];
extern const char lbl_880E7978[];
extern const char lbl_880E7980[];
extern const char lbl_880E7988[];
extern const float g_ts4_script_constants[];

u8 fn_881CCEE0(Q5sNmo14FfObj *self, void *cfg)
{
    float d;
    if (!ts4_obj_read_config_881CE5B8(self, cfg))
        return 0;
    d = g_ts4_script_constants[14];
    self->f20 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7968, d);
    self->f24 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E796C, d);
    self->f28 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7978, d);
    self->f2c = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7980, d);
    self->f30 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7988, d);
    return 1;
}
