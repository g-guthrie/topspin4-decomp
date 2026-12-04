/* nearmiss: 35 off (LTCG /Oc); blocker: stack slots of r/t swapped (target r=0x80, t=0x90) and g_ts4_event_value must load directly into f31 after the first forward+get call; perm best 35. */
/* Q5S pub: XData value resets. LTCG route (/Oc). */
typedef unsigned int u32;
typedef struct Q5sPubXNode Q5sPubXNode;
typedef struct Q5sPubXRef { Q5sPubXNode *node; u32 offset; u32 extra; } Q5sPubXRef;
typedef struct Q5sPubXNodeVt { void *s[10]; void *(*get)(Q5sPubXNode *n, Q5sPubXRef *r, u32 offset, u32 size); } Q5sPubXNodeVt;
struct Q5sPubXNode { Q5sPubXNodeVt *vt; };

typedef struct Q5sPubLoadMgr { char pad00[0x78]; float f78; } Q5sPubLoadMgr;

extern const char lbl_880D8948[];
extern const char lbl_880D89B8[];
extern const char lbl_880D8A30[];
extern const float g_ts4_event_value;
extern void ts4_if_set_u32_off0_8862BE08(Q5sPubXRef *out, const char *path);
extern void ts4_if_set_u32_off0_8862C0E8(Q5sPubXRef *out, const char *path);
extern float ts4_if_get_u32_off0_8816CCE0(Q5sPubXRef *r);
extern Q5sPubXRef *ts4_handle_forward_88150770(Q5sPubXRef *out, Q5sPubXRef *in, u32 *key);

static void *q5s_pub_xget(Q5sPubXRef *r) { return r->node->vt->get(r->node, r, r->offset, 4); }

/* Swing_DLL.xex 0x888E6E88: cache the value at lbl_880D8948 in +0x78, zero the word at lbl_880D89B8 and the
 * floats 0xB7B2364B, 0xC0B506DD, 0x59BC5767 under lbl_880D8A30. */
void ts4_pub_reset_load_values_888E6E88(Q5sPubLoadMgr *m)
{
    Q5sPubXRef r;
    Q5sPubXRef w;
    Q5sPubXRef root;
    Q5sPubXRef t;
    u32 k1, k2, k3;
    float zero;
    ts4_if_set_u32_off0_8862BE08(&r, lbl_880D8948);
    m->f78 = ts4_if_get_u32_off0_8816CCE0(&r);
    ts4_if_set_u32_off0_8862BE08(&w, lbl_880D89B8);
    *(u32 *)q5s_pub_xget(&w) = 0;
    ts4_if_set_u32_off0_8862C0E8(&root, lbl_880D8A30);
    k1 = 0xB7B2364Bu;
    zero = g_ts4_event_value;
    *(float *)q5s_pub_xget(ts4_handle_forward_88150770(&t, &root, &k1)) = zero;
    k2 = 0xC0B506DDu;
    *(float *)q5s_pub_xget(ts4_handle_forward_88150770(&t, &root, &k2)) = zero;
    k3 = 0x59BC5767u;
    *(float *)q5s_pub_xget(ts4_handle_forward_88150770(&t, &root, &k3)) = zero;
}
