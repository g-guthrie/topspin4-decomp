/* Swing_DLL.xex 0x887EC8C0: allocate a 0x60-byte node (ts4_node_dispatch_with_target_88613268, align 8, pool 2),
 * default-construct it (key 0x629B9E5B, everything else zero), then set key = *key, a, b. Returns 0 when the
 * allocation fails. Byte match on LTCG /Oc + pool primer (nmo5 2026-12-02): the early `if (!n) return 0;` gives the
 * key load the freed zero register r11, and the +0x18 tail word is cleared through a pointer to the field. */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef decltype(sizeof(0)) q5s_nmo5_size_t;
extern "C" void *lbl_88D45B38;
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);

struct Q5sNmo5Node60Tail {
    u32 e14, e18, e1c;
    unsigned char f20, f21, f22;
    Q5sNmo5Node60Tail() { e14 = 0; { u32 *p = &e18; *p = 0; } e1c = 0; f20 = 0; f21 = 0; f22 = 0; }
};
struct Q5sNmo5Node60Stamp {
    u64 g28;
    u32 h30;
    unsigned char i34;
    Q5sNmo5Node60Stamp() { g28 = 0; h30 = 0; i34 = 0; }
};
struct Q5sNmo5Node60 {
    u32 key;
    void *a;
    void *b;
    u32 c;
    unsigned char d;
    Q5sNmo5Node60Tail t;
    Q5sNmo5Node60Stamp s;
    char pad_0038[0x28];
    Q5sNmo5Node60() { key = 0x629B9E5Bu; a = 0; b = 0; c = 0; d = 0; }
    static void *operator new(q5s_nmo5_size_t sz)
    {
        return ts4_node_dispatch_with_target_88613268(lbl_88D45B38, (u32)sz, 8, 0, 2);
    }
};

extern "C" Q5sNmo5Node60 *ts4_anlz_node60_create_887EC8C0(void *b, void *a, const u32 *key)
{
    Q5sNmo5Node60 *n = new Q5sNmo5Node60;
    if (!n) return 0;
    u32 k = *key;
    n->b = b;
    n->a = a;
    n->key = k;
    return n;
}
