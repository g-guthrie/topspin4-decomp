/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): online/offline readiness query (q5s pub).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_pub_ready_query.json.
 * Codegen: the net pointer at +0x2cc is compared signed (cmpwi), so it is typed int; the three cached slots are
 * addressed from lbl_88D45928 (-8/-4/0); both results are && chains so they share the li 1 / li 0 tail.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sPubXNode Q5sPubXNode;
typedef struct Q5sPubXRef { Q5sPubXNode *node; u32 offset; u32 extra; } Q5sPubXRef;
typedef struct Q5sPubXNodeVt { void *s[10]; void *(*get)(Q5sPubXNode *n, Q5sPubXRef *r, u32 offset, u32 size); } Q5sPubXNodeVt;
struct Q5sPubXNode { Q5sPubXNodeVt *vt; };

typedef struct Q5sPubNet { u8 pad[9]; u8 online; } Q5sPubNet;
typedef struct Q5sPubEngine {
    u8 pad000[8];
    u8 *blocked;          /* +0x008 */
    u8 pad00c[0x278 - 0x00c];
    int mode;             /* +0x278 */
    u8 pad27c[0x2cc - 0x27c];
    int net;              /* +0x2cc: Q5sPubNet * */
} Q5sPubEngine;
typedef struct Q5sPubBusyObj { u8 pad[0x7c]; u8 busy; } Q5sPubBusyObj;

extern Q5sPubEngine *lbl_88D45B1C;
extern Q5sPubBusyObj *lbl_88D4591C;
extern void *lbl_88D45928;  /* third of the three cached slots lbl_88D45920/24/28 */
extern const char lbl_880D41AC[];
extern const char lbl_880D8D64[];
extern const char lbl_880D8DA4[];
extern void ts4_if_set_u32_off0_8862BE08(Q5sPubXRef *out, const char *path);
extern u8 ts4_mode_ready_888EE7E8(void);

static void *q5s_pub_xget(Q5sPubXRef *r) { return r->node->vt->get(r->node, r, r->offset, 4); }

static u8 q5s_pub_online(const Q5sPubEngine *e)
{
    int n = e->net;
    if (n != 0)
        return ((Q5sPubNet *)(long)n)->online;
    return 0;
}

static u8 q5s_pub_not_busy(void)
{
    Q5sPubBusyObj *o = lbl_88D4591C;
    if (o && o->busy) return 0;
    return 1;
}

/* Swing_DLL.xex 0x888F19A8: offline, bind the three cached value slots once and require ts4_mode_ready_888EE7E8;
 * online, require an idle busy object and mode 4 or 2. Either way the result is whether *engine->blocked is 0. */
u8 ts4_pub_ready_888F19A8(void)
{
    Q5sPubEngine *e = lbl_88D45B1C;
    if (!q5s_pub_online(e)) {
        void **slots = &lbl_88D45928;
        if (!slots[-2]) {
            Q5sPubXRef r1, r2, r3;
            ts4_if_set_u32_off0_8862BE08(&r1, lbl_880D41AC);
            slots[-2] = q5s_pub_xget(&r1);
            ts4_if_set_u32_off0_8862BE08(&r2, lbl_880D8D64);
            slots[-1] = q5s_pub_xget(&r2);
            ts4_if_set_u32_off0_8862BE08(&r3, lbl_880D8DA4);
            slots[0] = q5s_pub_xget(&r3);
        }
        return ts4_mode_ready_888EE7E8() && *lbl_88D45B1C->blocked == 0;
    }
    {
        u8 idle = q5s_pub_not_busy();
        int mode = e->mode;
        return idle && (mode == 4 || mode == 2) && *e->blocked == 0;
    }
}
