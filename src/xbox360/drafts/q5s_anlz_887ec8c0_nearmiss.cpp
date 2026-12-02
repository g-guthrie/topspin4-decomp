/* nmo5 2026-12-02: MATCHED in src/xbox360/q5s_nmo5_nm_node60_create.cpp (LTCG /Oc + pp1): early `if (!n) return 0;` (fixes the key register r11) and the tail +0x18 cleared through a pointer to the field (lever N, fixes li r11,0 / lis order); this draft can go. Note: 0x887EC8C0 is also in eq_q5a_gameplay_small_i (equiv route only). */
/* nearmiss: 7 off (same as the eq_q5a_gameplay_small_i.c version); `li r11,0` / `lis r10,0x629b` order at the top of
   the inline ctor (target zero first) and the key reload register (target r11, ours r8). Everything else matches,
   including the 0x60 allocation size (pad), the ctor store order (sub-object ctors t/s first, then key/a/b/c/d in the
   body) and the null-checked return. Blocker: scheduling of the two ctor constants; tried member-init vs body
   assignment, Hash key class, ctor with arguments, Set() member, statement orders, LTCG with auto-context, perm_auto
   (881 candidates). Odds improve when another user of this 0x60 node class (same allocator call, pool 2) is matched
   and shows the real constructor/key type.
   0x887EC8C0: allocate a 0x60-byte node (ts4_node_dispatch_with_target_88613268, align 8, pool 2), default-construct
   it (key 0x629B9E5B, everything else zero), then set key = *key, a, b. */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef decltype(sizeof(0)) ts4_size_t;
extern "C" void *lbl_88D45B38;
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
struct Node60Tail { u32 e14, e18, e1c; unsigned char f20, f21, f22;
    Node60Tail() : e14(0), e18(0), e1c(0), f20(0), f21(0), f22(0) {} };
struct Node60Stamp { u64 g28; u32 h30; unsigned char i34;
    Node60Stamp() : g28(0), h30(0), i34(0) {} };
struct Node60 {
    u32 key; void *a; void *b; u32 c; unsigned char d; Node60Tail t; Node60Stamp s; char pad_0038[0x28];
    Node60() { key = 0x629B9E5Bu; a = 0; b = 0; c = 0; d = 0; }
    static void *operator new(ts4_size_t sz) { return ts4_node_dispatch_with_target_88613268(lbl_88D45B38, (u32)sz, 8, 0, 2); }
};
extern "C" Node60 *ts4_anlz_node60_create_887EC8C0(void *b, void *a, const u32 *key)
{
    Node60 *n = new Node60;
    if (n) {
        u32 k = *key;
        n->b = b;
        n->a = a;
        n->key = k;
        return n;
    }
    return 0;
}
