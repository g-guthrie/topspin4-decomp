/* 0x8863C218 (LTCG /Oc): bind an XData handle to an object's self-relative node and publish an index.
 * The node (object +0xAC, -1 = none) stores the handle at +0x1C; a linked node (+0x38) takes the handle of
 * the table entry found by its key (+0x34) instead. From that handle: child 0x4177D348 / 0x1F2D511C (created
 * with value 0 when missing), then the 0x9BD0BE71 value handle, kept in node +0x28. The value becomes
 * owner->+0x488->+0x30 + 2 (0 when lbl_88D45B05 is set); when it changed, {handle, value} is queued at
 * owner +0x240.
 * Matching notes: the -1 test reads obj->rel, the node address re-reads it through a pointer (the target
 * loads twice); the new value lives in its own local (val) and is copied to the address-taken v; in the
 * create branch v = 0 is stored between the call and the handle copy; the null handle is written f0, f8, f4. */
typedef unsigned int u32; typedef unsigned char u8;
typedef struct Out { void *f0; u32 f4, f8; } Out;
typedef struct Ev { Out h; u32 v; } Ev;
typedef struct Node { char p00[0x1c]; Out h; Out x; u32 key; u8 linked; } Node;
typedef struct Obj { char p00[0xac]; int rel; } Obj;
typedef struct Entry { char p00[0x24]; Out h; } Entry;
typedef struct Inner { char p00[0x30]; int count; } Inner;
typedef struct Self { char p00[0x240]; char list[0x248]; Inner *p488; } Self;
extern "C" void *lbl_88D45A60;
extern "C" u8 lbl_88D45B05;
extern "C" Entry *fn_88779330(void *o, const u32 *key);
extern "C" Out *ts4_handle_forward_88610A48(Out *, Out *, u32 *);
extern "C" Out *ts4_handle_forward_88610778(Out *, Out *, u32 *);
extern "C" Out *ts4_handle_forward_88150770(Out *, Out *, u32 *);
extern "C" Out *ts4_init_range_and_run_service_opt_881644F0(Out *, Out *, u32 *, u32);
extern "C" void ts4_get_u32_off0_8822AFE8(Out *p, const void *src);
extern "C" int ts4_gp0_xdata_get_int32_88163D18(Out *p);
extern "C" void ts4_if_get_u32_off8_8827A370(void *list, Ev *e);
static inline bool is_null(const Out *h) { return h->f0 == 0 || h->f4 == 0xfffff; }
extern "C" void ts4_node_bind_handle_publish_8863C218(Self *self, Obj *obj, Out h)
{
    u32 k1, k2, k3, k4, k5; u32 v;
    Out a88, a78, x;
    if (obj == 0) return;
    if (obj->rel == -1) return;
    int *rel = &obj->rel;
    Node *n = (Node *)((char *)rel + *rel);
    n->h = h;
    if (n->linked)
    {
        Entry *en = fn_88779330(lbl_88D45A60, &((Node *)((char *)rel + *rel))->key);
        h = en->h;
    }
    if (is_null(&h)) return;
    k1 = 0x4177D348; ts4_handle_forward_88610A48(&a88, &h, &k1);
    k2 = 0x1F2D511C; ts4_handle_forward_88610A48(&a78, &a88, &k2);
    x.f0 = 0; x.f8 = 0; x.f4 = 0xfffff;
    if (is_null(&a78)) {
        Out a98, t;
        k3 = 0x1F2D511C; a78 = *ts4_handle_forward_88610778(&a98, &a88, &k3);
        k4 = 0x9BD0BE71;
        Out *r = ts4_init_range_and_run_service_opt_881644F0(&t, &a78, &k4, 0);
        v = 0;
        x = *r;
        ts4_get_u32_off0_8822AFE8(&x, &v);
    } else {
        Out t;
        k5 = 0x9BD0BE71; x = *ts4_handle_forward_88150770(&t, &a78, &k5);
    }
    n->x = x;
    int old = ts4_gp0_xdata_get_int32_88163D18(&x);
    u32 val = 0;
    v = val;
    if (!lbl_88D45B05) { val = self->p488->count + 2; v = val; }
    ts4_get_u32_off0_8822AFE8(&x, &v);
    if (old != (int)val) {
        Ev e;
        e.h = h; e.v = val;
        ts4_if_get_u32_off8_8827A370(self->list, &e);
    }
}
