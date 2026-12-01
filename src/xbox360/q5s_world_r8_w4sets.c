/* World subsystem, round 8 (solver w4): publish pending slot sets into hashed entries (LTCG, /Oc).
   Context: the finder 0x888D4E80 (fk4_000.c, /Ob1) only; with the body of 0x888CA680 in the link the selection
   index moves to a volatile register (the original treats that call as opaque). */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct W4Slot { void *obj; u32 a; u32 b; int pad; int on; } W4Slot;
typedef struct W4SlotVec { W4Slot *first; W4Slot *last; } W4SlotVec;
typedef struct W4Set { u32 owner; W4SlotVec v; int cap; } W4Set;
typedef struct W4SetVec { W4Set *first; W4Set *last; W4Set *cap; } W4SetVec;
typedef struct W4Info { W4SetVec sets; char pc[0x34 - 0xc]; int sel; } W4Info;
typedef struct W4Ent { char p0[0x4c]; u32 value; u8 flag; char p51[3]; int on; } W4Ent;
typedef struct W4Ents W4Ents;
extern u8 ts4_slotset_has_pending_888CA680(W4Set *o);
extern W4Ent *ts4_loop_get_u32_off12c_888D4E80(W4Ents *self, const u32 *key);
struct W4Ents { char p0[0x15c]; u8 active; };

/* 0x888D9DD8: when active, walk the 0x10-byte slot sets; for each set with pending work and more slots than the
   selection index, publish every slot object to entry 0x553E3392 (flag = slot is the selected one) and the
   selected slot's owner/state to entry 0xA557224B; per set, publish the owner to entry 0x14618B89
   (flag = selection != -1). */
void ts4_world_publish_sets_888D9DD8(W4Ents *self, W4Info *info)
{
    W4Set *last;
    W4Set *it;
    int sel;
    if (!self->active)
        return;
    last = info->sets.last;
    it = info->sets.first;
    sel = info->sel;
    if (last == it)
        return;
    {
        u32 k58 = 0x14618b89;
        do {
            u32 owner = it->owner;
            W4Ent *e;
            if (ts4_slotset_has_pending_888CA680(it)) {
                W4Slot *pend = it->v.last;
                W4Slot *p = it->v.first;
                if (pend - p > sel) {
                int i = 0;
                if (pend != p) {
                    u32 k54 = 0x553e3392;
                    do {
                        void *obj = p->obj;
                        if (i == sel) {
                            u32 k50 = 0xa557224b;
                            int on = p->on;
                            e = ts4_loop_get_u32_off12c_888D4E80(self, &k50);
                            if (e) {
                                e->value = owner;
                                e->on = on;
                            }
                        }
                        e = ts4_loop_get_u32_off12c_888D4E80(self, &k54);
                        if (e) {
                            e->value = (u32)(unsigned long)obj;
                            e->flag = i == sel;
                        }
                        p++;
                        i++;
                    } while (p != pend);
                }
                }
            }
            e = ts4_loop_get_u32_off12c_888D4E80(self, &k58);
            if (e) {
                e->value = owner;
                e->flag = sel != -1;
            }
            it++;
        } while (it != last);
    }
}
