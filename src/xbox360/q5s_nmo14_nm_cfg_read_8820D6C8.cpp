/* 0x8820D6C8: config reader: run the base reader (0x881F5350), read the
 * "name" string field (default: current name) into the name buffer, store
 * its crc32 (seed 0), then read three bitfield flags from byte +0x68:
 * a 3-bit int (default: current), a bool (default: current) and a bool
 * (default: 0). String getter is the inline LuaObject temporary form;
 * the int getter stays out of line (0x88837DF8).
 * Route: LTCG, /Oc, no context. The hash store goes through a pointer
 * to the field (lever N); a direct store leaves the first getter's
 * label load scheduled late (5 off). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo14RcTmp;
extern "C" void fn_88837880(Q5sNmo14RcTmp *t, void *obj, const char *key);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14RcTmp *t);
struct Q5sNmo14RcTmp {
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
    Q5sNmo14RcTmp(void *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo14RcTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
static inline const char *q5s_nmo14_rc_string(void *obj, const char *key, const char *def)
{
    Q5sNmo14RcTmp t(obj, key);
    if (t.kind == 4)
        return t.v.data + 0x18;
    return def;
}
struct Q5sNmo14RcStr {
    const char *data;
};
extern "C" int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def);
extern "C" void fn_881F5350(void *self, void *cfg);
extern "C" void ts4_loop_call_seq_u8_off0_8819B148(Q5sNmo14RcStr *dst, const char *s);
extern "C" u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern "C" const char lbl_880E8A2C[];
extern "C" const char lbl_880E9FF4[];
extern "C" const char lbl_880EA004[];
extern "C" const char lbl_880E9FD8[];

struct Q5sNmo14RcObj {
    u8 pad0[0x50];
    Q5sNmo14RcStr name; /* +0x50 */
    u32 hash;           /* +0x54 */
    u8 pad58[0x10];
    u8 a : 3;           /* +0x68 */
    u8 x : 1;           /* not read here */
    u8 b : 1;
    u8 c : 1;
};

extern "C" void ts4_obj_read_config_8820D6C8(Q5sNmo14RcObj *self, void *cfg)
{
    fn_881F5350(self, cfg);
    ts4_loop_call_seq_u8_off0_8819B148(&self->name, q5s_nmo14_rc_string(cfg, lbl_880E8A2C, self->name.data));
    { u32 *ph = &self->hash; *ph = ts4_crc32_cstr_seed_88608590(0, self->name.data); }
    self->a = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E9FF4, self->a);
    self->b = ts4_lua_field_int_or_88837DF8(cfg, lbl_880EA004, self->b) != 0;
    self->c = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E9FD8, 0) != 0;
}
