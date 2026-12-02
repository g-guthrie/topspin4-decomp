/* 0x881D6DF8 config reader (nmo15 near miss, 25 instructions off, size matches).
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 fn_check_ltcg src/xbox360/drafts/q5s_nmo15_881D6DF8_nearmiss.cpp ts4_obj_read_config_881D6DF8=0x881D6DF8 --flags /Oc
 * Shape: base 881F4D38; text lbl_880E8440 -> 881E3028 into +0x44 (6 floats); text released inline; four int_or(-1) at +0x78/+0x74/+0x80/+0x7C;
 *   Lua table lbl_880E8488, loop i<n: local 0x2c Elem {text, float[6], prvec}, read 881E30D0(&t,i+1,&e.v), push_back into vector at +0x28
 *   (grow 881DA2C0, placement copy: empty text, prvec zero, 8819B0C8, 6-word copy, 8820ACE8), Elem dtor 881D7008; ref reset; return 1.
 * Fixed: push through an inline helper taking the vector pointer (34 -> 25: target reuses self's register for self+0x28).
 * Residue: (1) inline text release gets text in r10/msr r8/lwarx r9 (target), ours r8/r9/r10; (2) in-loop Elem init: target schedules i+1 first
 *   and the text store late; (3) placement init: target stores text before the prvec zeros.
 * Tried with no change (all 25): C and C++ (ctor/copy-ctor/dtor, placement new), release via inline helper (Str* or char*), owner local,
 *   !Decrement, idx local, elem init helper, all 120 orders of both init blocks (best 24, placement a,c,b,d), integer-typed vt return / text field,
 *   C for-loop with ++i (size changes). Contexts fk3_001.c/cw8_core_b.c/assign_text_from_c_string.c inline the callees (worse); cw8_core_c.c no change.
 */
#ifndef _MSC_VER
#define __forceinline inline
#define __inline inline
#endif
#ifdef _MSC_VER
typedef unsigned int Q5sNmo15D6Size;
#else
typedef decltype(sizeof(0)) Q5sNmo15D6Size;
#endif
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
typedef struct Q5sNmo15D6Tmp {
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
} Q5sNmo15D6Tmp;
typedef struct Q5sNmo15D6Rep Q5sNmo15D6Rep;
typedef struct Q5sNmo15D6Owner { void (**vt)(struct Q5sNmo15D6Owner *o, Q5sNmo15D6Rep *r); } Q5sNmo15D6Owner;
struct Q5sNmo15D6Rep { Q5sNmo15D6Owner *owner; int length; int capacity; volatile long refs; };
typedef struct Q5sNmo15D6Alloc Q5sNmo15D6Alloc;
typedef struct Q5sNmo15D6AllocVt { void *f[4]; char *(*empty)(Q5sNmo15D6Alloc *a); } Q5sNmo15D6AllocVt;
struct Q5sNmo15D6Alloc { Q5sNmo15D6AllocVt *vt; };
typedef struct Q5sNmo15D6Str { char *p; } Q5sNmo15D6Str;
typedef struct Q5sNmo15D6Vecs { float v[6]; } Q5sNmo15D6Vecs;
typedef struct Q5sNmo15D6PrVec { u32 a, b, c, d; } Q5sNmo15D6PrVec;
struct Q5sNmo15D6Elem;

typedef struct Q5sNmo15D6Vec { u32 f0; Q5sNmo15D6Elem *data; int size; } Q5sNmo15D6Vec;
typedef struct Q5sNmo15D6Obj {
    u8 pad0[0x28];
    Q5sNmo15D6Vec elems;  /* +0x28 */
    u8 pad34[0x10];
    Q5sNmo15D6Vecs v44;   /* +0x44 */
    u8 pad5c[0x18];
    int i74, i78, i7c, i80;
} Q5sNmo15D6Obj;
extern "C" {
extern void fn_88837880(Q5sNmo15D6Tmp *t, void *obj, const char *key);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15D6Tmp *t);
extern void fn_881F4D38(void *self, void *cfg);
extern void *ts4_assign_text_from_c_string(void *out, const char *s);
extern void ts4_call_seq_u32_off0_881E3028(void *cfg, Q5sNmo15D6Str *name, Q5sNmo15D6Vecs *out);
extern int ts4_lua_field_int_or_88837DF8(void *obj, const char *key, int def);
extern int ts4_call_seq_fn_88837CB0_88837F48(Q5sNmo15D6Tmp *t);
extern void ts4_call_seq_ts4_call_seq_u32_off10_88837820_881E30D0(Q5sNmo15D6Tmp *t, int idx, Q5sNmo15D6Vecs *out);
extern void ts4_grow_reserve_2c_881DA2C0(Q5sNmo15D6Vec *v, int n);
extern void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo15D6Str *dst, const Q5sNmo15D6Str *src);
extern void ts4_prvec_assign_8820ACE8(Q5sNmo15D6PrVec *dst, const Q5sNmo15D6PrVec *src);
extern void ts4_ref_holder_dtor_881D7008(Q5sNmo15D6Elem *e);
extern Q5sNmo15D6Alloc *fn_881519D0(void);
extern const char lbl_880E8440[];
extern const char lbl_880E844C[];
extern const char lbl_880E8458[];
extern const char lbl_880E8464[];
extern const char lbl_880E8474[];
extern const char lbl_880E8488[];

}
static __inline void q5s_nmo15_d6_release(Q5sNmo15D6Str *s)
{
    Q5sNmo15D6Rep *r = (Q5sNmo15D6Rep *)(s->p - 0x10);
    if (_InterlockedDecrement(&r->refs) == 0)
        r->owner->vt[2](r->owner, r);
}

static __inline char *q5s_nmo15_d6_empty(void)
{
    Q5sNmo15D6Alloc *a = fn_881519D0();
    return a->vt->empty(a) + 0x10;
}

struct Q5sNmo15D6Elem {
    Q5sNmo15D6Str name;   /* +0x00 */
    Q5sNmo15D6Vecs v;     /* +0x04 */
    Q5sNmo15D6PrVec pv;   /* +0x1c */
    __forceinline Q5sNmo15D6Elem()
    {
        name.p = q5s_nmo15_d6_empty();
        pv.a = 0;
        pv.b = 0;
        pv.c = 0;
        pv.d = 0;
    }
    __forceinline Q5sNmo15D6Elem(const Q5sNmo15D6Elem &o)
    {
        name.p = q5s_nmo15_d6_empty();
        pv.a = 0;
        pv.b = 0;
        pv.c = 0;
        pv.d = 0;
        ts4_if_call_seq_u32_off0_8819B0C8(&name, &o.name);
        v = o.v;
        ts4_prvec_assign_8820ACE8(&pv, &o.pv);
    }
    __forceinline ~Q5sNmo15D6Elem() { ts4_ref_holder_dtor_881D7008(this); }
};

__forceinline void *operator new(Q5sNmo15D6Size, Q5sNmo15D6Elem *p) { return p; }

static __forceinline void q5s_nmo15_d6_push(Q5sNmo15D6Vec *v, const Q5sNmo15D6Elem &e)
{
    ts4_grow_reserve_2c_881DA2C0(v, v->size + 1);
    new (v->data + v->size) Q5sNmo15D6Elem(e);
    v->size++;
}

extern "C" int ts4_obj_read_config_881D6DF8(Q5sNmo15D6Obj *self, void *cfg)
{
    Q5sNmo15D6Str text;
    Q5sNmo15D6Tmp t;
    int n, i;
    fn_881F4D38(self, cfg);
    ts4_assign_text_from_c_string(&text, lbl_880E8440);
    ts4_call_seq_u32_off0_881E3028(cfg, &text, &self->v44);
    q5s_nmo15_d6_release(&text);
    self->i78 = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E844C, -1);
    self->i74 = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E8458, -1);
    self->i80 = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E8464, -1);
    self->i7c = ts4_lua_field_int_or_88837DF8(cfg, lbl_880E8474, -1);
    fn_88837880(&t, cfg, lbl_880E8488);
    n = ts4_call_seq_fn_88837CB0_88837F48(&t);
    for (i = 0; i < n; i++) {
        Q5sNmo15D6Elem e;
        ts4_call_seq_ts4_call_seq_u32_off10_88837820_881E30D0(&t, i + 1, &e.v);
        q5s_nmo15_d6_push(&self->elems, e);
    }
    ts4_lua_ref_reset_881B19A0(&t);
    return 1;
}
