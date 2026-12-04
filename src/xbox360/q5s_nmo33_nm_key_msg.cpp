/* Swing_DLL.xex 0x887F0980 (0x250, LTCG /Oc): key-screen message handler. Switches on the state hash at +0xc and
 * tail-calls vt slot 0x8c (accept) or 0x90 (pass). Most cases accept when the slot at +0xdc matches the message +0x20
 * value or the wildcard lbl_88C6BFF8 (inlined ts4_matches_slot_dc_887F04F0); the default case also needs the +0xd8
 * slot to match message +0x1c or lbl_88C6BFF4 (inlined ts4_matches_slot_d8_887F0520).
 * Lever: the message field is read through a volatile lvalue at the call site, so it is loaded before the global
 * (30 off with a plain read, a const global or a non-inline helper).
 * Check: fn_check_ltcg.py <this> ts4_kd_msg_887F0980=0x887F0980 --flags /Oc */
typedef unsigned int u32;
struct Q5sNmo33KdMsg { char pad[0x1c]; u32 b; u32 a; };
struct Q5sNmo33KdObj;
struct Q5sNmo33KdVt { void *s[35]; void (*s8c)(Q5sNmo33KdObj *, Q5sNmo33KdMsg *); void (*s90)(Q5sNmo33KdObj *, Q5sNmo33KdMsg *); };
struct Q5sNmo33KdObj { Q5sNmo33KdVt *vt; char pad[0xc - 4]; u32 state; char p10[0xd8 - 0x10]; u32 b; u32 a; };
extern "C" u32 lbl_88C6BFF4;
extern "C" u32 lbl_88C6BFF8;
static __inline bool q5s_nmo33_kd_a_(Q5sNmo33KdObj *o, u32 a)
{
    u32 x = o->a;
    return lbl_88C6BFF8 == x || a == x;
}
static __inline bool q5s_nmo33_kd_b_(Q5sNmo33KdObj *o, u32 b)
{
    u32 x = o->b;
    return lbl_88C6BFF4 == x || b == x;
}
#define q5s_nmo33_kd_a(o, m) q5s_nmo33_kd_a_(o, *(volatile u32 *)&(m)->a)
#define q5s_nmo33_kd_b(o, m) q5s_nmo33_kd_b_(o, *(volatile u32 *)&(m)->b)
extern "C" void ts4_kd_msg_887F0980(Q5sNmo33KdObj *self, Q5sNmo33KdMsg *m)
{
    switch (self->state) {
    case 0x58F8E9C3u:
        self->vt->s90(self, m);
        return;
    case 0x562361F1u:
        if (q5s_nmo33_kd_a(self, m))
            self->vt->s8c(self, m);
        else
            self->vt->s90(self, m);
        return;
    case 0x2FFFD955u:
        if (q5s_nmo33_kd_a(self, m))
            self->vt->s8c(self, m);
        else
            self->vt->s90(self, m);
        return;
    case 0x5F952DDAu:
        self->vt->s90(self, m);
        return;
    default:
        if (q5s_nmo33_kd_a(self, m) && q5s_nmo33_kd_b(self, m))
            self->vt->s8c(self, m);
        else
            self->vt->s90(self, m);
        return;
    case 0xB6F688EFu:
        if (q5s_nmo33_kd_a(self, m))
            self->vt->s8c(self, m);
        else
            self->vt->s90(self, m);
        return;
    case 0xB19B4CF6u:
        if (q5s_nmo33_kd_a(self, m))
            self->vt->s8c(self, m);
        else
            self->vt->s90(self, m);
        return;
    }
}
