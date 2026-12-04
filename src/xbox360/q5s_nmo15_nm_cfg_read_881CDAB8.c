/* 0x881CDAB8 config reader: base 0x881F5350, ARGB colour unpacked by 1/255, four float overrides (C helper, reset per branch, separate result locals), repacked by 255, then the name string via an inline helper returning the pointer. Scales are the literals 1.0f/255.0f and 255.0f (pooled at g_ts4_script_constants[17]/[28] by the LTCG link with pp1_pool_primer.c); with the pool loads instead the pack schedule is 19 off. (nmo15) */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15DaTmp {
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
} Q5sNmo15DaTmp;
typedef struct Q5sNmo15DaCol { float r, g, b, a; } Q5sNmo15DaCol;
typedef union Q5sNmo15DaArgb { u8 c[4]; u32 w; } Q5sNmo15DaArgb;
typedef struct Q5sNmo15DaObj {
    u8 pad0[0x24];
    u32 argb;   /* +0x24 */
    char *name; /* +0x28 */
} Q5sNmo15DaObj;
extern void fn_88837880(Q5sNmo15DaTmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15DaTmp *t);
extern void fn_881F5350(void *self, void *cfg);
extern void ts4_loop_call_seq_u8_off0_8819B148(char **dst, const char *s);
extern void fn_881ECE28(void *mgr, char **name, u32 *argb);
extern void *lbl_88D41FC4;
extern const char lbl_880E7B10[];
extern const char lbl_880E7B24[];
extern const char lbl_880E7B3C[];
extern const char lbl_880E7B50[];
extern const char lbl_880E7B68[];
extern const char lbl_880C1320[];

static __inline float q5s_nmo15_da_value(Q5sNmo15DaTmp *t, float def)
{
    if (t->kind != 3) {
        ts4_lua_ref_reset_881B19A0(t);
        return def;
    } else {
        float f = (float)t->v.n;
        ts4_lua_ref_reset_881B19A0(t);
        return f;
    }
}

static __inline const char *q5s_nmo15_da_str(Q5sNmo15DaTmp *t, const char *def)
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

void ts4_obj_read_config_881CDAB8(Q5sNmo15DaObj *self, void *cfg)
{
    Q5sNmo15DaTmp t, t2, t3, t4, t5;
    Q5sNmo15DaCol col;
    float k;
    float r, g, b, a;
    fn_881F5350(self, cfg);
    {
        Q5sNmo15DaArgb u;
        u.w = self->argb;
        k = (1.0f / 255.0f);
        col.r = u.c[1] * k;
        col.g = u.c[2] * k;
        col.b = u.c[3] * k;
        col.a = u.c[0] * k;
    }
    fn_88837880(&t, cfg, lbl_880E7B10);
    r = q5s_nmo15_da_value(&t, col.r);
    fn_88837880(&t2, cfg, lbl_880E7B24);
    g = q5s_nmo15_da_value(&t2, col.g);
    fn_88837880(&t3, cfg, lbl_880E7B3C);
    b = q5s_nmo15_da_value(&t3, col.b);
    fn_88837880(&t4, cfg, lbl_880E7B50);
    a = q5s_nmo15_da_value(&t4, col.a);
    {
        Q5sNmo15DaArgb c;
        k = 255.0f;
        c.c[0] = (u8)(a * k);
        c.c[1] = (u8)(r * k);
        c.c[2] = (u8)(g * k);
        c.c[3] = (u8)(b * k);
        self->argb = c.w;
    }
    fn_88837880(&t5, cfg, lbl_880E7B68);
    ts4_loop_call_seq_u8_off0_8819B148(&self->name, q5s_nmo15_da_str(&t5, lbl_880C1320));
    if (((int *)self->name)[-3] > 0)
        fn_881ECE28(lbl_88D41FC4, &self->name, &self->argb);
}
