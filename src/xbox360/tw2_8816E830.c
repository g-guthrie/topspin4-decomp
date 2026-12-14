/* Twin of 0x88157DA8 (ts4_create_obj430_88157DA8 in src/xbox360/cx21_core_c.c). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define CX21_INL static __forceinline
#else
#define CX21_INL static inline
#endif

/* ---- object with an embedded sub-object ---- */
typedef struct Cx21Sub { void *vtbl; u32 a, b, c; } Cx21Sub;
typedef struct Cx21Obj430 {
    void *vtbl;
    Cx21Sub sub;
    u8 pad[0x414 - 0x14];
    u32 f414, f418;
    u8 f41c, f41d, f41e, f41f, f420;
    u8 pad2[3];
    u32 f424, f428;
    u8 f42c;
} Cx21Obj430;
extern char lbl_880D5D1C[];
extern u32 lbl_88C6B4AC;
extern void *ts4_node_dispatch_8860DCF8(void *owner, u32 size, u32 align, u32 tag);

CX21_INL void sub_base_init(Cx21Sub *s)
{
    volatile Cx21Sub *v = s;
    v->a = 0;
    v->b = 0;
}
CX21_INL void sub_init(Cx21Sub *s)
{
    sub_base_init(s);
    s->vtbl = lbl_880D5D1C;
    s->a = 0;
    s->b = 0;
    s->c = 0;
}

extern char lbl_880D5CDC[];

Cx21Obj430 *ts4_create_obj430_8816E830(void *owner)
{
    Cx21Obj430 *o = (Cx21Obj430 *)ts4_node_dispatch_8860DCF8(owner, 0x430, 4, 2);
    if (o) {
        sub_init(&o->sub);
        o->vtbl = lbl_880D5CDC;
        o->f414 = 1;
        o->f418 = 0;
        o->f41c = 0;
        o->f41d = 1;
        o->f41e = 0;
        o->f41f = 0;
        o->f420 = 0;
        o->f424 = 0;
        o->f428 = 0;
        o->f42c = 0;
        lbl_88C6B4AC = 7;
        return o;
    }
    return 0;
}
