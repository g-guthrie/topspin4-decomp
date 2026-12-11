/* Member-wise copy of a 0x6C-byte settings record with an embedded 0x18-byte container at +0x24 (cont, r13). */
typedef unsigned char u8;
typedef unsigned int u32;
struct Q5sContCfgSub { u32 w[6]; };
struct Q5sContCfg {
    u32 f00;
    u8 b04, b05, b06, b07, b08, b09, b0a, b0b;
    float f0c, f10;
    u8 b14;
    u32 f18, f1c;
    u8 b20, b21;
    struct Q5sContCfgSub sub;      /* +0x24 */
    u8 b3c, b3d, b3e, b3f;
    u32 f40;
    u8 b44, b45, b46, b47;
    u32 f48;
    u8 b4c, b4d;
    u32 f50;
    u8 b54, b55, b56;
    u32 f58, f5c, f60, f64;
    u8 b68;
};
void ts4_copy_span_array_88171E58(struct Q5sContCfgSub *dst, const struct Q5sContCfgSub *src);

/* 0x88171F50 */
void ts4_cfg_record_assign_88171F50(struct Q5sContCfg *d, const struct Q5sContCfg *s)
{
    d->f00 = s->f00;
    d->b04 = s->b04; d->b05 = s->b05; d->b06 = s->b06; d->b07 = s->b07;
    d->b08 = s->b08; d->b09 = s->b09; d->b0a = s->b0a; d->b0b = s->b0b;
    d->f0c = s->f0c; d->f10 = s->f10;
    d->b14 = s->b14;
    d->f18 = s->f18; d->f1c = s->f1c;
    d->b20 = s->b20; d->b21 = s->b21;
    ts4_copy_span_array_88171E58(&d->sub, &s->sub);
    d->b3c = s->b3c; d->b3d = s->b3d; d->b3e = s->b3e; d->b3f = s->b3f;
    d->f40 = s->f40;
    d->b44 = s->b44; d->b45 = s->b45; d->b46 = s->b46; d->b47 = s->b47;
    d->f48 = s->f48;
    d->b4c = s->b4c; d->b4d = s->b4d;
    d->f50 = s->f50;
    d->b54 = s->b54; d->b55 = s->b55; d->b56 = s->b56;
    d->f58 = s->f58; d->f5c = s->f5c; d->f60 = s->f60; d->f64 = s->f64;
    d->b68 = s->b68;
}
