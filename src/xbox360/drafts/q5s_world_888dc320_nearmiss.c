/* nmo6 2026-12-02: direct t.a/t.b args, pb copied before pa, the inline pointer wrapper, nested scopes (lever W): all 6 off; pointer copies *pa/*pb: 21. */
/* nearmiss: 6 off (LTCG /Oc with contexts flags(/Ob1):q5_gameplay_vec3_forward.c, flags(/Ob1):q5s_nm_888d9420.c, pp1_pool_primer.c; plain /Oc with pool externs gives the same 6); blocker: register numbering of the two by-value vec3 tail words - target allocates a's word first (lwz r10,0x58; rldicr r5 before mr r3), every source form allocates b's first (r10 for 0x68). Tried: separate locals (a lands at 0x60: 14 off), pair struct (slots right), inline pointer/value wrappers, named copies in both orders, C++ ctor form, unprototyped callee, perm_auto 87 candidates. */
/* 0x888DC320: world send of the camera-side view vectors. Hashes the pair (360, 94, 5) and
 * (0, 94, z) with ts4_vec3_pair_hash_5392b268_888D93B8, where z is -85 when the byte at +0x1E8 of
 * the settings object lbl_88D45A60 is set and -115 otherwise, then sends the standard vectors scaled
 * by k. 12-byte values pass by value in GPR pairs.
 * LTCG route (/Oc, pool primer): the constants are literals pooled in g_ts4_script_constants. */
typedef struct Q5sWorldSendView_V3 { float x, y, z; } Q5sWorldSendView_V3;
typedef struct Q5sWorldSendView_Settings {
    char pad_000[0x1e8];
    unsigned char wide; /* +0x1E8 */
} Q5sWorldSendView_Settings;

extern Q5sWorldSendView_Settings *lbl_88D45A60;
extern const float g_ts4_event_value; /* 0.0f */
extern void ts4_vec3_pair_hash_5392b268_888D93B8(void *self, Q5sWorldSendView_V3 a, Q5sWorldSendView_V3 b);
extern void ts4_send_vectors_5392B268_888D9420(void *self, float k);

static __inline void q5s_send_view_pair(void *self, const Q5sWorldSendView_V3 *a, const Q5sWorldSendView_V3 *b)
{
    ts4_vec3_pair_hash_5392b268_888D93B8(self, *a, *b);
}

/* Swing_DLL.xex 0x888DC320 */
void ts4_world_send_view_vectors_888DC320(void *self, float k)
{
    struct { Q5sWorldSendView_V3 a; float wa; Q5sWorldSendView_V3 b; float wb; } t;
    t.a.x = 360.0f;
    t.a.y = 94.0f;
    t.a.z = 5.0f;
    if (lbl_88D45A60->wide)
        t.b.z = -85.0f;
    else
        t.b.z = -115.0f;
    t.b.y = 94.0f;
    t.b.x = g_ts4_event_value;
    {
        Q5sWorldSendView_V3 pa = t.a;
        Q5sWorldSendView_V3 pb = t.b;
        ts4_vec3_pair_hash_5392b268_888D93B8(self, pa, pb);
    }
    ts4_send_vectors_5392B268_888D9420(self, k);
}
