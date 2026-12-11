/* Animation glue: pose record buffers (Swing_DLL.xex, plain route). */
#include "ts4_vector.h"

/* 0x30-byte pose record: three 16-byte vectors (first is scaled, second copied). */
typedef struct Q5sPoseRec { __vector4 a; __vector4 b; __vector4 c; } Q5sPoseRec;
/* Buffer handle returned by the pose-buffer accessors: first word is the record base. */
typedef struct Q5sPoseBuf { unsigned char *base; } Q5sPoseBuf;
typedef struct Q5sPoseCount { char pad_0000[0x10]; int count; /* +0x10 */ } Q5sPoseCount;
typedef struct Q5sPoseSkel { char pad_0000[0x1C]; Q5sPoseCount *info; /* +0x1C */ } Q5sPoseSkel;
/* Sub-object at owner+0x70. */
typedef struct Q5sPoseSlots {
    char pad_0000[0x24];
    void *src_buf;      /* +0x24 (owner +0x94) */
    void *dst_buf;      /* +0x28 (owner +0x98) */
    void *f_2c;         /* +0x2C */
    Q5sPoseSkel *skel;  /* +0x30 (owner +0xA0) */
} Q5sPoseSlots;
typedef struct Q5sPoseOwner {
    char pad_0000[0x40];
    __vector4 *scales;  /* +0x40 one scale vector per record */
    char pad_0044[0x70 - 0x44];
    Q5sPoseSlots slots; /* +0x70 */
} Q5sPoseOwner;

Q5sPoseBuf *ts4_loop_call_seq_fn_884025C0_88402978(void *p);
Q5sPoseBuf *ts4_call_seq_fn_884025C0_88402FB0(void *p);
void fn_884027D8(void *p);

/* 0x88644A48: open the destination buffer, then for each record d[i].a = s[i].a * scales[i],
 * d[i].b = s[i].b; close the destination buffer. */
void ts4_anim_scale_pose_records_88644A48(Q5sPoseOwner *o)
{
    Q5sPoseSlots *s = &o->slots;
    int n = s->skel->info->count;
    Q5sPoseBuf *dst = ts4_loop_call_seq_fn_884025C0_88402978(s->dst_buf);
    void *a = s->src_buf;
    Q5sPoseBuf *src = ts4_call_seq_fn_884025C0_88402FB0(a);
    __vector4 *sc = o->scales;
    int i;
    for (i = 0; i < n; i++) {
        Q5sPoseRec *d = (Q5sPoseRec *)(dst->base + i * 0x30);
        Q5sPoseRec *r = (Q5sPoseRec *)(src->base + i * 0x30);
        d->a = __vmulfp(r->a, sc[i]);
        d->b = r->b;
    }
    fn_884027D8(s->dst_buf);
}
