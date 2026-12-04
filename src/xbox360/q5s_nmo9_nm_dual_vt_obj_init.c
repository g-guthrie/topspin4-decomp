/* Swing_DLL.xex 0x88935018 (0x6C): in-place init of an object with two vtables (no direct callers; it is reached
 * through a table). Stores vtable lbl_880D5B7C at +0 and clears +8/+0xC (the first, base-level reset of the
 * sub-object at +4). Then it sets the sub-object's vtable lbl_880D5D1C and clears its three words +8/+0xC/+0x10.
 * Then: +0x414 = 1, byte +0x41D = 1, +0x418 = 0, bytes +0x41C/+0x41E/+0x41F/+0x420 = 0, +0x424 = +0x428 = 0,
 * and the global lbl_88C6B4AC = 7.
 * Match (nmo9 2026-12-02, LTCG /Oc): both sub-object resets are inline helpers on the +4 sub-object. That
 * keeps the repeated +8/+0xC stores and the target's dead `addi r10,r3,4`. The second helper also stores the
 * vtable, which schedules `lis` of the global before the vtable address (with the vtable stored in the
 * caller: 7 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo9CtSub { const void *vt; u32 a; u32 b; u32 c; } Q5sNmo9CtSub;
typedef struct Q5sNmo9CtObj {
    const void *vt;          /* 0x000 */
    Q5sNmo9CtSub sub;        /* 0x004 */
    u8 pad14[0x414 - 0x14];
    u32 f414;
    u32 f418;
    u8 b41c, b41d, b41e, b41f;
    u8 b420;
    u8 pad421[3];
    u32 f424;
    u32 f428;
} Q5sNmo9CtObj;
extern const u8 lbl_880D5B7C[];
extern const u8 lbl_880D5D1C[];
extern u32 lbl_88C6B4AC;

static void q5s_ct_sub_base_reset(Q5sNmo9CtSub *s)
{
    s->a = 0;
    s->b = 0;
}

static void q5s_ct_sub_init(Q5sNmo9CtSub *s)
{
    s->vt = lbl_880D5D1C;
    s->a = 0;
    s->b = 0;
    s->c = 0;
}

void ts4_dual_vt_obj_init_88935018(Q5sNmo9CtObj *o)
{
    o->vt = lbl_880D5B7C;
    q5s_ct_sub_base_reset(&o->sub);
    q5s_ct_sub_init(&o->sub);
    o->f414 = 1;
    o->b41d = 1;
    o->f418 = 0;
    o->b41c = 0;
    o->b41e = 0;
    o->b41f = 0;
    o->b420 = 0;
    o->f424 = 0;
    o->f428 = 0;
    lbl_88C6B4AC = 7;
}
