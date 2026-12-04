/* Renderer: 0x887606D8 constructs the object with vtable lbl_880F340C. The base part (through +0x38) is two
 * {0, 0xFFFFF, 0} handles and cleared state with two -1 indices; the derived part adds an engine vector at
 * +0x3C, a red-black-tree map at +0x4C (the head node is allocated by 0x88260D28 and then linked to itself),
 * a third handle at +0x68 and the defaults 1, 1, 0xF at +0x80, +0x84, +0x88.
 * LTCG route, /Oc, no context. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;

extern void ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(u32 *p);     /* allocator word init */
extern void ts4_call_seq_fn_88255AA0_88260D28(void *map);           /* map storage init: allocates the head node */
extern char lbl_880F340C[];

/* Engine vector: {begin, end, allocator word, capacity end}. */
typedef struct Ts4Rend340cVec { u32 begin, end, ctx, cap; } Ts4Rend340cVec;
typedef struct Ts4Rend340cNode {
    u8 nil;                             /* +0x00 V 887606D8 */
    u8 p01[3];
    struct Ts4Rend340cNode *parent;     /* +0x04 V 887606D8 */
    struct Ts4Rend340cNode *left;       /* +0x08 V 887606D8 */
    struct Ts4Rend340cNode *right;      /* +0x0C V 887606D8 */
} Ts4Rend340cNode;
typedef struct Ts4Rend340cMap {
    u32 alloc;                  /* +0x00 */
    Ts4Rend340cNode *head;      /* +0x04 V 887606D8 */
    u32 count;                  /* +0x08 V 887606D8 */
} Ts4Rend340cMap;
/* Handle triple, initialised to {0, 0xFFFFF, 0}. */
typedef struct Ts4Rend340cHandle { u32 a, b, c; } Ts4Rend340cHandle;
typedef struct Ts4Rend340cObject {
    void *vt;                   /* +0x00 V 887606D8: lbl_880F340C */
    u32 m04;                    /* +0x04 V 887606D8 */
    Ts4Rend340cHandle h08;      /* +0x08 V 887606D8 */
    u8 m14;                     /* +0x14 V 887606D8: starts 1 */
    u8 m15;                     /* +0x15 V 887606D8 */
    u8 p16[2];
    u32 m18;                    /* +0x18 V 887606D8 */
    u8 m1c;                     /* +0x1C V 887606D8 */
    u8 p1d[3];
    int m20;                    /* +0x20 V 887606D8: starts -1 */
    int m24;                    /* +0x24 V 887606D8: starts -1 */
    u32 m28;                    /* +0x28 V 887606D8 */
    u8 m2c;                     /* +0x2C V 887606D8 */
    u8 m2d;                     /* +0x2D V 887606D8 */
    u8 p2e[2];
    Ts4Rend340cHandle h30;      /* +0x30 V 887606D8 */
    Ts4Rend340cVec items;       /* +0x3C V 887606D8 */
    Ts4Rend340cMap map;         /* +0x4C V 887606D8 */
    u32 p58;
    u32 m5c;                    /* +0x5C V 887606D8 */
    u32 m60;                    /* +0x60 V 887606D8 */
    u32 m64;                    /* +0x64 V 887606D8 */
    Ts4Rend340cHandle h68;      /* +0x68 V 887606D8 */
    u8 p74[0xC];
    u32 m80;                    /* +0x80 V 887606D8: starts 1 */
    u32 m84;                    /* +0x84 V 887606D8: starts 1 */
    u32 m88;                    /* +0x88 V 887606D8: starts 0xF */
} Ts4Rend340cObject;

TS4_REND_FI void ts4_rend_340c_handle_init(Ts4Rend340cHandle *h)
{
    h->a = 0;
    h->c = 0;
    h->b = 0xFFFFF;
}

TS4_REND_FI void ts4_rend_340c_map_init(Ts4Rend340cMap *m)
{
    u32 tmp = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp);
    ts4_call_seq_fn_88255AA0_88260D28(m);
    m->count = 0;
    m->head->nil = 0;
    m->head->parent = 0;
    m->head->left = m->head;
    m->head->right = m->head;
}

TS4_REND_FI void ts4_rend_340c_base_init(Ts4Rend340cObject *s)
{
    ts4_rend_340c_handle_init(&s->h08);
    s->m04 = 0;
    s->m14 = 1;
    s->m15 = 0;
    s->m18 = 0;
    s->m1c = 0;
    s->m20 = -1;
    s->m24 = -1;
    s->m28 = 0;
    s->m2c = 0;
    s->m2d = 0;
    ts4_rend_340c_handle_init(&s->h30);
}

Ts4Rend340cObject *ts4_rend_340c_object_ctor_887606D8(Ts4Rend340cObject *s)
{
    ts4_rend_340c_base_init(s);
    s->vt = lbl_880F340C;
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp);
    }
    s->items.begin = 0;
    s->items.end = 0;
    {
        Ts4Rend340cVec *v = &s->items;
        v->ctx = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&v->ctx);
    }
    s->items.cap = 0;
    ts4_rend_340c_map_init(&s->map);
    s->m5c = 0;
    s->m64 = 0;
    ts4_rend_340c_handle_init(&s->h68);
    s->m80 = 1;
    s->m84 = 1;
    s->m60 = 0;
    s->m88 = 0xF;
    return s;
}
