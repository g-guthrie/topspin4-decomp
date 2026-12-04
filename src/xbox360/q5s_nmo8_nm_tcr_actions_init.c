/* Swing_DLL.xex 0x888EE390: TCR actions singleton (lbl_88D4593C, vtable lbl_880DBC04) slot 4, module init.
 * Runs the base init (0x88627EC0) with the module handle, sets the "sign-in finished" and lbl_88C46F43 flag bytes,
 * lbl_88C6AEF0 = -1, finds the action queue service 0x11A98C5A (+0x20), resolves the module database object
 * (hash 0x0EE4ED3C) and binds its +0x1C list with the null handle {0, 0xFFFFF, 0} (+0x1C), sets +0x50/+0x54 = -1,
 * clears the bytes +0x5C/+0x5D, caches the XData value at lbl_880D9054 (+0x60) and finds service 0x72267C35 (+0x68).
 * Match (nmo8 2026-12-02, plain /Oc): the three globals are volatile (lever AG; without volatile on the int an
 * extra mr r11 copy and shifted lis registers remain), service ids are one-word structs (AF), and the database
 * resolve comes before the null-handle set-up so 0 reuses the dead handle word register. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8TaH12 { u32 a, b, c; } Q5sNmo8TaH12;
typedef struct Q5sNmo8TaSvcId { u32 value; } Q5sNmo8TaSvcId;
typedef struct Q5sNmo8TaXNode Q5sNmo8TaXNode;
typedef struct Q5sNmo8TaXRef { Q5sNmo8TaXNode *node; u32 offset; u32 extra; } Q5sNmo8TaXRef;
typedef struct Q5sNmo8TaXNodeVt {
    void *s[10];
    void *(*get)(Q5sNmo8TaXNode *n, Q5sNmo8TaXRef *r, u32 offset, u32 size);
} Q5sNmo8TaXNodeVt;
struct Q5sNmo8TaXNode { Q5sNmo8TaXNodeVt *vt; };
typedef struct Q5sNmo8TaTcr {
    u8 pad[0x1c];
    void *list;          /* +0x1C */
    void *queue;         /* +0x20 */
    u8 pad24[0x2c];
    int f50;             /* +0x50 */
    int f54;             /* +0x54 */
    u8 pad58[4];
    u8 b5c;              /* +0x5C */
    u8 b5d;              /* +0x5D */
    u8 pad5e[2];
    void *value;         /* +0x60 */
    u8 pad64[4];
    void *service;       /* +0x68 */
} Q5sNmo8TaTcr;

extern volatile u8 lbl_88C46F42;
extern volatile u8 lbl_88C46F43;
extern volatile int lbl_88C6AEF0;
extern const char lbl_880D9054[];
extern void fn_88627EC0(Q5sNmo8TaTcr *self, Q5sNmo8TaH12 h);
extern void *ts4_find_service(Q5sNmo8TaSvcId id);
extern u8 *ts4_glue_handle_resolve_88923530(u32 pool, Q5sNmo8TaH12 h, u32 hash);
extern void *ts4_if_call_seq_fn_8892EE88_8817F5E0(void *out, Q5sNmo8TaH12 h);
extern void ts4_if_set_u32_off0_8862BE08(Q5sNmo8TaXRef *out, const char *path);

static Q5sNmo8TaSvcId q5s_ta_sid(u32 v)
{
    Q5sNmo8TaSvcId s;
    s.value = v;
    return s;
}

static void *q5s_ta_xget(Q5sNmo8TaXRef *r)
{
    return r->node->vt->get(r->node, r, r->offset, 4);
}

void ts4_tcr_actions_init_888EE390(Q5sNmo8TaTcr *self, Q5sNmo8TaH12 h)
{
    Q5sNmo8TaXRef r;
    Q5sNmo8TaH12 none;
    fn_88627EC0(self, h);
    lbl_88C46F42 = 1;
    lbl_88C46F43 = 1;
    lbl_88C6AEF0 = -1;
    self->queue = ts4_find_service(q5s_ta_sid(0x11A98C5Au));
    {
        u8 *db = ts4_glue_handle_resolve_88923530(h.c, h, 0x0EE4ED3Cu);
        none.a = 0;
        none.b = 0xFFFFF;
        none.c = 0;
        self->list = ts4_if_call_seq_fn_8892EE88_8817F5E0(db + 0x1c, none);
    }
    self->f50 = -1;
    self->f54 = -1;
    self->b5c = 0;
    self->b5d = 0;
    ts4_if_set_u32_off0_8862BE08(&r, lbl_880D9054);
    self->value = q5s_ta_xget(&r);
    self->service = ts4_find_service(q5s_ta_sid(0x72267C35u));
}
