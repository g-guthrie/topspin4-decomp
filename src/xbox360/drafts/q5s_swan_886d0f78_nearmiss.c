/* nearmiss: ~73 off (perm_auto best 64); blocker: the scheduler hoists the pool lis and the g_ts4_event_value lis
 * early and keeps a value in r31 (saved register), the target has no saved register and stores in member order.
 * Dead addi r10,r3,0x58 (DA1 helper) is reproduced. */
/* 0x886D0F78: tracker sub-object (owner +0x30) constructor, the counterpart of 0x886D0EB0
 * (q5s_icf_tracker_dtor.c). Members: three empty u32 vectors at +0x34/+0x40/+0x4C, an owned-pointer
 * holder at +0x58 (vtable 0x880D75FC), shells at +0x74 / +0x90 / +0xA0 and the u32 vector at +0xD4.
 * The +0xA0 and +0x74 classes have identical vtables folded to 0x880D6B70 (/OPT:ICF): see the dtor. */
extern char lbl_880F3790[];
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];
extern char lbl_880D6B70_icf_b[];
extern char lbl_880F4460[];
extern char lbl_880D75FC[];
extern float g_ts4_event_value;
typedef struct Q5sR8Vec { unsigned *begin; unsigned *end; unsigned *cap; } Q5sR8Vec;
typedef struct Q5sR8Ptr { void *p; int w60, w64; } Q5sR8Ptr;
typedef struct Q5sR8Owned { void *vt; Q5sR8Ptr p; float f68; float f6c; int w70; } Q5sR8Owned;
typedef struct Q5sR8Shell74 { void *vt; int w[6]; } Q5sR8Shell74;
typedef struct Q5sR8Shell90 { void *vt; int w[3]; } Q5sR8Shell90;
typedef struct Q5sR8ShellA0 {
    void *vt; unsigned char ba4; unsigned char pa5[3]; float fa8; int wac; float fb0; int wb4, wb8;
} Q5sR8ShellA0;
typedef struct Q5sR8Tracker {
    void *vt;
    unsigned char pad04[0x12 - 0x04];
    unsigned char b12, b13;
    float f14, f18;
    int w1c[6];
    Q5sR8Vec s34, s40, s4c;
    Q5sR8Owned s58;
    Q5sR8Shell74 s74;
    Q5sR8Shell90 s90;
    Q5sR8ShellA0 sa0;
    unsigned char padbc[0xc4 - 0xbc];
    int wc4, wc8, wcc;
    unsigned char bd0, bd1;
    unsigned char padd2[2];
    Q5sR8Vec v;
    int we0, we4, we8, wec, wf0;
    unsigned char padf4[0x110 - 0xf4];
    unsigned char b110;
    unsigned char pad111[0x118 - 0x111];
    int w118;
} Q5sR8Tracker;
static __inline void q5s_r8_vec_init(Q5sR8Vec *v) { v->begin = 0; v->end = 0; v->cap = 0; }
static __inline void q5s_r8_ptr_init(Q5sR8Ptr *p) { p->p = 0; p->w60 = 0; p->w64 = 0; }
static __inline void q5s_r8_owned_init(Q5sR8Owned *o)
{
    o->vt = lbl_880D75FC;
    q5s_r8_ptr_init(&o->p);
    o->f6c = 60.0f;
    o->w70 = 0;
}
static __inline void q5s_r8_shell74_init(Q5sR8Shell74 *s)
{
    s->vt = ts4_vtbl_Ts4TrackerShell880D6B70;
    s->w[0] = 0; s->w[1] = 0; s->w[2] = 0; s->w[3] = 0; s->w[4] = 0; s->w[5] = 0;
}
static __inline void q5s_r8_shell90_init(Q5sR8Shell90 *s) { s->vt = lbl_880F4460; s->w[0] = 0; s->w[1] = 0; s->w[2] = 0; }
static __inline void q5s_r8_shella0_init(Q5sR8ShellA0 *s)
{
    s->vt = lbl_880D6B70_icf_b;
    s->ba4 = 0; s->fa8 = 1.0f; s->wac = 0; s->fb0 = 50.0f; s->wb4 = 0; s->wb8 = 0;
}
Q5sR8Tracker *ts4_tracker_sub30_ctor_886D0F78(Q5sR8Tracker *s)
{
    s->vt = lbl_880F3790;
    q5s_r8_vec_init(&s->s34);
    q5s_r8_vec_init(&s->s40);
    q5s_r8_vec_init(&s->s4c);
    q5s_r8_owned_init(&s->s58);
    q5s_r8_shell74_init(&s->s74);
    q5s_r8_shell90_init(&s->s90);
    q5s_r8_shella0_init(&s->sa0);
    s->wc4 = 0; s->wc8 = 0; s->wcc = 0;
    s->bd0 = 0; s->bd1 = 0;
    q5s_r8_vec_init(&s->v);
    s->we0 = 0; s->we4 = 0; s->we8 = 0;
    s->f14 = 1.0f;
    s->f18 = g_ts4_event_value;
    s->b12 = 0; s->b13 = 0;
    s->w1c[0] = 0; s->w1c[1] = 0; s->w1c[2] = 0; s->w1c[3] = 0; s->w1c[4] = 0; s->w1c[5] = 0;
    s->wec = 0; s->wf0 = 0;
    s->b110 = 0;
    s->w118 = -1;
    return s;
}
