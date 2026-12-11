/* 0x881D5370 config reader: base 0x881F4D38; name string (inline helper returning the text pointer) copied into a ref-counted text, resolved to an id through the registry at lbl_88D41FC4->+0x24 (handle released inline and cleared; the handle is declared at function scope, before the text, which keeps the slot order 0x50/0x54 and the clearing store); four floats +0x28..+0x34 defaulting to the literal -1.0f (pooled at g_ts4_script_constants[14] by the LTCG link with pp1_pool_primer.c); bool at +0x38; text released inline. Route: LTCG, /Oc. (nmo15) */
typedef unsigned int u32;
typedef unsigned char u8;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
typedef struct Q5sNmo15D5Tmp {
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
} Q5sNmo15D5Tmp;
typedef struct Q5sNmo15D5Rep Q5sNmo15D5Rep;
typedef struct Q5sNmo15D5Owner { void (**vt)(struct Q5sNmo15D5Owner *o, Q5sNmo15D5Rep *r); } Q5sNmo15D5Owner;
struct Q5sNmo15D5Rep { Q5sNmo15D5Owner *owner; int length; int capacity; volatile long refs; };
typedef struct Q5sNmo15D5Str { char *p; } Q5sNmo15D5Str;
typedef struct Q5sNmo15D5Ref { void *p; } Q5sNmo15D5Ref;
typedef struct Q5sNmo15D5Glob { u8 pad[0x24]; void *registry; } Q5sNmo15D5Glob;
typedef struct Q5sNmo15D5Obj {
    u8 pad0[0x24];
    u32 id;      /* +0x24 */
    float f28, f2c, f30, f34;
    u8 b38;
} Q5sNmo15D5Obj;
extern void fn_88837880(Q5sNmo15D5Tmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15D5Tmp *t);
extern void fn_881F4D38(void *self, void *cfg);
extern void *ts4_assign_text_from_c_string(void *out, const char *s);
extern u32 *ts4_if_get_u32_off8_881FB4A0(Q5sNmo15D5Ref *out, void *registry, Q5sNmo15D5Str *name);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *p);
extern u8 cx49_get_bool_88837ED0(void *obj, const char *key, u8 def);
extern Q5sNmo15D5Glob *lbl_88D41FC4;
extern const char lbl_880C1320[];
extern const char lbl_880E81E4[];
extern const char lbl_880E81F0[];
extern const char lbl_880E81FC[];
extern const char lbl_880E8208[];
extern const char lbl_880E8214[];
extern const char lbl_880E8220[];

static __inline const char *q5s_nmo15_d5_str(Q5sNmo15D5Tmp *t, const char *def)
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
static __inline float q5s_nmo15_d5_value(Q5sNmo15D5Tmp *t, float def)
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

int ts4_obj_read_config_881D5370(Q5sNmo15D5Obj *self, void *cfg)
{
    Q5sNmo15D5Tmp t, t2, t3, t4, t5;
    Q5sNmo15D5Ref h;
    Q5sNmo15D5Str name;
    Q5sNmo15D5Rep *r;
    fn_881F4D38(self, cfg);
    fn_88837880(&t, cfg, lbl_880E81E4);
    ts4_assign_text_from_c_string(&name, q5s_nmo15_d5_str(&t, lbl_880C1320));
    {
        self->id = *ts4_if_get_u32_off8_881FB4A0(&h, lbl_88D41FC4->registry, &name);
        if (h.p) {
            ts4_if_atomic_interlocked_dec_881876D0(h.p);
            h.p = 0;
        }
    }
    fn_88837880(&t2, cfg, lbl_880E81F0);
    self->f28 = q5s_nmo15_d5_value(&t2, -1.0f);
    fn_88837880(&t3, cfg, lbl_880E81FC);
    self->f2c = q5s_nmo15_d5_value(&t3, -1.0f);
    fn_88837880(&t4, cfg, lbl_880E8208);
    self->f30 = q5s_nmo15_d5_value(&t4, -1.0f);
    fn_88837880(&t5, cfg, lbl_880E8214);
    self->f34 = q5s_nmo15_d5_value(&t5, -1.0f);
    self->b38 = cx49_get_bool_88837ED0(cfg, lbl_880E8220, 0);
    r = (Q5sNmo15D5Rep *)(name.p - 0x10);
    if (_InterlockedDecrement(&r->refs) == 0)
        r->owner->vt[2](r->owner, r);
    return 1;
}
