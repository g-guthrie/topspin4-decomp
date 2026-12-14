#ifndef TS4_FLAGGED_CTOR_H
#define TS4_FLAGGED_CTOR_H

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifdef _MSC_VER
#define CX36_INL static __forceinline
#else
#define CX36_INL static inline
#endif
typedef struct Cx36Sub { void *vtbl; u32 a, b, c; } Cx36Sub;
typedef struct Cx36Flagged {
    void *vtbl;
    Cx36Sub sub;
    u8 pad[0x414 - 0x14];
    u32 f414, f418;
    u8 f41c, f41d, f41e, f41f, f420;
    u8 pad2[3];
    u32 f424, f428;
    union { u32 w42c; u8 b42c; void *p42c; } x42c;
    union { u8 b430; u16 h430; } x430;
} Cx36Flagged;
extern char lbl_880D5D1C[];
extern char lbl_880D5B7C[];
extern char lbl_880D5CDC[];
extern char lbl_880D5CCC[];
extern char lbl_880D5EC8[];
extern char lbl_880D5B8C[];
extern char lbl_880D5C40[];
extern char lbl_880D5C04[];
extern u32 lbl_88C6B4AC;

CX36_INL void sub_base_init(Cx36Sub *s)
{
    volatile Cx36Sub *v = s;
    v->a = 0;
    v->b = 0;
}
CX36_INL void sub_init(Cx36Sub *s)
{
    sub_base_init(s);
    s->vtbl = lbl_880D5D1C;
    s->a = 0;
    s->b = 0;
    s->c = 0;
}
#define CX36_COMMON(VT) \
    sub_init(&o->sub); \
    o->f414 = 1; \
    o->f41d = 1; \
    o->f418 = 0; \
    o->f41c = 0; \
    o->f41e = 0; \
    o->f41f = 0; \
    o->f420 = 0; \
    o->f424 = 0; \
    o->f428 = 0;

#endif
