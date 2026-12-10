/* nearmiss: 16 off (perm best 16, 190 candidates); blocker: the two by-value vec3 locals take swapped stack slots (target a at 0x60, b at 0x70 sharing the scoped name-handle temp; candidate a at 0x70) and the tail-word registers r10/r9 are swapped, the same blocker as the standalone sister body 0x888DC320 (drafts/q5s_world_888dc320_nearmiss.c). Tried: declaration order, nested scopes, pair struct (frame +0x10), C++ ctor temporaries with the ternary as argument (28 off), forceinline send helper (get call hoisted, 71 off).
 * 0x888E1258: resolve the named float (lbl_880DAB40 when mode +0x1C is 0xF5BF4F97, else lbl_880DABC8), send the view pair (360,94,5)/(0,94,-85 or -115) and the standard vectors scaled by the named float.
 * LTCG /Oc: --context src/xbox360/fk6_000.c src/xbox360/t1_000.c flags(/Ob1):src/xbox360/q5_gameplay_vec3_forward.c flags(/Ob1):src/xbox360/q5s_nm_888d9420.c src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct V3 { float x, y, z; } V3;
typedef struct Settings { char pad_000[0x1e8]; unsigned char wide; } Settings;
typedef struct Ref { u32 a, b, c; } Ref;
typedef struct Self { char pad[0x1c]; u32 mode; } Self;
extern Settings *lbl_88D45A60;
extern const float g_ts4_event_value;
extern const char lbl_880DAB40[];
extern const char lbl_880DABC8[];
extern void ts4_vec3_pair_hash_5392b268_888D93B8(void *self, V3 a, V3 b);
extern void ts4_send_vectors_5392B268_888D9420(void *self, float k);
extern Ref *ts4_if_set_u32_off0_8862BE08(Ref *out, const char *name);
extern float ts4_if_get_u32_off0_8816CCE0(Ref *r);
static __forceinline u8 ref_invalid(Ref *h) { if (h->a == 0 || h->b == 0xFFFFF) return 1; return 0; }
void f(Self *self)
{
    Ref h;
    V3 b, a;
    h.a = 0; h.c = 0; h.b = 0xFFFFF;
    if (self->mode == 0xF5BF4F97) {
        Ref tmp;
        h = *ts4_if_set_u32_off0_8862BE08(&tmp, lbl_880DAB40);
    } else {
        Ref tmp;
        h = *ts4_if_set_u32_off0_8862BE08(&tmp, lbl_880DABC8);
    }
    if (!ref_invalid(&h))
        ts4_if_get_u32_off0_8816CCE0(&h);
    a.y = 94.0f;
    a.x = 360.0f;
    a.z = 5.0f;
    if (lbl_88D45A60->wide)
        b.z = -85.0f;
    else
        b.z = -115.0f;
    b.y = 94.0f;
    b.x = g_ts4_event_value;
    ts4_vec3_pair_hash_5392b268_888D93B8(self, a, b);
    ts4_send_vectors_5392B268_888D9420(self, ts4_if_get_u32_off0_8816CCE0(&h));
}
