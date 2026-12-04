/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): XData mode setter (eng subsystem, Q5S round 3, solver eng8).
 * Route: LTCG (/Oc), context pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_xdata_mode.json.
 */
typedef unsigned int u32;

struct EngXStore;
struct EngXH { EngXStore *o; u32 id; u32 x8; };

extern "C" EngXH *ts4_handle_forward_88610A48(EngXH *, EngXH *, u32 *);
extern "C" EngXH *ts4_handle_forward_88150770(EngXH *, EngXH *, u32 *);
extern "C" EngXH *ts4_init_range_and_run_service_opt_881644F0(EngXH *out, EngXH *in, u32 *key, u32 count);
extern "C" int ts4_gp0_xdata_get_int32_88163D18(EngXH *h);
extern "C" void ts4_get_u32_off0_8822AFE8(EngXH *h, const u32 *v);

static inline void eng_xh_set(EngXH *h, u32 val) { u32 v = val; ts4_get_u32_off0_8822AFE8(h, &v); }
static inline bool eng_xh_null(const EngXH *h) { return h->o == 0 || h->id == 0xfffff; }

/* Swing_DLL.xex 0x8863B290: under handle h, walk 0x4177D348 / 0x1F2D511C to int value 0x9BD0BE71; unless it is
 * already 7050 set it to 7000, then set child 0x574A3859 / 0x8A877BD7 of the first child to 0 (creating it when
 * missing). Both stores go through one inline setter, so they share one stack temporary. */
extern "C" void ts4_xdata_set_mode_8863B290(EngXH h)
{
    u32 k1, k2, k3, k4, k5, k6;
    EngXH a, b, c, d, e;
    k1 = 0x4177D348; ts4_handle_forward_88610A48(&a, &h, &k1);
    k2 = 0x1F2D511C; ts4_handle_forward_88610A48(&b, &a, &k2);
    k3 = 0x9BD0BE71; ts4_handle_forward_88150770(&c, &b, &k3);
    if (ts4_gp0_xdata_get_int32_88163D18(&c) == 7050)
        return;
    eng_xh_set(&c, 7000);
    k4 = 0x574A3859; ts4_handle_forward_88610A48(&d, &a, &k4);
    k5 = 0x8A877BD7; ts4_handle_forward_88150770(&e, &d, &k5);
    if (eng_xh_null(&e)) {
        EngXH t;
        k6 = 0x8A877BD7;
        e = *ts4_init_range_and_run_service_opt_881644F0(&t, &d, &k6, 0);
    }
    eng_xh_set(&e, 0);
}
