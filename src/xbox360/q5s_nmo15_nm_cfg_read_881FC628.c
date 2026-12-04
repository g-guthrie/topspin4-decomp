/* 0x881FC628 config reader: base 0x881F4D38; two name strings (+0x58/+0x5C, inline helper returning the text pointer); bool +0x64; int mode (default -1). Mode -1 reads seven floats +0x28..+0x40 (default literal -1.0f) and returns; modes 0-3 set a fixed axis at +0x28, mode 4 reads it; then two vec3 (0x18-byte local: a 0x20 local reorders the stack) are read for the literal key lbl_880E9848 and +0x40 = fn_881FC278(+0x34, vecs, axis). -1.0f/1.0f are literals pooled by pp1_pool_primer.c; 0 is g_ts4_event_value. Route: LTCG, /Oc. (nmo15) */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15F6Tmp {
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
} Q5sNmo15F6Tmp;
typedef struct Q5sNmo15F6Str { char *p; } Q5sNmo15F6Str;
typedef struct Q5sNmo15F6Val { float v[6]; } Q5sNmo15F6Val; /* two vec3 read by 0x881E3028 */
typedef struct Q5sNmo15F6Obj {
    u8 pad0[0x28];
    float dx, dy, dz;   /* +0x28 */
    float f34, f38, f3c;
    float f40;
    u8 pad44[0x14];
    char *s58;          /* +0x58 */
    char *s5c;          /* +0x5c */
    u32 pad60;
    u8 b64;             /* +0x64 */
} Q5sNmo15F6Obj;
extern void fn_88837880(Q5sNmo15F6Tmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15F6Tmp *t);
extern void fn_881F4D38(void *self, void *cfg);
extern void ts4_loop_call_seq_u8_off0_8819B148(char **dst, const char *s);
extern u8 cx49_get_bool_88837ED0(void *obj, const char *key, u8 def);
extern int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def);
extern float ts4_lua_field_float_or_88837DA0(void *obj, const char *key, float def);
extern void *ts4_assign_text_from_c_string(void *out, const char *s);
extern void ts4_call_seq_u32_off0_881E3028(void *cfg, Q5sNmo15F6Str *name, Q5sNmo15F6Val *out);
extern void ts4_call_seq_u32_off0_8819AD80(Q5sNmo15F6Str *s);
extern float fn_881FC278(float *a, Q5sNmo15F6Val *v, float *dir);
extern const float g_ts4_event_value;
extern const char lbl_880C1320[];
extern const char lbl_880E5ED8[];
extern const char lbl_880E981C[];
extern const char lbl_880E982C[];
extern const char lbl_880E983C[];
extern const char lbl_880E77EC[];
extern const char lbl_880E77F8[];
extern const char lbl_880E7804[];
extern const char lbl_880E9848[];
extern const char lbl_880E9850[];
extern const char lbl_880E985C[];
extern const char lbl_880E9868[];
extern const char lbl_880E9874[];

static __inline const char *q5s_nmo15_f6_str(Q5sNmo15F6Tmp *t, const char *def)
{
    if (t->kind != 4) {
        ts4_lua_ref_reset_881B19A0(t);
        return def;
    } else {
        const char *s = t->v.data + 0x18;
        ts4_lua_ref_reset_881B19A0(t);
        return s;
    }
}

int ts4_obj_read_config_881FC628(Q5sNmo15F6Obj *self, void *cfg)
{
    Q5sNmo15F6Tmp t, t2;
    Q5sNmo15F6Str name;
    Q5sNmo15F6Val val;
    int mode;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E5ED8);
    ts4_loop_call_seq_u8_off0_8819B148(&self->s58, q5s_nmo15_f6_str(&t, lbl_880C1320));
    fn_88837880(&t2, cfg, lbl_880E981C);
    ts4_loop_call_seq_u8_off0_8819B148(&self->s5c, q5s_nmo15_f6_str(&t2, lbl_880C1320));
    self->b64 = cx49_get_bool_88837ED0(cfg, lbl_880E982C, 0);
    mode = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E983C, -1);
    if (mode != -1) {
        switch (mode) {
        case 0:
            self->dx = g_ts4_event_value;
            self->dy = -1.0f;
            self->dz = g_ts4_event_value;
            break;
        case 1:
            self->dx = g_ts4_event_value;
            self->dy = 1.0f;
            self->dz = g_ts4_event_value;
            break;
        case 2:
            self->dx = 1.0f;
            self->dy = g_ts4_event_value;
            self->dz = g_ts4_event_value;
            break;
        case 3:
            self->dx = -1.0f;
            self->dy = g_ts4_event_value;
            self->dz = g_ts4_event_value;
            break;
        case 4:
            self->dx = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E77EC, -1.0f);
            self->dy = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E77F8, -1.0f);
            self->dz = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7804, -1.0f);
            break;
        }
        ts4_assign_text_from_c_string(&name, lbl_880E9848);
        ts4_call_seq_u32_off0_881E3028(cfg, &name, &val);
        ts4_call_seq_u32_off0_8819AD80(&name);
        self->f40 = fn_881FC278(&self->f34, &val, &self->dx);
        return 1;
    }
    self->dx = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E77EC, -1.0f);
    self->dy = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E77F8, -1.0f);
    self->dz = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E7804, -1.0f);
    self->f34 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E9850, -1.0f);
    self->f38 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E985C, -1.0f);
    self->f3c = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E9868, -1.0f);
    self->f40 = ts4_lua_field_float_or_88837DA0(cfg, lbl_880E9874, -1.0f);
    return 1;
}
