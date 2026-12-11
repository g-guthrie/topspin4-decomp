/* nearmiss: 19 off, same size; concrete blocker: the xor tree is reassociated. The target computes ((h<<5) ^ (fold & 0xFF)) ^ (rnd>>24); cl groups (fold ^ rnd>>24) first and schedules x ^= x<<17 ahead of the s.fc chain step. Tried 9 expression forms and perm_auto (207 candidates, single worker). The fill callee ts4_call_seq_fn_885820B0_88885308 is still unmatched (fam4 placeholder); once its real out-struct type is known the hash fields may be byte or bitfield members, which changes the tree. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Ts4Rng { u32 pad_00; u32 xs; u32 lcg; } Ts4Rng;
typedef struct GameGlobals { u8 pad[0x228]; Ts4Rng rng; } GameGlobals;
extern GameGlobals *lbl_88D45B1C;
typedef struct GlueSessionInfo { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } GlueSessionInfo;
void ts4_call_seq_fn_885820B0_88885308(GlueSessionInfo *out);


u32 ts4_glue_session_hash_8883E3A0(void)
{
    GlueSessionInfo s;
    u32 h, rnd, x, l;
    Ts4Rng *r;
    s.f0 = 0; s.f4 = 0; s.f8 = 0; s.fc = 0; s.f10 = 0; s.f14 = 0; s.f18 = 0; s.f1c = 0;
    ts4_call_seq_fn_885820B0_88885308(&s);
    h = (s.f0 - 1) << 4;
    h = (h ^ s.f4) << 5;
    h = (h ^ s.fc) << 5;
    h = (h ^ s.f10) << 6;
    h = (h ^ s.f14) << 6;
    h = (h ^ (s.f18 & ~7u)) << 5;
    r = &lbl_88D45B1C->rng;
    x = r->xs;
    x ^= x >> 15;
    l = r->lcg * 0x10DCD;
    r->lcg = l;
    x ^= x << 17;
    r->xs = x;
    rnd = l ^ x;
    h ^= (rnd ^ (rnd >> 8) ^ (rnd >> 16)) & 0xFF;
    h ^= rnd >> 24;
    return h;
}
