/* nmo5 2026-12-02: note the body below gives 12 off (size 0x120) on LTCG /Oc with or without pp1; the 7-off form is v = (u32)q5s_pub_xd_bool(on). v = (u32)-(int)(on == 1) gives 5 off: addi r4/r3 then land in the target slots, but the select is branchless (subi/cntlzw/extrwi/neg) where the target branches (li -1; beq; li 0). Also tried: lever N on v (12/7), if/else and t-local forms (13), int helper (10), (u32)(on == 1 ? -1 : 0) (10), __int64 ternary (7), by-value inline/forceinline set(h, u32 v) with each value form (same counts). */
/* nearmiss: 7 off (LTCG /Oc); blocker: target schedules addi r4,r1,0x58 / addi r3,r1,0x60 before the cmplwi+select, ours after the stw; comma expr, pointer locals, C++ const& param, early-return and perm_auto (78 candidates) did not move them. */
#ifndef _MSC_VER
#define __int64 long long
#endif
/* Q5S pub: XData value publishers. LTCG route (/Oc). Handles are {node, offset (0xFFFFF = none), extra}. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sPubXdOut { void *node; u32 offset; u32 extra; } Q5sPubXdOut;

extern const char lbl_880DAA40[];
extern void ts4_if_set_u32_off0_8862C0E8(Q5sPubXdOut *out, const char *path);
extern Q5sPubXdOut *ts4_handle_forward_88150770(Q5sPubXdOut *out, Q5sPubXdOut *in, u32 *key);
extern Q5sPubXdOut *ts4_init_range_and_run_service_opt_881644F0(Q5sPubXdOut *out, Q5sPubXdOut *in, u32 *key, u32 count);
extern void ts4_get_u32_off0_8822AFE8(Q5sPubXdOut *h, const u32 *value);

static u8 q5s_pub_xd_null(const Q5sPubXdOut *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

static __int64 q5s_pub_xd_bool(u8 on)
{
    if (on == 1)
        return -1;
    return 0;
}

/* Swing_DLL.xex 0x888E14C0: resolve the path at lbl_880DAA40, find or create child 0x64A3FDE0 and write
 * -1 when `on` is 1, else 0. */
void ts4_pub_set_flag_64A3FDE0_888E14C0(u8 on)
{
    Q5sPubXdOut root;
    Q5sPubXdOut h;
    u32 k1, k2, v;
    ts4_if_set_u32_off0_8862C0E8(&root, lbl_880DAA40);
    if (q5s_pub_xd_null(&root))
        return;
    k1 = 0x64A3FDE0u;
    ts4_handle_forward_88150770(&h, &root, &k1);
    if (q5s_pub_xd_null(&h) == 1) {
        Q5sPubXdOut t;
        k2 = 0x64A3FDE0u;
        h = *ts4_init_range_and_run_service_opt_881644F0(&t, &root, &k2, 0);
    }
    if (q5s_pub_xd_null(&h))
        return;
    v = on == 1 ? 0xFFFFFFFFu : 0;
    ts4_get_u32_off0_8822AFE8(&h, &v);
}
