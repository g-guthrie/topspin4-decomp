/* 0x8863B178: under handle h, walk children 0x4177D348 / 0x1F2D511C to the 0x9BD0BE71 value and clear its
 * 4-byte payload (store slot 10 returns the payload pointer); then, when child 0x574A3859 of the first child is
 * a live handle, notify it with key 0x8A877BD7 through slot 27. */
typedef unsigned int u32;

struct EngXStore;
struct EngXH { EngXStore *o; u32 id; u32 x8; };
struct EngXStoreVt {
    void *s[10];
    u32 *(*payload)(EngXStore *, EngXH *, u32, u32);
    void *s11[16];
    void (*notify)(EngXStore *, EngXH *, u32 *);
};
struct EngXStore { EngXStoreVt *vt; };

extern "C" EngXH *ts4_handle_forward_88610A48(EngXH *, EngXH *, u32 *);
extern "C" EngXH *ts4_handle_forward_88150770(EngXH *, EngXH *, u32 *);

static inline bool eng_xh_null(const EngXH *h) { return h->o == 0 || h->id == 0xfffff; }

extern "C" void ts4_xdata_reset_8863B178(EngXH h)
{
    u32 k1, k2, k3, k4, k5;
    EngXH a, b, c, d;
    k1 = 0x4177D348; ts4_handle_forward_88610A48(&a, &h, &k1);
    k2 = 0x1F2D511C; ts4_handle_forward_88610A48(&b, &a, &k2);
    k3 = 0x9BD0BE71; ts4_handle_forward_88150770(&c, &b, &k3);
    *c.o->vt->payload(c.o, &c, c.id, 4) = 0;
    k4 = 0x574A3859; ts4_handle_forward_88610A48(&d, &a, &k4);
    k5 = 0x8A877BD7;
    if (!eng_xh_null(&d)) d.o->vt->notify(d.o, &d, &k5);
}
