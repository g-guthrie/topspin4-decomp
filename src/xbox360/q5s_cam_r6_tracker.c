/*
 * cam: camera target tracker (Swing_DLL.xex 0x888B0AF8..0x888B1BF0).
 * The tracker holds a self-relative reference (+0x08) to its published camera node and a block of ten
 * current floats (+0x0C: point a, point b, four scalars) mirrored into a saved block (+0x38) on commit.
 * The self-relative get written as a ternary gives `add; bne; li 0` and a separate cmplwi cr6 null test;
 * the if-form (`t = 0; if (off != -1) t = base + off;`) gives `add.` instead.
 */
#include "vx1_vector.h"
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm);
#ifdef _MSC_VER
#pragma intrinsic(__vsldoi)
#endif

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct CamF3 { float x, y, z; } CamF3;
typedef struct CamRel { int off; } CamRel;

/* Published camera node (reached through CamTracker.ref). */
typedef struct CamNode {
    char pad0[4];
    CamF3 a;                      /* +0x04 888B19F8 888B1AE0 */
    CamF3 b;                      /* +0x10 888B19F8 888B1AE0 */
    char pad1c[0xc];
    float f28;                    /* +0x28 888B1AE0 */
    float f2c;                    /* +0x2C 888B1AE0 */
    char pad30[0x64];
    u8 dirty;                     /* +0x94 888B1960 */
    u8 visible;                   /* +0x95 888B1960 */
    char pad96[0x22];
    u8 b8;                        /* +0xB8 888B0AF8 */
    float bc, c0;                 /* +0xBC 888B0AF8 */
    u8 c4;                        /* +0xC4 888B0AF8 */
    float c8, cc;                 /* +0xC8 888B0AF8 */
    CamF3 d0;                     /* +0xD0 888B0AF8 */
    CamF3 dc;                     /* +0xDC 888B0AF8 */
    u8 e8;                        /* +0xE8 888B0AF8 */
} CamNode;

/* Parameter block for 0x888B0AF8. */
typedef struct CamParams {
    u8 b0; float f4; float f8; u8 bc; float f10; float f14; u8 b18; char pad19[7];
    __vector4 v20; __vector4 v30;
} CamParams;

typedef struct CamTracker CamTracker;
typedef struct CamTrackerVtbl {
    void *slot[7];
    u8 (*is_active)(CamTracker *self); /* +0x1C 888B14F0 */
} CamTrackerVtbl;

struct CamTracker {
    CamTrackerVtbl *vt;           /* +0x00 */
    char pad4[4];
    int ref;                      /* +0x08 self-relative CamRel* */
    union {
        float cur[10];            /* +0x0C 888B1960 */
        struct {
            CamF3 a;              /* +0x0C */
            CamF3 b;              /* +0x18 */
            float f24, f28, f2c;
            float f30;            /* +0x30 888B1AE0 */
        } s;
    } u;
    u8 f34, f35, f36, f37;        /* +0x34 change flags */
    float saved[10];              /* +0x38 888B1960 */
    char pad60[0x10];
    float *out70;                 /* +0x70 888B1628 */
    float *out;                   /* +0x74 888B14F0 */
    char pad78[4];
    u8 f7c;                       /* +0x7C 888B1AE0 */
};

extern char *lbl_88D45964;
extern void ts4_ptr_vec_add_unique_888AE990(char *self, u32 key);

static __inline CamNode *cam_rel_node(int ref)
{
    CamRel *r = (CamRel *)(long)ref;
    return (r->off != -1) ? (CamNode *)((char *)r + r->off) : 0;
}

static __inline CamNode *cam_target(CamTracker *self)
{
    if (self->ref == 0)
        return 0;
    return cam_rel_node(self->ref);
}

static __inline CamF3 cam_f3(__vector4 v)
{
    CamF3 r;
    __stvewx(__vspltw(v, 0), &r, 0);
    __stvewx(__vspltw(v, 1), &r, 4);
    __stvewx(__vspltw(v, 2), &r, 8);
    return r;
}

static __inline void cam_store_f3(CamF3 *dst, __vector4 v)
{
    __stvewx(__vspltw(v, 0), dst, 0);
    __stvewx(__vspltw(v, 1), dst, 4);
    __stvewx(__vspltw(v, 2), dst, 8);
}

static __inline __vector4 cam_load3(const CamF3 *p)
{
    __vector4 lo = __lvlx(p, 0);
    __vector4 hi = __lvrx(p, 12);
    hi = __vsldoi(hi, hi, 4);
    return __vor(lo, hi);
}

static __inline void cam_sub3(CamF3 *r, const CamF3 *a, const CamF3 *b)
{
    __vector4 d = __vsubfp(cam_load3(a), cam_load3(b));
    __stvewx(__vspltw(d, 0), r, 0);
    __stvewx(__vspltw(d, 1), r, 4);
    __stvewx(__vspltw(d, 2), r, 8);
}

/* Refined-rsqrt length with the zero case selected through vcmpeqfp/vsel. */
static __inline float cam_len3(const CamF3 *p)
{
    __vector4 v = cam_load3(p);
    __vector4 half = __vcfsx(__vspltisw(1), 1);
    __vector4 zero = __vspltisw(0);
    __vector4 len_sq = __vmsum3fp(v, v);
    __vector4 r = __vrsqrtefp(len_sq);
    __vector4 is_zero = __vcmpeqfp(len_sq, zero);
    __vector4 step = __vnmsubfp(__vmulfp(len_sq, half), __vmulfp(r, r), half);
    Vx1Vec o;
    r = __vmaddfp(r, step, r);
    o.v = __vsel(__vmulfp(len_sq, r), len_sq, is_zero);
    return o.v.v[0];
}

/* max(a, b) as an fsel against a named zero (mfcr/lfsx table select in the target). */
static const float kZero = 0.0f;
static __inline float cam_max(float a, float b) { return (a - b >= kZero) ? a : b; }

static __inline void cam_set_u8(u8 *dst, u8 v) { if (v != *dst) *dst = v; }
static __inline void cam_set_f(float *dst, float v) { if (v != *dst) *dst = v; }

/* 0x888B0AF8: copy changed parameters into the node (no -1 check on the self-relative offset). */
void ts4_cam_tracker_set_params_888B0AF8(CamTracker *self, const CamParams *p)
{
    if (self->ref != 0) {
        CamRel *r = (CamRel *)(long)self->ref;
        CamNode *t = (CamNode *)((char *)r + r->off);
        cam_set_u8(&t->b8, p->b0);
        cam_set_f(&t->bc, p->f4);
        cam_set_f(&t->c0, p->f8);
        cam_set_u8(&t->c4, p->bc);
        cam_set_f(&t->c8, p->f10);
        cam_set_f(&t->cc, p->f14);
        cam_set_u8(&t->e8, p->b18);
        {
            CamF3 v = cam_f3(p->v20);
            t->d0.x = v.x; t->d0.y = v.y; t->d0.z = v.z;
            v = cam_f3(p->v30);
            t->dc.x = v.x; t->dc.y = v.y; t->dc.z = v.z;
        }
    }
}

/* 0x888B14F0: when active, *out = |b - a| + bias. */
void ts4_cam_tracker_update_distance_888B14F0(CamTracker *self, float bias)
{
    if (self->vt->is_active(self) && self->out != 0) {
        CamF3 d = self->u.s.b;
        cam_sub3(&d, &d, &self->u.s.a);
        *self->out = cam_len3(&d) + bias;
    }
}

/* 0x888B1628: when active, *out70 = max(|b - a| - bias, 0). */
void ts4_cam_tracker_update_gap_888B1628(CamTracker *self, float bias)
{
    if (self->vt->is_active(self) && self->out70 != 0) {
        CamF3 d = self->u.s.b;
        cam_sub3(&d, &d, &self->u.s.a);
        *self->out70 = cam_max(cam_len3(&d) - bias, 0.0f);
    }
}

/* 0x888B1960: flag the node dirty/visible, snapshot the current block and queue the tracker. */
void ts4_cam_tracker_commit_888B1960(CamTracker *self)
{
    CamNode *t = cam_target(self);
    if (t == 0)
        return;
    t->dirty = 1;
    t->visible = 1;
    {
        float *d = self->saved;
        const float *c = self->u.cur;
        d[0] = c[0];
        d[1] = c[1];
        d[2] = c[2];
        d[3] = c[3];
        d[4] = c[4];
        d[5] = c[5];
        d[6] = c[6];
        d[7] = c[7];
        d[8] = c[8];
        d[9] = c[9];
    }
    ts4_ptr_vec_add_unique_888AE990(lbl_88D45964, (u32)(long)self);
}

/* 0x888B19F8: set points a and b on the node and the tracker. */
void ts4_cam_tracker_set_points_888B19F8(CamTracker *self, __vector4 a, __vector4 b)
{
    if (self->ref != 0) {
        CamNode *t = cam_rel_node(self->ref);
        CamF3 ta = cam_f3(a);
        CamF3 tb;
        t->a.x = ta.x; t->a.y = ta.y; t->a.z = ta.z;
        tb = cam_f3(b);
        t->b.x = tb.x; t->b.y = tb.y; t->b.z = tb.z;
        cam_store_f3(&self->u.s.a, a);
        cam_store_f3(&self->u.s.b, b);
        self->f34 = 1;
        self->f35 = 1;
        self->f36 = 1;
    }
}

/* 0x888B1AE0: as 0x888B19F8 plus a scalar: s1 when f7c is set (node +0x2C), else s0 (node +0x28). */
void ts4_cam_tracker_set_points_scalar_888B1AE0(CamTracker *self, __vector4 a, __vector4 b, float s0, float s1)
{
    if (self->ref != 0) {
        CamNode *t = cam_rel_node(self->ref);
        CamF3 ta = cam_f3(a);
        CamF3 tb;
        t->a.x = ta.x; t->a.y = ta.y; t->a.z = ta.z;
        tb = cam_f3(b);
        t->b.x = tb.x; t->b.y = tb.y; t->b.z = tb.z;
        if (self->f7c)
            t->f2c = s1;
        else
            t->f28 = s0;
        cam_store_f3(&self->u.s.a, a);
        cam_store_f3(&self->u.s.b, b);
        if (self->f7c)
            self->u.s.f30 = s1;
        else
            self->u.s.f30 = s0;
        self->f34 = 1;
        self->f35 = 1;
        self->f36 = 1;
        self->f37 = 1;
    }
}
