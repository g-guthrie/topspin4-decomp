/* nearmiss: 9 off (plain) / 17 off (LTCG); concrete blocker: the target hoists the index-map load (lwz r27,0x20(r30)) out of the loop across the call to fn_881643D0, which needs LTCG mod/ref knowledge of that callee, yet it keeps the standard ABI (offset in r31, frame 0x90, __savegprlr_26). fn_check_ltcg with the matched callee body (me_ts4_str_equals_cstr_881643D0.c, /Ob1 or not, --include or not, address-taken or not) hoists the load but gives the callee a custom convention (offset in volatile r5); without the body there is no hoist (9 off: map reloaded per iteration). Source variants tried: get(i), local map in/out of the n>0 guard, do/while, noalias decl, view struct. Check: python3 tools/fn_check.py <this> "?any_match@BallPhysWrap@@QAA_NPAUBallParams@@@Z=0x888795F8" --flags /Oc */
/*
 * q5s ball r6: physics-wrapper passes over the body table (plain route, byte matches).
 *
 * The wrapper (this) holds the body table at +0x10: bodies[] at table+0x8, an index map
 * at table+0x20 (negative = no body) and a counter block at table+0x2C (count at +0x10).
 * BallBodyTable::get is the inline map lookup the target repeats at every use.
 *
 * 0x88879878 set_mode(m): on the first non-zero mode, flag every body (88473208(b,6,1,0))
 *            and feed a zero vector to its shape slots 0x40/0x44; mark +0x90->+0x18 dirty;
 *            then mode = m, +0x2C/+0x2D = 1, +0x28 = 2m.
 * 0x888792F8 apply_kind2(p): for every body whose material passes fn_881643D0(p, mat),
 *            copy p+0xC/+0x10/+0x14 into each kind-2 primitive's +0xC4/+0xC8/+0xBC (only
 *            when they differ).
 * 0x88879458 apply_kind7(p): same walk for kind-7 primitives: +0x11C/+0x130/+0x12C/+0x108/
 *            +0x104 from p+0xC/+0x14/+0x10/+0x1C/+0x18, and ts4_set_88476108 for +0xF8.
 * 0x88879688 reset(): for bodies 1..count-1: flag (1,1,0), set +0x2A = 4, zero both shape
 *            vectors, and re-run fn_88474120 unless kind 7 or 88473FE8 reports bits set;
 *            then +0x28 = +0x20 = 0.
 *
 * Codegen notes: the zero vector is `z.v = __vxor(z.v, z.v)` on an uninitialised local
 * (lvx128/vxor128/stvx128); the loop count of the apply passes is cached in a local; the
 * table pointer is cached per row only where the target reuses it (r31).
 */
#include "include/ts4/ts4.h"

typedef unsigned char u8;

struct BallShape {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void set_a(Ts4Vec4 *v);   /* slot 0x40 */
    virtual void set_b(Ts4Vec4 *v);   /* slot 0x44 */
};
struct BallPrimShape { virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03(); virtual int kind(); };
struct BallPrim { u8 pad[0xc]; BallPrimShape *shape; };
struct BallBody { u8 pad[0x2a]; short h2a; u8 pad2c[0x44]; void *mat; u8 pad74[0x5c]; BallShape shape; u8 pad_d4[4]; u8 kind; };
struct BallCounter { u8 pad[0x10]; int n; };
struct BallBodyTable {
    u8 pad0[8];
    BallBody **bodies;     /* +0x08 */
    u8 pad0c[0x14];
    int *index;            /* +0x20 */
    u8 pad24[8];
    BallCounter *cnt;      /* +0x2C */
    BallBody *get(int i) { int k = index[i]; return k < 0 ? 0 : bodies[k]; }
};
struct BallFlag { u8 pad[0x18]; u8 dirty; };
struct BallParams { u8 pad[0xc]; float a; float b; float c; float d; float e; float f; };
/* kind-2 / kind-7 primitive shape layouts (fields written by the apply passes) */
struct BallPrim2 { void *vt; u8 pad[0xb8]; float bc; float c0; float c4; float c8; };
struct BallPrim7 { void *vt; u8 pad[0xf4]; float f8; u8 padfc[8]; float f104; float f108; u8 pad10c[0x10]; float f11c; u8 pad120[0xc]; float f12c; float f130; };

struct BallPhysWrap {
    u8 pad0[0x10];
    BallBodyTable *table;  /* +0x10 */
    u8 pad14[0xc];
    int mode;              /* +0x20 */
    int count;             /* +0x24 */
    int twice;             /* +0x28 */
    u8 b2c;                /* +0x2C */
    u8 b2d;                /* +0x2D */
    u8 pad2e[0x62];
    BallFlag *flag;        /* +0x90 */
    void set_mode(int m);
    void apply_kind2(BallParams *p);
    void apply_kind7(BallParams *p);
    void reset();
    bool any_match(BallParams *p);
};

struct BallBits { u8 v; };

extern "C" void ts4_if_call_seq_u32_off8_88473208(void *p, int a, int b, int c);
extern "C" void fn_88474120(BallBody *b);
extern "C" u8 fn_881643D0(BallParams *p, void *mat);
extern "C" int ts4_get_u16_off9c_88474380(BallBody *b);
extern "C" BallPrim *ts4_if_get_u16_off9c_88474390(BallBody *b, int j);
extern "C" void ts4_set_88476108(void *s, float v);
extern "C" BallBits *ts4_extract_bits_5_4_of_byte38_or_zero_88473FE8(BallBits *out, BallBody *b);

/* 0x88879878 */
void BallPhysWrap::set_mode(int m)
{
    Ts4Vec4 z;
    z.v = __vxor(z.v, z.v);
    if (m != 0 && mode == 0) {
        for (int i = 0; i < count; i++) {
            ts4_if_call_seq_u32_off8_88473208(table->get(i), 6, 1, 0);
            BallBody *b = table->get(i);
            fn_88474120(b);
            b->shape.set_a(&z);
            b = table->get(i);
            fn_88474120(b);
            b->shape.set_b(&z);
        }
        flag->dirty = 1;
    }
    mode = m;
    b2c = 1;
    b2d = 1;
    twice = m * 2;
}

/* 0x888792F8 */
void BallPhysWrap::apply_kind2(BallParams *p)
{
    int n = table->cnt->n;
    for (int i = 0; i < n; i++) {
        BallBodyTable *t = table;
        if (fn_881643D0(p, t->get(i)->mat)) {
            int m = ts4_get_u16_off9c_88474380(t->get(i));
            for (int j = 0; j < m; j++) {
                BallPrimShape *s = ts4_if_get_u16_off9c_88474390(table->get(i), j)->shape;
                if (s && s->kind() == 2) {
                    BallPrim2 *f = (BallPrim2 *)s;
                    if (f->c4 != p->a) f->c4 = p->a;
                    if (f->c8 != p->b) f->c8 = p->b;
                    if (f->bc != p->c) f->bc = p->c;
                }
            }
        }
    }
}

/* 0x88879458 */
void BallPhysWrap::apply_kind7(BallParams *p)
{
    int n = table->cnt->n;
    for (int i = 0; i < n; i++) {
        BallBodyTable *t = table;
        if (fn_881643D0(p, t->get(i)->mat)) {
            int m = ts4_get_u16_off9c_88474380(t->get(i));
            for (int j = 0; j < m; j++) {
                BallPrimShape *s = ts4_if_get_u16_off9c_88474390(table->get(i), j)->shape;
                if (s && s->kind() == 7) {
                    BallPrim7 *g = (BallPrim7 *)s;
                    if (g->f11c != p->a) g->f11c = p->a;
                    if (g->f130 != p->c) g->f130 = p->c;
                    if (g->f12c != p->b) g->f12c = p->b;
                    if (g->f108 != p->e) g->f108 = p->e;
                    if (g->f104 != p->d) g->f104 = p->d;
                    if (g->f8 != p->f) ts4_set_88476108(g, p->f);
                }
            }
        }
    }
}

/* 0x88879688 */
void BallPhysWrap::reset()
{
    Ts4Vec4 z;
    z.v = __vxor(z.v, z.v);
    for (int i = 1; i < count; i++) {
        ts4_if_call_seq_u32_off8_88473208(table->get(i), 1, 1, 0);
        table->get(i)->h2a = 4;
        BallBody *b = table->get(i);
        fn_88474120(b);
        b->shape.set_a(&z);
        b = table->get(i);
        fn_88474120(b);
        b->shape.set_b(&z);
        BallBits t;
        if (table->get(i)->kind == 7 || !ts4_extract_bits_5_4_of_byte38_or_zero_88473FE8(&t, table->get(i))->v)
            fn_88474120(table->get(i));
    }
    twice = 0;
    mode = 0;
}

bool BallPhysWrap::any_match(BallParams *p)
{
    BallBodyTable *t = table;
    int n = t->cnt->n;
    for (int i = 0; i < n; i++) {
        if (fn_881643D0(p, t->get(i)->mat))
            return true;
    }
    return false;
}
