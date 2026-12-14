/*
 * Player animation component start-up (Swing_DLL.xex, MSVC 16.00.10224.00 /O2 /Oi).
 *
 * 0x8864AC98: the component's Init(node). After the base init (fn_88627EC0) it caches the
 * service 0x642C8847, then looks up two children of its XData node by key:
 *   - key 0x681BDB25: when present, resolves its 0x7521D5E0 child to the skeleton (vtable slot 0x50
 *     of the child's object) and hands it to fn_88648998, the mirror set-up of the component's
 *     mirror block (vtable slot 0x2C): left/right bone partner map from the 71-row name-pair table at
 *     0x880C88E0, per-bone quaternion sign masks, the B_Spine/B_Spine1/B_Spine2/B_LeftHand/
 *     B_RightHand/B_Racket_Handle indices and the special bone list {B_Hips, B_Racket_Handle,
 *     B_Prop1, B_Prop2} (docs/racket-and-hand-pose.md section 1);
 *   - key 0x5E725030: passed with the component's first configuration word to ts4_call_xdata_8864A848.
 * The second branch tests the first handle again (the original does; kept as is).
 *
 * Callees are named as the matching split names them (fix_refs.py maps placeholders).
 */
typedef unsigned long u32;
typedef unsigned char u8;

typedef struct Ts4HandleRef { void **obj; u32 id; u32 extra; } Ts4HandleRef;

typedef struct Rm2AnimComp Rm2AnimComp;
typedef struct Rm2AnimCompVt {
    void *slot[10];
    void *(*get_xdata_target)(Rm2AnimComp *self);   /* +0x28 */
    void *(*get_mirror)(Rm2AnimComp *self);         /* +0x2C */
} Rm2AnimCompVt;
struct Rm2AnimComp {
    const Rm2AnimCompVt *vt;
    char pad04[0x1C - 0x04];
    void **cfg;                                     /* +0x1C */
    char pad20[0x38 - 0x20];
    void *service;                                  /* +0x38 */
};
typedef struct Rm2Mirror { char pad[8]; u32 state; } Rm2Mirror;
typedef void *(*Rm2ResolveFn)(void *obj, Ts4HandleRef *h, u32 id, int flag);

extern void fn_88627EC0(Rm2AnimComp *self, Ts4HandleRef node);
extern void *ts4_find_service(u32 hash);
extern Ts4HandleRef *ts4_handle_forward_88610A48(Ts4HandleRef *out, Ts4HandleRef *src, const u32 *key);
extern Ts4HandleRef *ts4_handle_forward_88150770(Ts4HandleRef *out, Ts4HandleRef *src, const u32 *key);
extern void fn_88648998(Rm2Mirror *mirror, void *skeleton);
extern void ts4_call_xdata_8864A848(void *target, Rm2AnimComp *self, Ts4HandleRef node, void *cfg);

static __inline u8 rm2_handle_is_null(const Ts4HandleRef *h)
{
    return h->obj == 0 || h->id == 0xFFFFF;
}

/* Swing_DLL.xex 0x8864AC98 */
void ts4_anim_component_init_mirror_8864AC98(Rm2AnimComp *self, Ts4HandleRef node)
{
    u32 k_skel, k_resolve, k_xdata;
    Ts4HandleRef skel_node, xdata_node, resolved;
    fn_88627EC0(self, node);
    self->service = ts4_find_service(0x642C8847);
    k_skel = 0x681BDB25;
    ts4_handle_forward_88610A48(&skel_node, &node, &k_skel);
    if (!rm2_handle_is_null(&skel_node)) {
        Rm2Mirror *mirror = (Rm2Mirror *)self->vt->get_mirror(self);
        Ts4HandleRef *r;
        void *skeleton;
        k_resolve = 0x7521D5E0;
        r = ts4_handle_forward_88150770(&resolved, &skel_node, &k_resolve);
        skeleton = ((Rm2ResolveFn)((void **)*r->obj)[20])(r->obj, r, r->id, 1);
        mirror->state = 0;
        fn_88648998(mirror, skeleton);
    }
    k_xdata = 0x5E725030;
    ts4_handle_forward_88610A48(&xdata_node, &node, &k_xdata);
    if (!rm2_handle_is_null(&skel_node)) {
        void *target = self->vt->get_xdata_target(self);
        ts4_call_xdata_8864A848(target, self, xdata_node, *self->cfg);
    }
}
