/* nearmiss: 62 off (fn_check_ltcg, /Oc, auto-context); 0x8827B120 xform publish.
 * Branch 2 matches except stack slots. Blockers: (1) stack slot assignment of the 8 key
 * locals and 'root' (target k7 0x60,k3 0x64,k2 0x68,k1 0x6c,k8 0x70,k6 0x74,k4 0x78,root 0x80,k5 0x8c);
 * declaration order of k1..k8 has no effect (checked two permutations, identical slots).
 * (2) branch-1 scheduling of the p row reloads vs the p3 store and lbl_88D45A60 load. */
#include "af1_vector.h"
typedef unsigned int u32;
typedef unsigned char u8;
struct Out;
struct Ts4Obj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void *get_bytes(struct Out *h, u32 a, u32 n);
};
typedef struct Out { struct Ts4Obj *f0; u32 f4, f8; } Out;
typedef Af1Mat Mat;
typedef struct Glob { char pad[0x2b8]; Out root; } Glob;
typedef struct SelfM { Mat m; char p40[0x40]; Out h80; } SelfM;
extern "C" Glob *lbl_88D45A60;
extern "C" const u8 lbl_880C88D3;
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" Out *ts4_handle_forward_88150770(Out *out, Out *in, u32 *key);
extern "C" Out *ts4_handle_forward_88610A48(Out *out, Out *in, u32 *key);
extern "C" Out *ts4_handle_forward0_88610AC8(Out *out, Out *in);
extern "C" Out *ts4_handle_forward0_886107F8(Out *out, Out *in);
extern "C" Mat *ts4_if_get_u32_off0_881B3C88(Out *h);
extern "C" void ts4_handle_forward_88610778(Out *out, Out *in, u32 *key);
extern "C" Out *ts4_init_range_and_run_service_opt_88164450(Out *out, Out *in, u32 *key, u32 count);
extern "C" Out *ts4_init_range_and_run_service_8816C8A0(Out *out, Out *in, u32 *key);
extern "C" void ts4_clone_byte_with_object_context(Out *p, const u8 *src);
extern "C" void ts4_get_u32_off0_8822AFE8(Out *p, const void *src);

static __inline bool is_null(const Out *h) { return h->f0 == 0 || h->f4 == 0xfffff; }
static __inline void mcopy(Mat *o, const Mat *m)
{
    int i;
    for (i = 0; i < 4; i++)
        o->r[i] = m->r[i];
}
static __inline void rset(Mat *__restrict d, const Mat *s)
{
    d->r[0] = s->r[0]; d->r[1] = s->r[1]; d->r[2] = s->r[2]; d->r[3] = s->r[3];
}
static __inline void mtrans(Mat *o, const Mat *m)
{
    __vector4 a = __vmrghw(m->r[0], m->r[2]);
    __vector4 b = __vmrghw(m->r[1], m->r[3]);
    __vector4 c = __vmrglw(m->r[0], m->r[2]);
    __vector4 d = __vmrglw(m->r[1], m->r[3]);
    o->r[0] = __vmrghw(a, b);
    o->r[1] = __vmrglw(a, b);
    o->r[2] = __vmrghw(c, d);
    o->r[3] = __vmrglw(c, d);
}

extern "C" void fn_8827B120(SelfM *self)
{
    u32 k1, k2, k3, k4, k5, k6, k7, k8;
    u32 v;
    Out h90, root, x, t, ha, t2;
    Mat m;
    k1 = 0x58250014;
    ts4_handle_forward_88150770(&h90, &self->h80, &k1);
    if (!is_null(&h90)) {
        Mat *p = ts4_if_get_u32_off0_881B3C88(&h90);
        mcopy(p, &self->m);
        Glob *g = lbl_88D45A60;
        Mat t1 = af1_mat_transpose(*p);
        af1_mat_set(p, &t1);
        k2 = 0x6430C33D;
        ts4_handle_forward_88610778(&root, &g->root, &k2);
        k3 = 0x81180FED;
        ts4_init_range_and_run_service_8816C8A0(&x, &root, &k3);
        v = self->h80.f4;
        ts4_get_u32_off0_8822AFE8(&x, &v);
        k4 = 0xB01F4F95;
        x = *ts4_init_range_and_run_service_opt_88164450(&t, &root, &k4, 0);
        ts4_clone_byte_with_object_context(&x, &lbl_880C88D3);
    } else {
        k5 = 0xECDDBBB6;
        ts4_handle_forward_88610A48(&ha, &self->h80, &k5);
        if (is_null(&ha))
            return;
        m = self->m;
        Out *q = ts4_handle_forward0_886107F8(&t2, ts4_handle_forward0_88610AC8(&t, &ha));
        Mat t1 = af1_mat_transpose(m);
        af1_mat_set(&m, &t1);
        void *dst = q->f0->get_bytes(q, q->f4, 4);
        memcpy(dst, &m, 0x40);
        k6 = 0x6430C33D;
        ts4_handle_forward_88610778(&root, &lbl_88D45A60->root, &k6);
        k7 = 0x81180FED;
        ts4_init_range_and_run_service_8816C8A0(&x, &root, &k7);
        v = self->h80.f4;
        ts4_get_u32_off0_8822AFE8(&x, &v);
        k8 = 0xB01F4F95;
        x = *ts4_init_range_and_run_service_opt_88164450(&t2, &root, &k8, 0);
        ts4_clone_byte_with_object_context(&x, &lbl_880C88D3);
    }
}
