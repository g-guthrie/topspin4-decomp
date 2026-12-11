/* 0x881C3EA8: config reader: run the base reader (0x881F4D38), read a
 * bool into +0x25 (default 0) and two ints into +0x28/+0x2C (default -1),
 * then look up a named property on the object (name string built with
 * 0x881DAFA8, released with 0x881DA880) and store its bool value into
 * +0x24: 0 when the property node is empty, through the node's getter when
 * flag 0x10 is set, otherwise through the variant bool getter (0x881C4A88).
 * The property box is released with 0x881C70D8. Returns 1.
 * Route: LTCG, /Oc, no context. Matched first try in plain C. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo14PbBox;
typedef struct Q5sNmo14PbNode {
    u32 w0, w4;
    u32 hi : 8;
    u32 rc : 23;
    u32 flag : 1;
    u8 (*get)(struct Q5sNmo14PbBox *b, int arg);
} Q5sNmo14PbNode;
typedef struct Q5sNmo14PbBox { Q5sNmo14PbNode *node; } Q5sNmo14PbBox;
typedef struct Q5sNmo14PbStr { int v; } Q5sNmo14PbStr;
typedef struct Q5sNmo14PbObj {
    u8 pad0[0x24];
    u8 b24;   /* +0x24 */
    u8 b25;   /* +0x25 */
    u8 pad26[2];
    int i28;  /* +0x28 */
    int i2c;  /* +0x2C */
} Q5sNmo14PbObj;
extern void fn_881F4D38(void *self, void *cfg);
extern u8 cx49_get_bool_88837ED0(void *obj, const char *key, u8 def);
extern int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def);
extern void *fn_881DA660(void);
extern int fn_881DAFA8(void *a, const char *s, int n);
extern void fn_881DA880(int v);
extern void fn_881F7A48(Q5sNmo14PbBox *out, void *self, Q5sNmo14PbStr *name);
extern u8 ts4_variant_get_bool_881C4A88(Q5sNmo14PbBox *b);
extern void ts4_release_ref_881C70D8(Q5sNmo14PbBox *b);
extern const char lbl_880E7564[];
extern const char lbl_880E7574[];
extern const char lbl_880E7580[];
extern const char lbl_880E758C[];

u8 ts4_obj_read_config_881C3EA8(Q5sNmo14PbObj *self, void *cfg)
{
    Q5sNmo14PbStr s;
    Q5sNmo14PbBox box;
    fn_881F4D38(self, cfg);
    self->b25 = cx49_get_bool_88837ED0(cfg, lbl_880E7564, 0);
    self->i28 = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E7574, -1);
    self->i2c = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E7580, -1);
    s.v = fn_881DAFA8(fn_881DA660(), lbl_880E758C, 0x14);
    fn_881F7A48(&box, self, &s);
    fn_881DA880(s.v);
    if (box.node->hi) {
        if (box.node->hi & 0x10)
            self->b24 = box.node->get(&box, 0);
        else
            self->b24 = ts4_variant_get_bool_881C4A88(&box);
    } else {
        self->b24 = 0;
    }
    ts4_release_ref_881C70D8(&box);
    return 1;
}
