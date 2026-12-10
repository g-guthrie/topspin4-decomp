/* Swing_DLL.xex 0x88916158 (input): copy the settings block of a self-relative blob back into the owner
 * object (+0x4C5..+0x558): the scalar fields, then through the blob's sub-record (offset word at +0x24)
 * three words and a 5-entry {x, y, flag} table (offset word at sub+0), then three more words and a second
 * 5-entry table (offset word at sub+0x18). Every table access goes through the offset word again.
 * The inverse (object to blob) is 0x88915EA8. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iSetEnt { u32 x; u32 y; u8 b; } Q5f2iSetEnt;
typedef struct Q5f2iSetRel { int off; } Q5f2iSetRel;
typedef struct Q5f2iSetSub { Q5f2iSetRel a; u32 p4[2]; u32 fc, f10, f14; Q5f2iSetRel b; u32 p1c[2]; u32 f24, f28, f2c; } Q5f2iSetSub;
typedef struct Q5f2iSetBlob {
    u32 p0; u8 f4; u8 p5[3]; u8 f8, f9, fa, fb; char pc[0x18];
    Q5f2iSetRel sub;            /* 0x24 */
    char p28[8];
    u32 f30; u8 f34, f35, f36, f37; char p38[0xc];
    u8 f44, f45, f46; u32 f48; u8 f4c, f4d; u32 f50;
} Q5f2iSetBlob;
typedef struct Q5f2iSetTable { u32 x[5]; u32 y[5]; u8 b[5]; } Q5f2iSetTable;
typedef struct Q5f2iSetObj {
    char p0[0x4c5];
    u8 c5, c6, c7; u32 c8; u8 cc, cd; u32 d0;
    u8 d4, d5, d6, d7, d8; u32 dc; u8 e0, e1, e2, e3;
    u32 e4, e8, ec;
    Q5f2iSetTable a;              /* 0x4f0 */
    u32 f520, f524, f528;
    Q5f2iSetTable b;              /* 0x52c */
} Q5f2iSetObj;
void ts4_input_settings_from_blob_88916158(Q5f2iSetObj *obj, Q5f2iSetBlob *blob);

static __forceinline Q5f2iSetSub *get_sub(Q5f2iSetRel *r) { return (Q5f2iSetSub *)((char *)r + r->off); }
static __forceinline Q5f2iSetEnt *get_ent(Q5f2iSetRel *r) { return (Q5f2iSetEnt *)((char *)r + r->off); }

void ts4_input_settings_from_blob_88916158(Q5f2iSetObj *obj, Q5f2iSetBlob *blob)
{
    Q5f2iSetSub *sub;
    obj->c5 = blob->f44;
    obj->c6 = blob->f45;
    obj->c7 = blob->f46;
    obj->c8 = blob->f48;
    obj->cc = blob->f4c;
    obj->cd = blob->f4d;
    obj->d0 = blob->f50;
    obj->d4 = blob->f4;
    obj->d5 = blob->f8;
    obj->d6 = blob->f9;
    obj->d7 = blob->fa;
    obj->d8 = blob->fb;
    obj->dc = blob->f30;
    obj->e0 = blob->f34;
    obj->e1 = blob->f35;
    obj->e2 = blob->f36;
    obj->e3 = blob->f37;
    sub = get_sub(&blob->sub);
    obj->e4 = sub->fc;
    obj->e8 = sub->f10;
    obj->ec = sub->f14;
    obj->a.x[0] = get_ent(&sub->a)[0].x;
    obj->a.x[1] = get_ent(&sub->a)[1].x;
    obj->a.x[2] = get_ent(&sub->a)[2].x;
    obj->a.x[3] = get_ent(&sub->a)[3].x;
    obj->a.x[4] = get_ent(&sub->a)[4].x;
    obj->a.y[0] = get_ent(&sub->a)[0].y;
    obj->a.y[1] = get_ent(&sub->a)[1].y;
    obj->a.y[2] = get_ent(&sub->a)[2].y;
    obj->a.y[3] = get_ent(&sub->a)[3].y;
    obj->a.y[4] = get_ent(&sub->a)[4].y;
    obj->a.b[0] = get_ent(&sub->a)[0].b;
    obj->a.b[1] = get_ent(&sub->a)[1].b;
    obj->a.b[2] = get_ent(&sub->a)[2].b;
    obj->a.b[3] = get_ent(&sub->a)[3].b;
    obj->a.b[4] = get_ent(&sub->a)[4].b;
    sub = get_sub(&blob->sub);
    obj->f520 = sub->f24;
    obj->f524 = sub->f28;
    obj->f528 = sub->f2c;
    obj->b.x[0] = get_ent(&sub->b)[0].x;
    obj->b.x[1] = get_ent(&sub->b)[1].x;
    obj->b.x[2] = get_ent(&sub->b)[2].x;
    obj->b.x[3] = get_ent(&sub->b)[3].x;
    obj->b.x[4] = get_ent(&sub->b)[4].x;
    obj->b.y[0] = get_ent(&sub->b)[0].y;
    obj->b.y[1] = get_ent(&sub->b)[1].y;
    obj->b.y[2] = get_ent(&sub->b)[2].y;
    obj->b.y[3] = get_ent(&sub->b)[3].y;
    obj->b.y[4] = get_ent(&sub->b)[4].y;
    obj->b.b[0] = get_ent(&sub->b)[0].b;
    obj->b.b[1] = get_ent(&sub->b)[1].b;
    obj->b.b[2] = get_ent(&sub->b)[2].b;
    obj->b.b[3] = get_ent(&sub->b)[3].b;
    obj->b.b[4] = get_ent(&sub->b)[4].b;
}
