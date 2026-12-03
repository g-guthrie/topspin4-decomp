/* q5s nmo33 0x887E6638 (0x1c0, LTCG /Oc, no context): dispatch one message through the slot state machine.
 * Marks the source's sub-object active, resets the message (handled 0, slot -1, +0x2c 0) and looks up its
 * target object by key (+0x20) with fn_887D3E68 when the config kind (+0x104 -> +0x22c) is 0xDD4BF7D9,
 * else fn_887CFCC8; clears the object's busy byte (+0x58).  For kind 0xDD4BF7D9 with an extra argument it
 * calls fn_887E2C88 first.  When gated (+0x2fe) and ts4_enter_state3_887E6478 refuses, sets +0x124 and
 * returns 0.  Otherwise temporarily remaps action 0x2C8441B3 to 0xD188BC41 for flagged items and fills a
 * missing definition (+0xc) from obj->info(+0x48)->link(+0x24)->def(+0xc), runs fn_887DEEF0, notifies
 * fn_887CE810 / fn_887DCD90 with the message / object only when `notify` and handled, finishes with
 * fn_887DCEE0, restores action and definition, and returns the handled flag.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33SmCfg { char pad0[0x22c]; u32 kind; } Q5sNmo33SmCfg;
typedef struct Q5sNmo33SmLink { char pad0[0xc]; void *def; } Q5sNmo33SmLink;
typedef struct Q5sNmo33SmInfo { char pad0[0x24]; Q5sNmo33SmLink *link; } Q5sNmo33SmInfo;
typedef struct Q5sNmo33SmObj { char pad0[0x48]; Q5sNmo33SmInfo *info; char pad4c[0xc]; u8 busy; } Q5sNmo33SmObj;
typedef struct Q5sNmo33SmMsg {
    char pad0; u8 handled; char pad2[6]; int slot; void *def; u32 action; char pad14[0xc];
    char key[8]; Q5sNmo33SmObj *obj; u32 f2c;
} Q5sNmo33SmMsg;
typedef struct Q5sNmo33SmSub { char pad0[0xc]; u32 active; } Q5sNmo33SmSub;
typedef struct Q5sNmo33SmSrc { char pad0[0xc]; Q5sNmo33SmSub *sub; } Q5sNmo33SmSrc;
typedef struct Q5sNmo33SmSelf { char pad0[0x104]; Q5sNmo33SmCfg *cfg; char pad108[0x1c]; u8 blocked; char pad125[0x1d9]; u8 gated; } Q5sNmo33SmSelf;
extern Q5sNmo33SmObj *fn_887D3E68(Q5sNmo33SmSelf *self, void *key);
extern Q5sNmo33SmObj *fn_887CFCC8(Q5sNmo33SmSelf *self, void *key);
extern void fn_887E2C88(Q5sNmo33SmSelf *self, void *extra);
extern u32 ts4_enter_state3_887E6478(Q5sNmo33SmSelf *self, u8 a, u32 b);
extern u8 ts4_slot_item_flag_887CFA08(Q5sNmo33SmSelf *self, Q5sNmo33SmObj *o);
extern u8 fn_887DEEF0(Q5sNmo33SmSelf *self, Q5sNmo33SmMsg *m, u32 z);
extern void fn_887CE810(Q5sNmo33SmSelf *self, Q5sNmo33SmMsg *m);
extern void fn_887DCD90(Q5sNmo33SmSelf *self, Q5sNmo33SmObj *o);
extern void fn_887DCEE0(Q5sNmo33SmSelf *self);

u8 ts4_msg_dispatch_887E6638(Q5sNmo33SmSelf *self, Q5sNmo33SmSrc *src, Q5sNmo33SmMsg *m, u8 st, u8 notify, void *extra)
{
    Q5sNmo33SmObj *o;
    u32 action;
    void *def;
    u8 r;
    src->sub->active = 1;
    m->handled = 0;
    m->slot = -1;
    m->f2c = 0;
    if (self->cfg->kind == 0xDD4BF7D9)
        o = fn_887D3E68(self, m->key);
    else
        o = fn_887CFCC8(self, m->key);
    m->obj = o;
    if (o)
        o->busy = 0;
    if (self->cfg->kind == 0xDD4BF7D9 && extra)
        fn_887E2C88(self, extra);
    if (self->gated && !(u8)ts4_enter_state3_887E6478(self, st, -1)) {
        self->blocked = 1;
        return 0;
    }
    action = m->action;
    if (ts4_slot_item_flag_887CFA08(self, o) && action == 0x2C8441B3)
        m->action = 0xD188BC41;
    def = m->def;
    if (o && o->info && !def && o->info->link)
        m->def = o->info->link->def;
    r = fn_887DEEF0(self, m, 0);
    fn_887CE810(self, notify && r ? m : 0);
    fn_887DCD90(self, notify && r ? o : 0);
    fn_887DCEE0(self);
    m->action = action;
    m->def = def;
    return r;
}
