/* World subsystem, round 9: mark the selected entry of an xdata list (plain route, C++).
 * For each id handle, the matching item gets all-ones when its int32 equals `id`, else zero. The two
 * constant stores sit in the two arms of an if/else (one block-local each); a single `v = cond ? -1 : 0`
 * compiles branch-free. */
typedef unsigned int u32; typedef unsigned char u8;
struct Q5sWorldSel_H { u32 f0, f4, f8; };
extern "C" Q5sWorldSel_H *ts4_handle_forward_88150770(Q5sWorldSel_H *out, Q5sWorldSel_H *in, u32 *key);
extern "C" Q5sWorldSel_H *ts4_init_range_and_run_service_opt_881644F0(Q5sWorldSel_H *out, Q5sWorldSel_H *in, u32 *key, u32 count);
extern "C" int ts4_gp0_xdata_get_int32_88163D18(Q5sWorldSel_H *h);
extern "C" void ts4_get_u32_off0_8822AFE8(Q5sWorldSel_H *h, const int *v);
static inline u8 q5s_world_sel_null(const Q5sWorldSel_H *h) { return h->f0 == 0 || h->f4 == 0x000FFFFFu; }
struct Q5sWorldSel_Vec { Q5sWorldSel_H *b, *e, *cap; inline int size() const { return (int)(e - b); } };
struct Q5sWorldSel {
    char p0[0x20]; Q5sWorldSel_Vec items; Q5sWorldSel_Vec ids; char p38[4]; int cur;
};
extern "C" void ts4_world_select_item_888C8EB8(Q5sWorldSel *self, int id)
{
    int n = self->ids.size();
    if (n > 0 && n <= self->items.size()) {
        for (int i = 0; i < n; i++) {
            Q5sWorldSel_H cur = self->items.b[i];
            u32 k = 0x64A3FDE0u;
            u32 k2;
            Q5sWorldSel_H o;
            ts4_handle_forward_88150770(&o, &cur, &k);
            if (q5s_world_sel_null(&o)) {
                Q5sWorldSel_H tmp;
                k2 = 0x64A3FDE0u;
                o = *ts4_init_range_and_run_service_opt_881644F0(&tmp, &cur, &k2, 4);
            }
            u32 k3 = 0x634DE3B3u;
            Q5sWorldSel_H o2;
            ts4_handle_forward_88150770(&o2, &self->ids.b[i], &k3);
            if (!q5s_world_sel_null(&o2)) {
                int r = ts4_gp0_xdata_get_int32_88163D18(&o2);
                if (r == id) { int v = -1; ts4_get_u32_off0_8822AFE8(&o, &v); }
                else { int v = 0; ts4_get_u32_off0_8822AFE8(&o, &v); }
            }
        }
    }
    self->cur = id;
}
