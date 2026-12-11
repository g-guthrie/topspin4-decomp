/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - world: apply a saved packet.
 * Byte-matched with tools/fn_check.py (/Oc). Replaces the equivalence-tier copy
 * ts4_save_apply_packet_888DDD70 in eq_q5a_gameplay_small_j.c. */
typedef unsigned int u32;

extern void *lbl_88D45B38;
extern void *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a, u32 b);
extern unsigned char ts4_world_read_profile_settings_888CFE38(u32 id, u32 *packet);
extern void ts4_format_save_dir_88866980(u32 id, char *out, u32 size);
extern void fn_8862A1F0(void *mgr, const u32 *data, u32 size, const char *dir);
extern void ts4_registry_dispatch_888860A0(void *p);

/* Swing_DLL.xex 0x888DDD70: load the saved packet for id (888CFE38) into a 3000-byte buffer;
 * when its kind matches, format the save directory (88866980) and apply the payload (8862A1F0);
 * free the buffer and return whether it was applied.
 * The buffer pointer itself is the read cursor and is rewound (`subi r31,r31,8`) before the free.
 * Callers use the fn_ name. */
unsigned char fn_888DDD70(u32 id, int kind)
{
    char dir[0x200];
    unsigned char ok = 0;
    void *mgr = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    u32 *p = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 3000, 1, 0, 0);
    if (ts4_world_read_profile_settings_888CFE38(id, p)) {
        u32 k = *p++;
        u32 size = *p++;
        if (kind == (int)k) {
            ts4_format_save_dir_88866980(id, dir, 0x200);
            fn_8862A1F0(mgr, p, size, dir);
            ok = 1;
        }
        p -= 2;
    }
    ts4_registry_dispatch_888860A0(p);
    return ok;
}
