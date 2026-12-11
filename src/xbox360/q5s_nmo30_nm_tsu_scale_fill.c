/* q5s nmo30: 0x887CF3F0. For every 0x4c-byte entry of the self-relative table at +0x1e8 of the notification
 * object's block (+0xa8), stores (u32)(value_for_key(0x178CEC28) * 4.0f) at entry +0x48, where the value comes
 * from ts4_reltbl_get_float_by_key_a8_887CF0A8 on the global notification object.
 * LTCG route, /Oc, context flags(/Ob1):hs3_g.c (the callee stays out of line and LTCG knows it only touches
 * r8-r11, so the loop keeps everything in volatile registers). The scale is the literal 4.0f (lbl_880C8F9C);
 * an extern float changes register choice. The float->u32 conversion gives the target's fctidz + stfiwx. */
typedef unsigned int u32;

typedef struct Q5sNmo30TsuRel {
    volatile int off;            /* -1 when empty; re-read for begin and end */
    u32 count;
} Q5sNmo30TsuRel;
typedef struct Q5sNmo30TsuEnt {
    char pad0[0x48];
    u32 value;                   /* +0x48 */
} Q5sNmo30TsuEnt;
typedef struct Q5sNmo30TsuBlk {
    char pad0[0x1e8];
    Q5sNmo30TsuRel hdr;          /* +0x1e8 */
} Q5sNmo30TsuBlk;
typedef struct Q5sNmo30TsuObj {
    char pad0[0xa8];
    Q5sNmo30TsuBlk *blk;         /* +0xa8 */
} Q5sNmo30TsuObj;

extern Q5sNmo30TsuObj *g_ts4_tsu_notification_object;
extern float ts4_reltbl_get_float_by_key_a8_887CF0A8(Q5sNmo30TsuObj *owner, u32 *key);

static __inline char *q5s_nmo30_tsu_begin(Q5sNmo30TsuRel *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1) p = (char *)h + off;
    return p;
}

static __inline char *q5s_nmo30_tsu_end(Q5sNmo30TsuRel *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1) p = (char *)h + off + h->count * stride;
    return p;
}

void ts4_tsu_scale_fill_887CF3F0(void)
{
    Q5sNmo30TsuObj *o = g_ts4_tsu_notification_object;
    Q5sNmo30TsuRel *h = &o->blk->hdr;
    Q5sNmo30TsuEnt *it = (Q5sNmo30TsuEnt *)q5s_nmo30_tsu_begin(h);
    Q5sNmo30TsuEnt *end = (Q5sNmo30TsuEnt *)q5s_nmo30_tsu_end(h, sizeof(Q5sNmo30TsuEnt));
    for (; it != end; it++) {
        u32 key = 0x178CEC28;
        it->value = (u32)(ts4_reltbl_get_float_by_key_a8_887CF0A8(o, &key) * 4.0f);
    }
}
