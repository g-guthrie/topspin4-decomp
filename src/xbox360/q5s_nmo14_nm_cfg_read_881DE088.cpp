/* 0x881DE088: config reader: run the base reader (0x881F4D38), read a
 * mode int (default 0) and three bool flags kept as bitfields at +0x7C/+0x7D
 * (each defaulting to its current value); mode 2 is folded to 1 and forces
 * the first flag on. Stores the mode at +0x3C, then calls 0x881DFA08 with
 * the +0x2C field. The bool getter is declared returning bool so the
 * insert masks the result as a byte. Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def);
extern "C" bool cx49_get_bool_88837ED0(void *obj, const char *key, bool def);
extern "C" void fn_881F4D38(void *self, void *cfg);
extern "C" void fn_881DFA08(void *self, u32 v);
extern "C" const char lbl_880E8A4C[];
extern "C" const char lbl_880E8A58[];
extern "C" const char lbl_880E8A60[];
extern "C" const char lbl_880E8464[];

struct Q5sNmo14RbObj {
    u8 pad0[0x2C];
    u32 f2c;      /* +0x2C */
    u8 pad30[0xC];
    int f3c;      /* +0x3C */
    u8 pad40[0x3C];
    u8 a : 1;     /* +0x7C bit 7 */
    u8 x : 6;     /* not read here */
    u8 b : 1;     /* +0x7C bit 0 */
    u8 c : 1;     /* +0x7D bit 7 */
};

extern "C" int ts4_obj_read_config_881DE088(Q5sNmo14RbObj *self, void *cfg)
{
    int n;
    fn_881F4D38(self, cfg);
    n = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E8A4C, 0);
    self->a = cx49_get_bool_88837ED0(cfg, lbl_880E8A58, self->a);
    if (n == 2) {
        n = 1;
        self->a = 1;
    }
    self->b = cx49_get_bool_88837ED0(cfg, lbl_880E8A60, self->b);
    self->c = cx49_get_bool_88837ED0(cfg, lbl_880E8464, self->c);
    self->f3c = n;
    fn_881DFA08(self, self->f2c);
    return 1;
}
