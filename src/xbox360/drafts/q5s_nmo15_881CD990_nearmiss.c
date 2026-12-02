/* nearmiss: 10 off (0x881CD990 config reader: color + name).
 * nmo15 2026-12-02: check: tools/fn_check_ltcg.py <this> ts4_obj_read_config_881CD990=0x881CD990 --flags /Oc
 * Residue: self/cfg register swap (target self=r30, cfg=r31, then s and &self->name reuse r31) and the
 * length check reads 0x28(self) while the candidate reads 0(pn). Matched parts: color block in its own
 * scope (stack reuse), scale k as an address-taken local (fmuls operand order), per-branch name calls
 * (tail-merged like the target). Tried without success: pn local (fixes self=r30 but s phi goes to r29,
 * 9 off), inline name helper, inline length accessor, Str wrapper struct, address-taken self/cfg copies,
 * /O1 /Os /Ox /O2. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15CdTmp {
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
} Q5sNmo15CdTmp;
typedef struct Q5sNmo15CdCol { float r, g, b, a; } Q5sNmo15CdCol;
typedef union Q5sNmo15CdArgb { u8 c[4]; u32 w; } Q5sNmo15CdArgb;
typedef struct Q5sNmo15CdObj {
    u8 pad0[0x24];
    u32 argb;   /* +0x24 */
    char *name; /* +0x28 */
} Q5sNmo15CdObj;
extern void fn_88837880(Q5sNmo15CdTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15CdTmp *t);
extern void fn_881F4D38(void *self, void *cfg);
extern void ts4_call_seq_fn_88837880_881CDFE0(void *cfg, const char *key, Q5sNmo15CdCol *out);
extern void ts4_loop_call_seq_u8_off0_8819B148(char **dst, const char *s);
extern void fn_881ECE28(void *mgr, char **name, u32 *argb);
extern void *lbl_88D41FC4;
extern const char lbl_880E7AF4[];
extern const char lbl_880E7AFC[];
extern const char lbl_880C1320[];
extern const float g_ts4_script_constants[];

int ts4_obj_read_config_881CD990(Q5sNmo15CdObj *self, void *cfg)
{
    Q5sNmo15CdTmp t;
    const char *s;
    fn_881F4D38(self, cfg);
    {
    Q5sNmo15CdCol col;
    Q5sNmo15CdArgb c;
    float k;
    float *pk = &k;
    ts4_call_seq_fn_88837880_881CDFE0(cfg, lbl_880E7AF4, &col);
    *pk = g_ts4_script_constants[28];
    c.c[0] = (u8)(col.a * k);
    c.c[1] = (u8)(col.r * k);
    c.c[2] = (u8)(col.g * k);
    c.c[3] = (u8)(col.b * k);
    self->argb = c.w;
    }
    fn_88837880(&t, cfg, lbl_880E7AFC);
    if (t.kind != 4) {
        ts4_lua_ref_reset_881B19A0(&t);
        ts4_loop_call_seq_u8_off0_8819B148(&self->name, lbl_880C1320);
    } else {
        s = t.v.data + 0x18;
        ts4_lua_ref_reset_881B19A0(&t);
        ts4_loop_call_seq_u8_off0_8819B148(&self->name, s);
    }
    if (((int *)self->name)[-3] > 0)
        fn_881ECE28(lbl_88D41FC4, &self->name, &self->argb);
    return 1;
}
