/* nmo6 2026-12-02: 5 -> 2. Address-taken local copy of pi (`float pi = lbl_880C88DC; float *pp = &pi; rot.x = *pp - z;`) fixes the f0/f13 registers; left: stfs y (+0x28) is scheduled before stfs x (+0x24). Tried with it: y first, x local, z store after x/y, set3, pointer stores per field: still 2. */
/* nearmiss: 5 off; blocker: float register/store order - target loads pi (lbl_880C88DC) into f0 before the event value (g_ts4_event_value) into f13 and stores rot.x (+0x24) before rot.y (+0x28); every source order, temporaries, set helpers and perm_auto --targeted (281 candidates) keep the reversed pair.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_xdata_load_orient_881FDDD0=0x881FDDD0 --flags /Oc --include ts4_handle_forward_88610A48 --include ts4_handle_forward_88150770 --include ts4_if_get_u32_off0_8816CCE0 --context 'flags(/Ob1):src/xbox360/fam2_handle_forward.c' --context 'flags(/Ob1):src/xbox360/t1_000.c' --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
struct Q5sEngXdH { void *o; u32 id; u32 x8; };
extern "C" float ts4_if_get_u32_off0_8816CCE0(const Q5sEngXdH *h);
extern "C" Q5sEngXdH *ts4_handle_forward_88610A48(Q5sEngXdH *out, Q5sEngXdH *in, u32 *key);
extern "C" Q5sEngXdH *ts4_handle_forward_88150770(Q5sEngXdH *out, Q5sEngXdH *in, u32 *key);
extern "C" const float lbl_880C88DC;       /* pi */
extern "C" const float g_ts4_event_value;  /* 0.0f */
struct Q5sEngXdVec3 { float x, y, z; };
struct Q5sEngXdOrient {
    char pad_00[0x24];
    Q5sEngXdVec3 rot;   /* +0x24 */
    Q5sEngXdVec3 pos;   /* +0x30 */
    Q5sEngXdVec3 size;  /* +0x3c */
    char pad_48[0x68];
    unsigned char loaded; /* +0xb0 */
};
static inline bool xnull(const Q5sEngXdH &h) { return h.o == 0 || h.id == 0xfffff; }
static inline void set3(Q5sEngXdVec3 *v, float a, float b, float c) { v->x = a; v->y = b; v->z = c; }
static inline void child0(Q5sEngXdH &dst, Q5sEngXdH &h, const u32 &key) { ts4_handle_forward_88610A48(&dst, &h, (u32 *)&key); }
static inline float childf(Q5sEngXdH &h, const u32 &key) { Q5sEngXdH tmp; return ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&tmp, &h, (u32 *)&key)); }

extern "C" void ts4_xdata_load_orient_881FDDD0(Q5sEngXdOrient *self, Q5sEngXdH h)
{
    self->loaded = 1;
    if (xnull(h)) return;
    Q5sEngXdH size; child0(size, h, 0xb894a04c);
    Q5sEngXdH rot; child0(rot, h, 0x2574e181);
    Q5sEngXdH pos; child0(pos, h, 0x2d870a80);
    {
        u32 kx = 0xb7b2364b, ky = 0xc0b506dd, kz = 0x59bc5767;
        Q5sEngXdH hx, hy, hz;
        float a = 1.57079633f - ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&hx, &rot, &kx));
        a += ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&hy, &rot, &ky));
        float z = ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&hz, &rot, &kz));
        self->rot.z = a;
        self->rot.x = lbl_880C88DC - z;
        self->rot.y = g_ts4_event_value;
    }
    set3(&self->pos, childf(pos, 0x59bc5767), childf(pos, 0xb7b2364b), childf(pos, 0xc0b506dd));
    set3(&self->size, childf(size, 0xb7b2364b), childf(size, 0x59bc5767), childf(size, 0xc0b506dd));
}
