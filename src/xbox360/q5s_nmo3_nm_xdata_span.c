/* Swing_DLL.xex 0x885F60C0, 0x885F6240, 0x885F6618: XData wire records (same family as cx11_core_a.c and
 * q5s_nmo2_nm_xdata_blob.c).
 * 0x885F60C0 / 0x885F6240 copy entry idx out of a counted span of variable-length entries
 * {u16 len; char name[len]; fields...}, honouring the bytes left: each field is read only while enough bytes remain,
 * and the name is copied with the length read into out->len.
 * 0x885F6618 writes a record: u64, u16, u32, two u16, two length-prefixed strings, an optional sub-object written
 * through its vtable slot 2, then a raw blob of f1c bytes; returns the end offset.
 * The second read of f28 is the CL1 clrrwi copy (re-read through an inline accessor).
 * Route: LTCG (/Oc), context flags(/Ob1):me_ts4_write_short_string_88603D78.c + pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

/* Counted span of serialised entries. */
typedef struct Q5sNmo3XSpanA { u8 pad[0xc]; u8 *data; u32 size; u8 pad14[0x1c]; short count; } Q5sNmo3XSpanA; /* count +0x30 */
typedef struct Q5sNmo3XSpanB { u8 pad[0xc]; u8 *data; u32 size; u8 pad14[4]; short count; } Q5sNmo3XSpanB;     /* count +0x18 */

typedef struct Q5sNmo3XNameA { u16 len; char name[0x40]; u16 f42; u32 f44; u32 f48; u32 f4c; u32 f50; } Q5sNmo3XNameA;
typedef struct Q5sNmo3XNameB { u16 len; char name[0x40]; u16 f42; u16 f44; u16 pad46; u32 f48; u32 f4c; u32 f50; } Q5sNmo3XNameB;

/* Swing_DLL.xex 0x885F60C0: entries {u16 len, name, u16, u32 x4} (stride len + 0x14). */
u32 ts4_span_read_885F60C0(Q5sNmo3XSpanA *s, short idx, Q5sNmo3XNameA *out)
{
    u32 size;
    u8 *p;
    u16 len;
    int i;
    if (idx >= s->count)
        return 0;
    size = s->size;
    len = 0;
    p = s->data;
    for (i = 0; i < idx; i++) {
        if (size >= 2) {
            len = *(u16 *)p;
            size -= 2;
        }
        p += len + 0x14;
    }
    if (size >= 2) {
        out->len = *(u16 *)p;
        size -= 2;
    }
    p += 2;
    memcpy(out->name, p, out->len);
    p += out->len;
    if (size >= 2) {
        out->f42 = *(u16 *)p;
        size -= 2;
    }
    p += 2;
    if (size >= 4) {
        out->f44 = *(u32 *)p;
        size -= 4;
    }
    p += 4;
    if (size >= 4) {
        out->f48 = *(u32 *)p;
        size -= 4;
    }
    p += 4;
    if (size >= 4) {
        out->f4c = *(u32 *)p;
        size -= 4;
    }
    p += 4;
    if (size >= 4) {
        out->f50 = *(u32 *)p;
        size -= 4;
    }
    return 1;
}

/* Swing_DLL.xex 0x885F6240: entries {u16 len, name, u16, u32 x3, u16} (stride len + 0x12). */
u32 ts4_span_read_885F6240(Q5sNmo3XSpanB *s, short idx, Q5sNmo3XNameB *out)
{
    u32 size;
    u8 *p;
    u16 len;
    int i;
    if (idx >= s->count)
        return 0;
    size = s->size;
    len = 0;
    p = s->data;
    for (i = 0; i < idx; i++) {
        if (size >= 2) {
            len = *(u16 *)p;
            size -= 2;
        }
        p += len + 0x12;
    }
    if (size >= 2) {
        out->len = *(u16 *)p;
        size -= 2;
    }
    p += 2;
    memcpy(out->name, p, out->len);
    p += out->len;
    if (size >= 2) {
        out->f42 = *(u16 *)p;
        size -= 2;
    }
    p += 2;
    if (size >= 4) {
        out->f48 = *(u32 *)p;
        size -= 4;
    }
    p += 4;
    if (size >= 4) {
        out->f4c = *(u32 *)p;
        size -= 4;
    }
    p += 4;
    if (size >= 4) {
        out->f50 = *(u32 *)p;
        size -= 4;
    }
    p += 4;
    if (size >= 2) {
        out->f44 = *(u16 *)p;
        size -= 2;
    }
    return 1;
}

extern char *fn_88603F38(void *o, u32 off);
extern int fn_88603D78(short *out, const char *s);

typedef struct Q5sNmo3XSub Q5sNmo3XSub;
typedef struct Q5sNmo3XSubVt {
    void *slot0;
    void *slot1;
    u32 (*write)(Q5sNmo3XSub *self, char *dst); /* slot 2: serialise, returns bytes written */
} Q5sNmo3XSubVt;
struct Q5sNmo3XSub { Q5sNmo3XSubVt *vt; };

typedef struct Q5sNmo3XRecW {
    char pad0[0x10];
    u64 f10;
    u16 f18;
    u16 pad1a;
    u32 f1c;               /* blob length */
    u16 f20;
    u16 f22;
    const char *f24;       /* blob */
    Q5sNmo3XSub *f28;      /* optional sub-object */
    const char *f2c;       /* string */
    const char *f30;       /* string */
} Q5sNmo3XRecW;

static __inline Q5sNmo3XSub *q5s_nmo3_xrec_sub(Q5sNmo3XRecW *o) { return o->f28; }

/* Swing_DLL.xex 0x885F6618 */
int ts4_write_record_885F6618(Q5sNmo3XRecW *o, u32 off)
{
    char *p = fn_88603F38(o, off) + off;
    u32 n;
    *(u64 *)p = o->f10;
    p += 8;
    *(u16 *)p = o->f18;
    p += 2;
    *(u32 *)p = o->f1c;
    p += 4;
    *(u16 *)p = o->f22;
    p += 2;
    *(u16 *)p = o->f20;
    p += 2;
    p += fn_88603D78((short *)p, o->f2c);
    p += fn_88603D78((short *)p, o->f30);
    if (o->f28 != 0)
        p += q5s_nmo3_xrec_sub(o)->vt->write(q5s_nmo3_xrec_sub(o), p);
    n = o->f1c;
    if (n != 0)
        memcpy(p, o->f24, n);
    p += n;
    return (int)(unsigned long)(p - off);
}
